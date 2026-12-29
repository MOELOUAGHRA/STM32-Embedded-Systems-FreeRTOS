# GPIO · STM32F401CCU6

## Blink

PA10 toggles every 300 ms. A full on/off cycle takes 600 ms.

[Application](TP1_SYS_TMP_REEL/Core/Src/main.c) · [CubeMX configuration](TP1_SYS_TMP_REEL/TP1_SYS_TMP_REEL.ioc)

## Button polling

PA0 uses a pull-up. Pressing the button pulls PA0 low and switches PA10 on.

[Application](TP1_partie2/Core/Src/main.c) · [CubeMX configuration](TP1_partie2/TP1_partie2.ioc)

## Seven outputs

One output at a time moves from PB0 to PB6 in 500 ms steps.

[Application](TP1_partie3/Core/Src/main.c) · [CubeMX configuration](TP1_partie3/TP1_partie3.ioc)

[Build and wiring notes](../README.md)
