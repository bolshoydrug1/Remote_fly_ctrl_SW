#include "Task_USB.h"
#include "version.h"
#include "Task_WDT.h"
#include "time_us.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "queue.h"
#include <string.h>

extern USBD_HandleTypeDef hUsbDeviceFS;

#define RX_DEPTH 32
#define PONG_DEPTH 8
#define TASK_USB_STACK_WORDS 512
#define TASK_USB_PRIORITY (tskIDLE_PRIORITY + 24U)

typedef struct {
    uint32_t session;
    uint8_t length;
    uint8_t data[CDC_DATA_FS_MAX_PACKET_SIZE];
} RxPacket;
typedef struct { uint32_t period; uint64_t due; } Stream;
static StaticQueue_t queueControl;
static uint8_t storage[RX_DEPTH * sizeof(RxPacket)];
static QueueHandle_t rx;
static TaskHandle_t handle;
static StaticTask_t taskControl;
static StackType_t stack[TASK_USB_STACK_WORDS];
static volatile uint32_t session, overflows;
static uint32_t current, received, sent;
static UsbParser parser;
static Stream streams[3];
static UsbLocalSensor_t sensor;
static UsbPingPayload_t requests[PONG_DEPTH];
static unsigned head, pending;
static uint8_t wire[USB_MAX_FRAME], seq;

void Task_USB_ResetSession(void)
{
    ++session;
}

void Task_USB_ReceiveISR(const uint8_t *bytes, uint32_t length)
{
    RxPacket packet = { .session = session };
    BaseType_t wake = pdFALSE;
    if (!length) return;
    if (length <= sizeof packet.data && rx) {
        packet.length = (uint8_t)length;
        memcpy(packet.data, bytes, length);
        if (xQueueSendFromISR(rx, &packet, &wake) == pdPASS) {
            portYIELD_FROM_ISR(wake);
            return;
        }
    }
    ++overflows;
    ++session; /* Never splice frames across missing bytes. */
}

void Task_USB_SetSensor(const UsbLocalSensor_t *sample)
{
    taskENTER_CRITICAL();
    sensor = *sample;
    taskEXIT_CRITICAL();
}

static void receive(void *ctx, uint8_t type, uint8_t id, const uint8_t *data, uint16_t n)
{
    (void)ctx;
    (void)id;
    ++received;
    if (type == USB_TYPE_PING && n == sizeof(UsbPingPayload_t)) {
        if (pending == PONG_DEPTH) { ++overflows; return; }
        memcpy(&requests[(head + pending++) % PONG_DEPTH], data, n);
    } else if (type == USB_TYPE_STREAM && n == sizeof(UsbStreamPayload_t)) {
        UsbStreamPayload_t request;
        memcpy(&request, data, n);
        if (!usb_valid_diag_stream(&request)) return;
        Stream *s = &streams[request.stream_id - USB_STREAM_DEVICE_INFO];
        s->period = request.on ? 1000000U / request.rate_hz : 0;
        s->due = 0;
    }
}

static bool transmit(uint8_t type, const void *payload, size_t size)
{
    bool ok = false;
    /* CDC owns wire until TxState clears. Mask USB IRQ across check and submit
       so disconnect cannot invalidate pClassData during the HAL call. */
    taskENTER_CRITICAL();
    USBD_CDC_HandleTypeDef *cdc = hUsbDeviceFS.pClassData;
    if (current == session && hUsbDeviceFS.dev_state == USBD_STATE_CONFIGURED &&
        cdc && cdc->TxState == 0) {
        size_t length = usb_build(wire, sizeof wire, type, seq, payload, size);
        ok = length && CDC_Transmit_FS(wire, (uint16_t)length) == USBD_OK;
        if (ok) { ++seq; ++sent; }
    }
    taskEXIT_CRITICAL();
    return ok;
}

