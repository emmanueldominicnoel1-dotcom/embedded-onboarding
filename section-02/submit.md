# Section 02 · NUCLEO-F030R8

Run these commands in [exercise1to3](s-exercises/exercise1to3) with Arm GCC on PATH.
Each build produces a separate ELF and BIN in `build/`.

| Exercise | Command | Expected behavior |
| --- | --- | --- |
| 1 | `make APP=blink` | LD2 on PA5 alternates every 500 ms using the replacement GPIO driver. |
| 2 | `make APP=asm` | PA5 toggles roughly every 100 ms at the 8 MHz reset clock. See [line notes](s-exercises/exercise1to3/assembly.md). |
| 3 | `make APP=callbacks` | B1 on PC13 toggles LD2 on a falling edge. TIM3 schedules a USART2 message every second. TX completion toggles LD2 as well. |
| 4 | [Flag and commands](s-exercises/exercise4/flag.txt) | Static inspection on an Arm Mac with nm, objdump and GDB. |

The build uses the Section 01 board startup and linker script. The local GPIO
driver replaces Init, WritePin and TogglePin while keeping the other HAL functions.
The callback build uses ST's [EXTI tutorial](https://wiki.st.com/stm32mcu/wiki/Getting_started_with_EXTI)
and [registration tutorial](https://community.st.com/t5/stm32-mcus/how-to-use-register-callbacks-in-stm32/ta-p/580499).
TIM3 divides 48 MHz by 48,000 and then 1,000. Watch USART2 TX on PA2 at
38,400 baud, 8N1. The timer handler only sets a flag so transmission starts in main.

Additional timer drivers come from [ST HAL v1.7.8](https://github.com/STMicroelectronics/stm32f0xx-hal-driver/tree/v1.7.8).
Prepared with ChatGPT assistance. Cross-compiled, physical tests pending.
