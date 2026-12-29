# DMA · STM32F401CCU6

## Circular DMA

ADC1 converts PA0 continuously. DMA writes one word at a time to adcValue. This is a latest-sample display, so samples between two reads are overwritten.

[Application](TP2_P2_M2_ADC_DMA/Core/Src/main.c) · [CubeMX configuration](TP2_P2_M2_ADC_DMA/TP2_P2_M2_ADC_DMA.ioc)

[Build and wiring notes](../README.md)
