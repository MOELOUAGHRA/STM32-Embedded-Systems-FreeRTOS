# STM32F401 · Peripherals and FreeRTOS

Fourteen STM32CubeIDE projects for the **STM32F401CCU6**. I started with polling, moved timing and data transfer into peripherals, then explored what happens when two tasks compete for the CPU.

![Bench setup with two GPIO indicators](images/leds.webp)

## Lab index

| Folder | What to observe |
|---|---|
| [01 · GPIO](01-GPIO/) | Compare a timed blink, an active-low input and a rotating bit mask. |
| [02 · Interrupts](02-Interrupts/) | Count both edges of a button with EXTI0. |
| [03 · Timers](03-Timers/) | Derive a TIM10 update interval and compare it with PB0 transitions. |
| [04 · PWM](04-PWM/) | Change the duty cycle on TIM3 CH1 at 1 Hz and 10 kHz. |
| [05 · ADC](05-ADC/) | Wait for a single conversion on PA0. |
| [06 · DMA](06-DMA/) | Sample the same channel continuously into a one-word buffer. |
| [07 · FreeRTOS](07-FreeRTOS/) | Compare equal priorities, cooperative scheduling and preemption. |
| [08 · Semaphores](08-Semaphores/) | Wake a higher-priority task and serialize UART messages. |

Each folder links to the application C file and its CubeMX configuration. Use one project at a time. PA0 changes function between labs.

## Two checks worth making on the bench

**Timer clock.** For up-counting timers, the update rate is the timer input frequency divided by both register counts plus one.

| Timer | Clock | PSC | ARR | Nominal rate |
|---|---:|---:|---:|---:|
| TIM10 | 84 MHz | 799 | 52499 | 2 Hz |
| TIM3 | 84 MHz | 8399 | 9999 | 1 Hz |
| TIM3 | 84 MHz | 83 | 99 | 10 kHz |

These are calculated rates. With TIM10 I observed longer intervals in the Proteus simulation. Check the clock source, timer input and elapsed time between adjacent edges before changing a prescaler. A full cycle of the toggled output takes two update periods.

[Proteus LED circuit](images/proteus.webp) · [TIM3 configuration](images/tim3.webp) · [PWM bench photo](images/pwm.webp)

**ADC display.** Both variants use 3.3 × raw / 4095. A 12-bit reading of 2048 gives about 1.65 V. The two versions should agree for a stable input even though the [DMA configuration](images/dma.webp) refreshes the sample independently of the display.

| Estimated voltage | Output |
|---|---|
| Up to 0.5 V | All off |
| Above 0.5 V through 1 V | PA10, red |
| Above 1 V and below 2 V | PA11, green |
| 2 V and above | PA12, orange |

## Task timing

A high GPIO level marks the interval between two writes. A task can be preempted inside that interval, leaving its LED on. I compare [equal priority](images/tasks.webp) with [higher priority for B](images/priority.webp) before introducing the [binary semaphore](images/semaphore.webp). The semaphore signals work. The separate mutex protects the shared UART.

## Build from a clean clone

1. Install STM32CubeIDE and the local **STM32CubeF4 V1.28.3** firmware package. Use Python 3.9+ for the two scripts.
2. From the repository root run `python check_labs.py`. This checks project metadata and selected configuration constants without an SDK.
3. Run `python restore.py "PATH_TO_STM32Cube_FW_F4_V1.28.3"` to copy HAL, CMSIS and the required FreeRTOS sources from that local package. Pass a group such as `04-PWM` as a second argument to prepare just that group.
4. In CubeIDE import **Existing Projects into Workspace**, select the desired lab directory and build the Debug configuration. Do this before any CubeMX regeneration. Several task and peripheral initialization routines are maintained directly in C.

Use a current-limiting resistor for each external LED and a common ground. Use the board's 3.3 V range for the potentiometer on PA0. Check the board pinout against the selected project before wiring.

Vendor drivers and build outputs are excluded. Generated startup files and configuration headers retain their original notices. A configuration check does not establish a successful ARM build or hardware timing.

---

[Mohammed El Ouaghra](https://github.com/MOELOUAGHRA) · [Project page](https://moelouaghra.vercel.app/projects/stm32/)
