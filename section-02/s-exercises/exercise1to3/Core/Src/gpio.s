// DO NOT edit below
.syntax unified
.thumb
// DO NOT edit above
.cpu cortex-m0
.equ RCC_BASE, 0x40021000
.equ RCC_AHBENR, RCC_BASE + 0x14
.equ GPIO_MODER, 0x00
.equ GPIO_ODR, 0x14
.global my_gpio_init
.global my_gpio_toggle
.global my_hal_delay
.thumb_func
my_gpio_init:
    push {r4,r5}
    ldr r3, =RCC_AHBENR
    ldr r4, [r3]
    movs r5, #1
    lsls r5, r5, #17
    orrs r4, r5
    str r4, [r3]
    lsls r3, r1, #1
    movs r4, #3
    lsls r4, r3
    ldr r5, [r0, #GPIO_MODER]
    bics r5, r4
    lsls r2, r3
    orrs r5, r2
    str r5, [r0, #GPIO_MODER]
    pop {r4,r5}
    bx lr

.thumb_func
my_gpio_toggle:
    ldr r2, [r0, #GPIO_ODR]
    movs r3, #1
    lsls r3, r1
    eors r2, r3
    str r2, [r0, #GPIO_ODR]
    bx lr

.thumb_func
my_hal_delay:
    cmp r0, #0
    beq done
ms:
    ldr r1, =1998
cnt:
    subs r1, r1, #1
    bne cnt
    subs r0, r0, #1
    bne ms
done:
    bx lr