static bool sendPong(uint64_t now)
{
    /* Sample health at transmission, even if CDC was busy after the PING. */
    uint32_t flags = 0;
    taskENTER_CRITICAL();
    if (sensor.sensor_status == USB_SENSOR_ERROR) flags |= REMOTE_ERR_BME280;
    if (overflows) flags |= REMOTE_ERR_USB_RX;
    taskEXIT_CRITICAL();
    if (Task_WDT_ResetFlags() & RCC_CSR_IWDGRSTF) flags |= REMOTE_ERR_WDT_RESET;
    if (Task_WDT_Missing() || !Task_WDT_IsRunning())
        flags |= REMOTE_ERR_TASK | REMOTE_ERR_CRITICAL;

    /* Opening a COM port does not select the USB control mode. */
    const UsbPongPayload_t pong = {
        .t_pc_ms = requests[head].t_pc_ms,
        .t_board_ms = (uint32_t)(now / 1000U),
        .state = (flags & REMOTE_ERR_CRITICAL) ? REMOTE_STATE_ERROR : REMOTE_STATE_IDLE,
        .error_flags = flags
    };
    return transmit(USB_TYPE_PONG, &pong, sizeof pong);
}

static bool diagnostic(unsigned index, uint64_t now)
{
    if (index == 0) {
        UsbDeviceInfo_t info = {
            .hardware_version = REMOTE_HW_VERSION,
            .firmware_version = REMOTE_FW_VERSION,
            .device_type = USB_DEVICE_REMOTE, .usb_protocol_version = USB_PROTO_VERSION,
            .air_protocol_version = AIR_PROTO_VERSION,
            .unique_id = {HAL_GetUIDw0(), HAL_GetUIDw1(), HAL_GetUIDw2()},
            .capabilities = USB_CAP_SYSTEM_STATUS | USB_CAP_LOCAL_SENSOR
        };
        return transmit(USB_TYPE_DEVICE_INFO, &info, sizeof info);
    }
    if (index == 1) {
        UsbSystemStatus_t status = {
            .uptime_us = now, .reset_flags = Task_WDT_ResetFlags(),
            .free_heap = xPortGetFreeHeapSize(), .min_free_heap = xPortGetMinimumEverFreeHeapSize(),
            .task_mask = WDT_REQUIRED_TASKS, .error_flags = Task_WDT_Missing(),
            .usb_rx_packets = received, .usb_tx_packets = sent,
            .usb_crc_errors = parser.crc_errors, .usb_rx_overflows = overflows
        };
        return transmit(USB_TYPE_SYSTEM_STATUS, &status, sizeof status);
    }
    UsbLocalSensor_t snapshot;
    taskENTER_CRITICAL();
    snapshot = sensor;
    taskEXIT_CRITICAL();
    return transmit(USB_TYPE_LOCAL_SENSOR, &snapshot, sizeof snapshot);
}

static void run(void *argument)
{
    (void)argument;
    uint64_t lastByte = 0;
    for (;;) {
        RxPacket packet;
        bool got = xQueueReceive(rx, &packet, pdMS_TO_TICKS(5)) == pdPASS;
        if (current != session) {
            current = session;
            parser.used = 0;
            memset(streams, 0, sizeof streams);
            pending = head = seq = 0;
        }
        uint64_t now = TimeUs_Now();
        if (now - lastByte > 250000U) parser.used = 0;
        if (got && packet.session == current) {
            lastByte = now;
            usb_feed(&parser, packet.data, packet.length, receive, NULL);
        }
        if (pending) {
            if (sendPong(now)) {
                head = (head + 1U) % PONG_DEPTH;
                --pending;
            }
        } else {
            for (unsigned i=0; i<3; ++i) {
                Stream *s = &streams[i];
                if (s->period && now >= s->due) {
                    if (diagnostic(i, now)) s->due = now + s->period;
                    break;
                }
            }
        }
        Task_WDT_Report(WDT_USB_TASK);
    }
}

bool Task_USB_Start(void)
{
    if (handle) return true;
    rx = xQueueCreateStatic(RX_DEPTH, sizeof(RxPacket), storage, &queueControl);
    if (!rx) return false;
    handle = xTaskCreateStatic(run, "Task_USB", TASK_USB_STACK_WORDS, NULL,
                               TASK_USB_PRIORITY, stack, &taskControl);
    return handle != NULL;
}

bool Task_USB_IsRunning(void)
{
    return handle && eTaskGetState(handle) != eSuspended;
}
