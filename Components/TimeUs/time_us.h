#pragma once

#include <stdint.h>
#include "stm32f4xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Call once after MX_TIM2_Init(), before starting the scheduler. */
HAL_StatusTypeDef TimeUs_Start(TIM_HandleTypeDef *timer);

/* Microseconds since start. Valid in tasks and maskable ISRs after startup.
 * TIM2 IRQ must have priority 0 and must run at least once per pending wrap.
 * Do not call from NMI, faults or the TIM2 handler itself. */
uint64_t TimeUs_Now(void);

/* Only from HAL_TIM_PeriodElapsedCallback for TIM2. */
void TimeUs_OnOverflow(void);

#ifdef __cplusplus
}
#endif
