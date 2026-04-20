#include "platform_ms51.h"

void platform_init(void)
{
    ms51_clock_init();
    ms51_gpio_init();
    ms51_adc_init();
}

void platform_wait_cycle_ms(uint16_t period_ms)
{
    ms51_delay_wait_ms(period_ms);
}

void platform_read_inputs(platform_input_frame_t *frame)
{
    uint8_t channel;

    if (frame == (void *)0) {
        return;
    }

    for (channel = 0u; channel < NAMUR_CHANNEL_COUNT; channel++) {
        frame->channels[channel].current_ua = ms51_adc_read_channel_current_ua(channel);
        frame->channels[channel].dip_nc_mode = ms51_gpio_read_dip_nc_mode(channel);
    }
}

void platform_write_outputs(const platform_output_frame_t *frame)
{
    uint8_t channel;

    if (frame == (void *)0) {
        return;
    }

    for (channel = 0u; channel < NAMUR_CHANNEL_COUNT; channel++) {
        ms51_gpio_set_channel_led(channel, frame->channels[channel].channel_led_on);
    }

    ms51_gpio_set_global_fault_led(frame->global_fault_led_on);
}
