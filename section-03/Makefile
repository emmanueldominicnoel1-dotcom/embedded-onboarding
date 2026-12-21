APP ?= polling
BASE := ../section-01/blinky
SUPPORT := ../section-02/s-exercises/exercise1to3
TIM := $(SUPPORT)/Drivers
GPIO_SRC := $(BASE)/Drivers/STM32F0xx_HAL_Driver/Src/stm32f0xx_hal_gpio.c
MAIN := Core/Src/main.c
ifeq ($(APP),polling)
CONFIG := -DPOLLING
else ifeq ($(APP),interrupt)
CONFIG := -DBUTTON_IRQ
else ifneq ($(filter adc continuous,$(APP)),)
CONFIG := -DSAMPLE_ADC
ifeq ($(APP),continuous)
CONFIG += -DCONTINUOUS
endif
EXTRA := Drivers/Src/stm32f0xx_hal_adc.c Drivers/Src/stm32f0xx_hal_adc_ex.c \
         $(TIM)/Src/stm32f0xx_hal_tim.c $(TIM)/Src/stm32f0xx_hal_tim_ex.c
else
$(error Choose APP=polling, interrupt, adc or continuous)
endif
include $(SUPPORT)/firmware.mk
