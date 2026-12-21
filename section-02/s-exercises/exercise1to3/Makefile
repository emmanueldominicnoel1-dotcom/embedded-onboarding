APP ?= blink
BASE := ../../../section-01/blinky
TIM := Drivers
ifeq ($(APP),asm)
MAIN := Core/Src/asm_main.c
EXTRA := Core/Src/gpio.s
else ifeq ($(APP),blink)
MAIN := $(BASE)/Core/Src/main.c
else ifeq ($(APP),callbacks)
MAIN := Core/Src/main.c
EXTRA := $(TIM)/Src/stm32f0xx_hal_tim.c $(TIM)/Src/stm32f0xx_hal_tim_ex.c
CONFIG := -DUSE_TIM_CALLBACKS
else
$(error Choose APP=blink, asm or callbacks)
endif
GPIO_SRC := Drivers/Src/stm32f0xx_hal_gpio.c
include firmware.mk
