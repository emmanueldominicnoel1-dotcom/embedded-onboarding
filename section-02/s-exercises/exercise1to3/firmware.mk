# Use the supplied startup, SysTick, linker script and HAL for the F030R8.
HAL := $(BASE)/Drivers/STM32F0xx_HAL_Driver
CMSIS := $(BASE)/Drivers/CMSIS
BUILD := build/$(APP)
CC := arm-none-eabi-gcc
CPU := -mcpu=cortex-m0 -mthumb
FLAGS := $(CPU) -g -Og -Wall -ffunction-sections -fdata-sections -DUSE_HAL_DRIVER -DSTM32F030x8
FLAGS += -ICore/Inc -IDrivers/Inc -I$(TIM)/Inc -I$(BASE)/Core/Inc -I$(HAL)/Inc \
         -I$(CMSIS)/Include -I$(CMSIS)/Device/ST/STM32F0xx/Include $(CONFIG)
LINK := $(BASE)/stm32f030r8tx_flash.ld
MODULES := hal hal_cortex hal_dma hal_flash hal_flash_ex hal_pwr hal_pwr_ex hal_rcc hal_rcc_ex hal_uart hal_uart_ex
SRC := $(MAIN) $(EXTRA) $(GPIO_SRC) $(BASE)/startup_stm32f030x8.s \
       $(BASE)/Core/Src/syscalls.c $(BASE)/Core/Src/sysmem.c $(BASE)/Core/Src/system_stm32f0xx.c $(BASE)/Core/Src/stm32f0xx_it.c \
       $(BASE)/Core/Src/stm32f0xx_hal_msp.c \
       $(addprefix $(HAL)/Src/stm32f0xx_,$(addsuffix .c,$(MODULES)))
HEADERS := $(wildcard Core/Inc/*.h Drivers/Inc/*.h $(TIM)/Inc/*.h $(BASE)/Core/Inc/*.h $(HAL)/Inc/*.h)
.PHONY: all clean
all: $(BUILD).bin
$(BUILD).elf: $(SRC) $(HEADERS) $(LINK) $(MAKEFILE_LIST)
	mkdir -p build
	$(CC) $(FLAGS) $(SRC) -T$(LINK) --specs=nano.specs --specs=nosys.specs \
	    -Wl,--gc-sections,-Map=$(@:.elf=.map) -o $@
	arm-none-eabi-size $@
$(BUILD).bin: $(BUILD).elf
	arm-none-eabi-objcopy -O binary $< $@
clean:
	rm -rf build
