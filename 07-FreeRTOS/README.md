# FreeRTOS · STM32F401CCU6

## Task startup

Two tasks toggle PA5 and PA6 with delays of 500 and 1,000 ms. Each full blink takes two toggles.

[Application](TP3_P1_Preparation/Core/Src/tp3_app.c) · [CubeMX configuration](TP3_P1_Preparation/TP3_P1_Preparation.ioc)

## Equal priority

Both tasks have normal priority. A uses PA5 with 2 s of busy time every 4 s. B uses PA6 with 1 s every 3 s. The busy loop counts elapsed ticks, including time spent preempted.

[Application](TP3_P2_M1_Essai1_PrioritesEgales/Core/Src/tp3_app.c) · [CubeMX configuration](TP3_P2_M1_Essai1_PrioritesEgales/TP3_P2_M1_Essai1_PrioritesEgales.ioc)

## Cooperative scheduling

With preemption disabled, a ready task waits until the running task blocks or yields. Compare the LED edges with the equal-priority preemptive case.

[Application](TP3_P2_M1_Essai2_SansPreemption/Core/Src/tp3_app.c) · [CubeMX configuration](TP3_P2_M1_Essai2_SansPreemption/TP3_P2_M1_Essai2_SansPreemption.ioc)

## Different priorities

B has high priority while A runs at normal priority. PA5 can remain high while B executes. A lit LED alone cannot establish which task is running.

[Application](TP3_P2_M1_Essai3_PrioritesDifferentes/Core/Src/tp3_app.c) · [CubeMX configuration](TP3_P2_M1_Essai3_PrioritesDifferentes/TP3_P2_M1_Essai3_PrioritesDifferentes.ioc)

[Build and wiring notes](../README.md)
