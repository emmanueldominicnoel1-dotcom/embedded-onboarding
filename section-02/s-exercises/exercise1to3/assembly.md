# GPIO on Cortex-M0

The starter targets the L4. Thumb-1 needs a register mask for OR, two-operand
variable shifts and flag-setting ALU forms. Saving r4 and r5 keeps the C caller's
registers intact. The delay assumes the reset clock of 8 MHz without HAL setup.

| Line or group | Effect and purpose |
| --- | --- |
| .syntax unified, .thumb, .cpu cortex-m0 | Unified syntax, Thumb instructions, M0 encoding checks |
| .equ RCC_BASE | RCC peripheral start |
| .equ RCC_AHBENR | AHB enable register at RCC + 0x14 |
| .equ GPIO_MODER | Port mode register at offset zero |
| .equ GPIO_ODR | Output latch at offset 0x14 |
| .global (each routine) | Symbol visibility for C linkage |
| .thumb_func and function labels | Thumb entry points for C calls |
| push {r4,r5} | Preserve caller state |
| ldr r3, =RCC_AHBENR | Clock control address |
| ldr r4, [r3] | Existing clock enables |
| movs r5, #1 | Single-bit mask seed |
| lsls r5, r5, #17 | GPIOA clock bit |
| orrs r4, r5 | Keep other clocks enabled |
| str r4, [r3] | Enable GPIOA before port access |
| lsls r3, r1, #1 | Two mode bits per pin |
| movs r4, #3 | Pair of ones |
| lsls r4, r3 | Mask over selected mode field |
| ldr r5, [r0, #GPIO_MODER] | Current pin modes |
| bics r5, r4 | Clear only the selected pair |
| lsls r2, r3 | Align new mode |
| orrs r5, r2 | Merge mode into cleared field |
| str r5, [r0, #GPIO_MODER] | Apply PA5 output mode |
| pop {r4,r5} | Restore caller state |
| bx lr (each function) | Return to C |
| ldr r2, [r0, #GPIO_ODR] | Read port output latch |
| movs r3, #1 | Seed toggle mask |
| lsls r3, r1 | Select LED bit |
| eors r2, r3 | Flip only that bit |
| str r2, [r0, #GPIO_ODR] | Write toggled state |
| cmp r0, #0 | Zero delay check |
| beq done | Avoid underflow |
| ms: ldr r1, =1998 | Reload approximate 1 ms count at 8 MHz |
| cnt: subs r1, r1, #1 | Count down and update zero flag |
| bne cnt | Repeat until zero |
| subs r0, r0, #1 | One fewer millisecond |
| bne ms | Repeat for remaining milliseconds |
| done | Shared return point |
