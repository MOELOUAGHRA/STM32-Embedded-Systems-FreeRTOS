# PWM · STM32F401CCU6

## Button-controlled duty cycle

TIM3 CH1 on PA6 runs at 1 Hz. A falling edge on PA0 steps CCR1 by 1,000 counts, wrapping from 100% to 10%. The callback rejects presses within 200 ms of the previous accepted press.

[Application](TP2_P1_M1_PWM_1Hz/Core/Src/main.c) · [CubeMX configuration](TP2_P1_M1_PWM_1Hz/TP2_P1_M1_PWM_1Hz.ioc)

## LED fade

TIM3 CH1 on PA6 runs at 10 kHz. The loop updates the duty cycle every 10 ms. LED brightness changes much more slowly than the carrier.

[Application](TP2_P1_M2_PWM_10kHz/Core/Src/main.c) · [CubeMX configuration](TP2_P1_M2_PWM_10kHz/TP2_P1_M2_PWM_10kHz.ioc)

[Build and wiring notes](../README.md)
