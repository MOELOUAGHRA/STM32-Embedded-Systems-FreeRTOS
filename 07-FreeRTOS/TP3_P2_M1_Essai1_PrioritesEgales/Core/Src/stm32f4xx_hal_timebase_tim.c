/* Base HAL sur TIM2, y compris pendant le passage HSI -> PLL. */
#include "main.h"
HAL_StatusTypeDef HAL_InitTick(uint32_t priority)
{
    if (priority >= (1UL << __NVIC_PRIO_BITS)) return HAL_ERROR;
    uint32_t clk = HAL_RCC_GetPCLK1Freq();
    if ((RCC->CFGR & RCC_CFGR_PPRE1) != 0U) clk *= 2U;
    if (clk < 1000000U || (clk % 1000000U) != 0U) return HAL_ERROR;
    __HAL_RCC_TIM2_CLK_ENABLE();
    TIM2->CR1 = 0U;
    TIM2->DIER = 0U;
    TIM2->PSC = clk / 1000000U - 1U;
    TIM2->ARR = 999U;
    TIM2->EGR = TIM_EGR_UG;
    TIM2->SR = 0U;
    uwTickPrio = priority;
    HAL_NVIC_SetPriority(TIM2_IRQn, priority, 0U);
    HAL_NVIC_ClearPendingIRQ(TIM2_IRQn);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->DIER = TIM_DIER_UIE;
    TIM2->CR1 = TIM_CR1_CEN;
    return HAL_OK;
}
void HAL_SuspendTick(void) { TIM2->DIER &= ~TIM_DIER_UIE; }
void HAL_ResumeTick(void)  { TIM2->DIER |= TIM_DIER_UIE; }
