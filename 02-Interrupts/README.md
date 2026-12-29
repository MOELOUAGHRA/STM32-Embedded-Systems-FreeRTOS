# Interrupts · STM32F401CCU6

## External interrupt

Both edges on PA0 reach EXTI0. Each callback toggles PB0, so one clean press and release gives two toggles. Contact bounce may add edges.

[Application](TP1_Support2_partie1/Core/Src/main.c) · [CubeMX configuration](TP1_Support2_partie1/TP1_Support2_partie1.ioc)

[Build and wiring notes](../README.md)
