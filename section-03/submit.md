# Section 03 · NUCLEO-F030R8

Build from this folder with Arm GCC on PATH. Select one application per build.
The Makefile writes separate ELF and BIN files to `build/`.

| Exercise | Command | What to check on the board |
| --- | --- | --- |
| 1 | `make APP=polling` | LD2 on PA5 follows the active-low PC13 button. It turns off on release. |
| 2 | `make APP=interrupt` | The first falling edge on B1 turns LD2 on through EXTI4_15 and HAL_GPIO_EXTI_Callback. It stays on until reset. |
| 3 | `make APP=adc` | TIM3 triggers one ADC conversion every 100 µs. Watch `voltage` and `voltage_updates` in Live Expressions. |
| 3, continuous conversion | `make APP=continuous` | Continuous conversion and continuous DMA requests are both enabled. Each voltage update averages 60 conversions. |

## Sampling on A0

Connect the signal ground to board ground. Use PA0 (A0, ADC_IN0) with an input
between ground and VDDA. For a 3.3 V reference, raw codes 0, 2048 and 4095
correspond to about 0, 1.65 and 3.3 V. The two DMA callbacks process alternate
halves of the circular buffer. Live Expressions shows the latest result.

The timer runs at 48 MHz / 48 / 100 = 10 kHz. In continuous conversion mode
the first trigger starts a free-running sequence. Each 12-bit conversion takes
7.5 + 12.5 ADC clock cycles, so 12 MHz / 20 = 600 kHz nominal. Averaging 60
conversions yields 10,000 voltage updates per second. For exactly one raw
sample per timer event, the adc build disables continuous conversion. Both
builds keep continuous DMA requests and circular DMA enabled.
See [RM0360, ADC conversion modes](https://www.st.com/resource/en/reference_manual/rm0360-stm32f0x1-advanced-armbased-32bit-mcus-stmicroelectronics.pdf).

## Board configuration

[section-03.ioc](section-03.ioc) is based on the supplied NUCLEO-F030R8
CubeMX project. It records B1 on PC13 with falling-edge detection and LD2 on PA5.
The application in [main.c](Core/Src/main.c) selects the input mode, enables
the interrupt or starts ADC1, DMA1 and TIM3 in USER CODE blocks. The Makefile
reuses Section 01 startup, HAL and linker files and the Section 02 timer drivers.
The additional ADC files come from [ST HAL v1.7.8](https://github.com/STMicroelectronics/stm32f0xx-hal-driver/tree/v1.7.8).

Prepared with ChatGPT assistance. All four configurations cross-compiled.
Fresh CubeMX generation and physical board checks are pending.
