# Timers · STM32F401CCU6

## TIM10 update flag

PB0 toggles after each update. With an 84 MHz timer clock, PSC = 799 and ARR = 52499 give a nominal 0.5 s between updates. Measure consecutive edges separately from a full LED cycle.

[Application](TP1_Support2_partie2/Core/Src/main.c) · [CubeMX configuration](TP1_Support2_partie2/TP1_Support2_partie2.ioc)

[Build and wiring notes](../README.md)
