# ADC · STM32F401CCU6

## ADC polling

ADC1 samples PA0. The loop starts a conversion, waits up to 100 ms, reads the 12-bit result and stops the peripheral. The display refresh uses a 200 ms delay.

[Application](TP2_P2_M1_ADC_Polling/Core/Src/main.c) · [CubeMX configuration](TP2_P2_M1_ADC_Polling/TP2_P2_M1_ADC_Polling.ioc)

[Build and wiring notes](../README.md)
