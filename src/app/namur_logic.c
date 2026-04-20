#include "namur_logic.h"

static namur_fault_t classify_fault(uint16_t current_ua)
{
    if (current_ua < NAMUR_FAULT_LEAD_BREAK_UA) {
        return NAMUR_FAULT_LEAD_BREAK;
    }

    if (current_ua > NAMUR_FAULT_SHORT_CIRCUIT_UA) {
        return NAMUR_FAULT_SHORT_CIRCUIT;
    }

    return NAMUR_FAULT_NONE;
}

void namur_init(namur_state_t *state)
{
    uint8_t i;

    if (state == (void *)0) {
        return;
    }

    for (i = 0u; i < NAMUR_CHANNEL_COUNT; i++) {
        state->channels[i].latch_on = 0u;
    }
}

void namur_process(const namur_inputs_t *inputs, namur_state_t *state, namur_outputs_t *outputs)
{
    uint8_t i;

    if ((inputs == (void *)0) || (state == (void *)0) || (outputs == (void *)0)) {
        return;
    }

    outputs->global_fault_led_on = 0u;

    for (i = 0u; i < NAMUR_CHANNEL_COUNT; i++) {
        namur_channel_state_t *channel_state = &state->channels[i];
        namur_channel_output_t *channel_output = &outputs->channels[i];
        uint16_t current_ua = inputs->channels[i].current_ua;
        uint8_t dip_nc_mode = inputs->channels[i].dip_nc_mode;
        uint8_t logical_on;
        namur_fault_t fault;

        fault = classify_fault(current_ua);
        if (fault != NAMUR_FAULT_NONE) {
            channel_output->fault = fault;
            channel_output->logical_on = 0u;
            channel_output->led_on = 0u;
            outputs->global_fault_led_on = 1u;
            continue;
        }

        if (current_ua > NAMUR_SWITCH_ON_THRESHOLD_UA) {
            channel_state->latch_on = 1u;
        } else if (current_ua < NAMUR_SWITCH_OFF_THRESHOLD_UA) {
            channel_state->latch_on = 0u;
        } else {
            /* Keep previous latch state inside hysteresis region. */
        }

        logical_on = channel_state->latch_on;
        if (dip_nc_mode != 0u) {
            logical_on = (logical_on == 0u) ? 1u : 0u;
        }

        channel_output->fault = NAMUR_FAULT_NONE;
        channel_output->logical_on = logical_on;
        channel_output->led_on = logical_on;
    }
}
