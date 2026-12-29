/* TP3 - STM32F401CCU6, CMSIS-RTOS2.
 * Les fonctions d'entree sont declarees "As external" dans CubeMX.
 * Ce fichier est independant du code genere par CubeMX.
 */
#include "main.h"
#include "cmsis_os2.h"
#include <stdint.h>

static uint32_t MsToTicks(uint32_t ms)
{
    return (uint32_t)(((uint64_t)ms * osKernelGetTickFreq() + 999U) / 1000U);
}

/* Attente active conforme a la manipulation :
   tick ecoule (temps mural), non temps CPU exclusif. */
static void BusyFor(uint32_t ticks)
{
    uint32_t start = osKernelGetTickCount();
    while ((uint32_t)(osKernelGetTickCount() - start) < ticks) {
        /* La tache reste prete : pas de osDelay ici. */
        __NOP();
    }
}

/* Une activation, suivie d'une attente pour completer la periode.
   La soustraction est protegee contre le depassement de periode. */
static void RunPeriodicLED(uint16_t pin, uint32_t period_ms, uint32_t work_ms)
{
    const uint32_t period = MsToTicks(period_ms);
    const uint32_t work = MsToTicks(work_ms);
    for (;;) {
        uint32_t activation = osKernelGetTickCount();
        HAL_GPIO_WritePin(GPIOA, pin, GPIO_PIN_SET);
        BusyFor(work);
        HAL_GPIO_WritePin(GPIOA, pin, GPIO_PIN_RESET);
        uint32_t elapsed = osKernelGetTickCount() - activation;
        if (elapsed < period) {
            osDelay(period - elapsed);
        } else {
            /* Ne jamais attendre un delai unsigned sous-flue. */
            osThreadYield();
        }
    }
}

void TaskA(void *argument)
{
    (void)argument;
    RunPeriodicLED(GPIO_PIN_5, 4000U, 2000U);
}

void TaskB(void *argument)
{
    (void)argument;
    RunPeriodicLED(GPIO_PIN_6, 3000U, 1000U);
}
