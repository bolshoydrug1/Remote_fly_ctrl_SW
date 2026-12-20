#pragma once
#include <stdbool.h>
#include "usb_codec.h"

bool Task_USB_Start(void);
bool Task_USB_IsRunning(void);
void Task_USB_ResetSession(void);
void Task_USB_ReceiveISR(const uint8_t *bytes, uint32_t length);
/* Task context. Supply a snapshot with status USB_SENSOR_VALID or USB_SENSOR_ERROR. */
void Task_USB_SetSensor(const UsbLocalSensor_t *sample);
