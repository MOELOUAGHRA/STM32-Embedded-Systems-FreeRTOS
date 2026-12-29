#include "main.h"
void TIM2_IRQHandler(void)
{
    if ((TIM2->SR & TIM_SR_UIF) != 0U) {
        TIM2->SR = ~((uint32_t)TIM_SR_UIF);
        HAL_IncTick();
    }
}
/* SVC, PendSV et SysTick relevent du port FreeRTOS et de CMSIS-RTOS2. */
