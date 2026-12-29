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

#include <string.h>
/* Objets definis dans main.c. */
extern UART_HandleTypeDef huart2;
extern osSemaphoreId_t myBinarySemHandle;

/* TaskB (haute) demarre avant TaskA et cree ce mutex pour proteger UART.
   Le semaphore binaire reste le mecanisme de synchronisation des taches. */
static osMutexId_t uartMutex;

static void Log(const char *msg)
{
    if (uartMutex == NULL) {
        Error_Handler();
    }
    if (osMutexAcquire(uartMutex, osWaitForever) != osOK) {
        Error_Handler();
    }
    if (HAL_UART_Transmit(&huart2, (uint8_t *)msg,
                         (uint16_t)strlen(msg), 100U) != HAL_OK) {
        (void)osMutexRelease(uartMutex);
        Error_Handler();
    }
    (void)osMutexRelease(uartMutex);
}

static void WaitRemaining(uint32_t start, uint32_t period)
{
    uint32_t elapsed = osKernelGetTickCount() - start;
    if (elapsed < period) {
        osDelay(period - elapsed);
    } else {
        osThreadYield();
    }
}

void TaskA(void *argument)
{
    (void)argument;
    const uint32_t period = MsToTicks(4000U);
    for (;;) {
        uint32_t activation = osKernelGetTickCount();
        if (osSemaphoreGetCount(myBinarySemHandle) == 0U) {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
            Log("TaskA : semaphore indisponible\r\n");
            /* PA0 Pull-up : appui a l'etat bas (bouton vers GND). */
            if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET) {
                Log("TaskA : liberation du semaphore\r\n");
                /* Eteindre avant release : B peut preempter A immediatement.
                   Rallumer si le release echoue. */
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
                if (osSemaphoreRelease(myBinarySemHandle) != osOK) {
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
                }
            }
        } else {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
            Log("TaskA : semaphore deja disponible\r\n");
        }
        WaitRemaining(activation, period);
    }
}

void TaskB(void *argument)
{
    (void)argument;
    const uint32_t period = MsToTicks(7000U);
    const uint32_t work = MsToTicks(5000U);
    const osMutexAttr_t attr = {
        .name = "uartMutex",
        .attr_bits = osMutexPrioInherit
    };
    if (myBinarySemHandle == NULL) {
        Error_Handler();
    }
    uartMutex = osMutexNew(&attr);
    if (uartMutex == NULL) {
        Error_Handler();
    }
    /* Le compteur initial doit etre nul. Verifier aussi apres regeneration. */
    if (osSemaphoreGetCount(myBinarySemHandle) != 0U) Error_Handler();
    for (;;) {
        uint32_t activation = osKernelGetTickCount();
        if (osSemaphoreAcquire(myBinarySemHandle, osWaitForever) != osOK) {
            Error_Handler();
        }
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        uint32_t start = osKernelGetTickCount();
        Log("TaskB : reveillee, traitement de 5 s\r\n");
        while ((uint32_t)(osKernelGetTickCount() - start) < work) {
            __NOP();
        }
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        Log("TaskB : traitement termine\r\n");
        /* La periode de 7 s inclut l'attente du semaphore. */
        WaitRemaining(activation, period);
    }
}
