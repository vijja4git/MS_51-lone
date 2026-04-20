#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

#include "namur_config.h"

typedef struct {
    uint8_t dip_nc_mode;
    uint16_t current_ua;
} platform_channel_input_t;

typedef struct {
    uint8_t channel_led_on;
} platform_channel_output_t;

typedef struct {
    platform_channel_input_t channels[NAMUR_CHANNEL_COUNT];
} platform_input_frame_t;

typedef struct {
    platform_channel_output_t channels[NAMUR_CHANNEL_COUNT];
    uint8_t global_fault_led_on;
} platform_output_frame_t;

void platform_init(void);
void platform_wait_cycle_ms(uint16_t period_ms);
void platform_read_inputs(platform_input_frame_t *frame);
void platform_write_outputs(const platform_output_frame_t *frame);

#endif /* PLATFORM_H */
