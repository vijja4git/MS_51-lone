#ifndef PLATFORM_MS51_H
#define PLATFORM_MS51_H

#include <stdint.h>

#include "platform.h"

void platform_init(void);
void platform_wait_cycle_ms(uint16_t period_ms);
void platform_read_inputs(platform_input_frame_t *frame);
void platform_write_outputs(const platform_output_frame_t *frame);

void ms51_clock_init(void);
void ms51_gpio_init(void);
void ms51_adc_init(void);
void ms51_delay_wait_ms(uint16_t period_ms);

uint8_t ms51_gpio_read_dip_nc_mode(uint8_t channel_index);
void ms51_gpio_set_channel_led(uint8_t channel_index, uint8_t led_on);
void ms51_gpio_set_global_fault_led(uint8_t led_on);
uint16_t ms51_adc_read_average_counts(uint8_t channel_index);
uint16_t ms51_adc_read_channel_current_ua(uint8_t channel_index);

#endif /* PLATFORM_MS51_H */
