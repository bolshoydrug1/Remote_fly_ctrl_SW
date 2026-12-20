#include "Task_WDT.h"
#include "iwdg.h"

static TaskHandle_t handle;
static EventGroupHandle_t reports;
static uint32_t resetFlags;
static volatile EventBits_t missing;

void Task_WDT_Report(EventBits_t taskBit)
{
    xEventGroupSetBits(reports, taskBit);
}

uint32_t Task_WDT_ResetFlags(void)
{
    return resetFlags;
}

EventBits_t Task_WDT_Missing(void)
{
    return missing;
}

static void Task_WDT_Body(void *argument)
{
    (void)argument;
    const bool watchdogReset = (resetFlags & RCC_CSR_IWDGRSTF) != 0U;
    __HAL_DBGMCU_FREEZE_IWDG();
    MX_IWDG_Init();
    TickType_t last = xTaskGetTickCount();
    unsigned phase = 0;
    unsigned resetIndication = watchdogReset ? 30U : 0U;

    for (;;)
    {
        /* Both LEDs are active low. Blink LED2 for 3 s after an IWDG reset. */
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin,
                          phase < 5U ? GPIO_PIN_RESET : GPIO_PIN_SET);
        HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin,
                          resetIndication && (phase % 2U == 0U) ? GPIO_PIN_RESET : GPIO_PIN_SET);
        if (resetIndication) --resetIndication;
        vTaskDelayUntil(&last, pdMS_TO_TICKS(100));
        phase = (phase + 1U) % 10U;
        if (phase % 5U != 0U) continue;

        /* Clear and sample atomically. Never reuse a previous window's report. */
        EventBits_t seen = xEventGroupClearBits(reports, WDT_REQUIRED_TASKS);
        missing = WDT_REQUIRED_TASKS & ~seen;
        if (missing || HAL_IWDG_Refresh(&hiwdg) != HAL_OK)
        {
            HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
            /* Latched fault. Leave interrupts enabled until hardware reset. */
            for (;;) vTaskSuspend(NULL);
        }
    }
}

bool Task_WDT_Start(void)
{
    if (handle != NULL) return true;
    reports = xEventGroupCreate();
    if (reports == NULL) return false;
    resetFlags = RCC->CSR;
    if (xTaskCreate(Task_WDT_Body, TASK_WDT_NAME, TASK_WDT_STACK_SIZE,
                    NULL, TASK_WDT_PRIORITY, &handle) != pdPASS)
    {
        vEventGroupDelete(reports);
        reports = NULL;
        return false;
    }
    __HAL_RCC_CLEAR_RESET_FLAGS();
    return true;
}

bool Task_WDT_IsRunning(void)
{
    return handle != NULL && eTaskGetState(handle) != eSuspended;
}
