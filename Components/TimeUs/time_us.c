#include "time_us.h"

static volatile uint32_t wraps;

HAL_StatusTypeDef TimeUs_Start(TIM_HandleTypeDef *timer)
{
    if (timer == NULL || timer->Instance != TIM2 ||
        TIM2->PSC != 83U || TIM2->ARR != UINT32_MAX ||
        (TIM2->CR1 & (TIM_CR1_CEN | TIM_CR1_DIR | TIM_CR1_OPM)) != 0U ||
        NVIC_GetPriority(TIM2_IRQn) != 0U || !NVIC_GetEnableIRQ(TIM2_IRQn))
    {
        return HAL_ERROR;
    }

    wraps = 0;
    __HAL_TIM_SET_COUNTER(timer, 0U);
    /* HAL initialization can leave UIF set after loading the prescaler. */
    __HAL_TIM_CLEAR_FLAG(timer, TIM_FLAG_UPDATE);
    HAL_NVIC_ClearPendingIRQ(TIM2_IRQn);
    return HAL_TIM_Base_Start_IT(timer);
}

void TimeUs_OnOverflow(void)
{
    ++wraps;
}

uint64_t TimeUs_Now(void)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    uint32_t high = wraps;
    uint32_t low = TIM2->CNT;
    if ((TIM2->SR & TIM_SR_UIF) != 0U)
    {
        /* Overflow pending, possibly between CNT and SR. Re-read the low
         * word and leave UIF for the ISR to account for the wrap once. */
        ++high;
        low = TIM2->CNT;
    }
    __set_PRIMASK(mask);
    return ((uint64_t)high << 32) | low;
}
