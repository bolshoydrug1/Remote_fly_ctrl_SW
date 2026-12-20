#pragma once

#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

#define TASK_WDT_NAME        "Task_WDT"
#define TASK_WDT_STACK_SIZE  (configMINIMAL_STACK_SIZE * 2U)
/* Start IWDG before defaultTask (CMSIS osPriorityNormal = 24) enters USB init. */
#define TASK_WDT_PRIORITY    (tskIDLE_PRIORITY + 25U)

/* Add one bit per active task. Each must report at least once per 500 ms. */
#define WDT_DEFAULT_TASK     ((EventBits_t)1U)
#define WDT_USB_TASK         ((EventBits_t)2U)
#define WDT_REQUIRED_TASKS   (WDT_DEFAULT_TASK | WDT_USB_TASK)

/* Create once before the scheduler starts. IWDG cannot be stopped in software. */
bool Task_WDT_Start(void);
bool Task_WDT_IsRunning(void);
void Task_WDT_Report(EventBits_t taskBit); /* Task context only. */
uint32_t Task_WDT_ResetFlags(void);
EventBits_t Task_WDT_Missing(void);
