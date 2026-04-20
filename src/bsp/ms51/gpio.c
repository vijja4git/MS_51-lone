#include <stdint.h>

#include "ms51_registers.h"

#define CH1_LED_MASK        0x01u
#define CH2_LED_MASK        0x02u
#define FAULT_LED_MASK      0x04u
#define CH1_DIP_MASK        0x08u
#define CH2_DIP_MASK        0x10u

void ms51_gpio_init(void)
{
    P2 &= (uint8_t)~(CH1_LED_MASK | CH2_LED_MASK | FAULT_LED_MASK);
}

uint8_t ms51_gpio_read_dip_nc_mode(uint8_t channel_index)
{
    if (channel_index == 0u) {
        return ((P2 & CH1_DIP_MASK) != 0u) ? 1u : 0u;
    }
    return ((P2 & CH2_DIP_MASK) != 0u) ? 1u : 0u;
}

void ms51_gpio_set_channel_led(uint8_t channel_index, uint8_t led_on)
{
    uint8_t mask = (channel_index == 0u) ? CH1_LED_MASK : CH2_LED_MASK;

    if (led_on != 0u) {
        P2 |= mask;
    } else {
        P2 &= (uint8_t)~mask;
    }
}

void ms51_gpio_set_global_fault_led(uint8_t led_on)
{
    if (led_on != 0u) {
        P2 |= FAULT_LED_MASK;
    } else {
        P2 &= (uint8_t)~FAULT_LED_MASK;
    }
}
