#include <stdint.h>

#include "namur_config.h"
#include "namur_logic.h"
#include "platform.h"

static void map_inputs(const platform_input_frame_t *platform_inputs,
                       namur_inputs_t *namur_inputs)
{
    uint8_t i;

    for (i = 0u; i < NAMUR_CHANNEL_COUNT; i++) {
        namur_inputs->channels[i].current_ua = platform_inputs->channels[i].current_ua;
        namur_inputs->channels[i].dip_nc_mode = platform_inputs->channels[i].dip_nc_mode;
    }
}

static void map_outputs(const namur_outputs_t *namur_outputs,
                        platform_output_frame_t *platform_outputs)
{
    uint8_t i;

    for (i = 0u; i < NAMUR_CHANNEL_COUNT; i++) {
        platform_outputs->channels[i].channel_led_on = namur_outputs->channels[i].led_on;
    }
    platform_outputs->global_fault_led_on = namur_outputs->global_fault_led_on;
}

int main(void)
{
    namur_state_t namur_state;
    namur_inputs_t namur_inputs;
    namur_outputs_t namur_outputs;
    platform_input_frame_t platform_inputs;
    platform_output_frame_t platform_outputs;

    platform_init();
    namur_init(&namur_state);

    while (1) {
        platform_read_inputs(&platform_inputs);
        map_inputs(&platform_inputs, &namur_inputs);
        namur_process(&namur_inputs, &namur_state, &namur_outputs);
        map_outputs(&namur_outputs, &platform_outputs);
        platform_write_outputs(&platform_outputs);
        platform_wait_cycle_ms(NAMUR_MAIN_LOOP_PERIOD_MS);
    }
}
