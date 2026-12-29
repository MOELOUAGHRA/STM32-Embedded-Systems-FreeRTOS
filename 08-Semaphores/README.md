# Semaphores · STM32F401CCU6

## Binary semaphore

A samples active-low PA0 on a 4 s schedule and releases an initially empty semaphore. B waits for it, raises PA5 and stays busy for 5 s. Its 7 s period includes the wait. A separate priority-inheriting mutex protects USART2 on PA2 and PA3 at 115200 baud.

[Application](TP3_P2_M2_Semaphore/Core/Src/tp3_app.c) · [CubeMX configuration](TP3_P2_M2_Semaphore/TP3_P2_M2_Semaphore.ioc)

[Build and wiring notes](../README.md)
