#include "stm32f0xx.h"
#include "gpio.h"

int main(void)
{
    my_gpio_init(GPIOA_BASE, 5, 0x01);
    while (1) {
        my_gpio_toggle(GPIOA_BASE, 5);
        my_hal_delay(100);
    }
}
