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

/* Demarrage de deux taches simples, normal et basse. */
void StartDefaultTask(void *argument)
{
    (void)argument;
    for (;;) {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
        osDelay(MsToTicks(500U));
    }
}

void Function_Tache2(void *argument)
{
    (void)argument;
    for (;;) {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6);
        osDelay(MsToTicks(1000U));
    }
}
