#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "namur_logic.h"

static void test_fault_thresholds(void)
{
    namur_state_t state;
    namur_inputs_t inputs;
    namur_outputs_t outputs;

    namur_init(&state);
    memset(&inputs, 0, sizeof(inputs));

    inputs.channels[0].current_ua = 149u;
    inputs.channels[0].dip_nc_mode = 0u;
    inputs.channels[1].current_ua = 6001u;
    inputs.channels[1].dip_nc_mode = 0u;

    namur_process(&inputs, &state, &outputs);

    assert(outputs.channels[0].fault == NAMUR_FAULT_LEAD_BREAK);
    assert(outputs.channels[0].led_on == 0u);
    assert(outputs.channels[1].fault == NAMUR_FAULT_SHORT_CIRCUIT);
    assert(outputs.channels[1].led_on == 0u);
    assert(outputs.global_fault_led_on == 1u);
}

static void test_hysteresis_hold_and_latch(void)
{
    namur_state_t state;
    namur_inputs_t inputs;
    namur_outputs_t outputs;

    namur_init(&state);
    memset(&inputs, 0, sizeof(inputs));

    inputs.channels[0].current_ua = 2200u;
    namur_process(&inputs, &state, &outputs);
    assert(outputs.channels[0].logical_on == 1u);

    inputs.channels[0].current_ua = 1500u;
    namur_process(&inputs, &state, &outputs);
    assert(outputs.channels[0].logical_on == 1u);

    inputs.channels[0].current_ua = 1100u;
    namur_process(&inputs, &state, &outputs);
    assert(outputs.channels[0].logical_on == 0u);
}

static void test_nc_inversion_normal_only(void)
{
    namur_state_t state;
    namur_inputs_t inputs;
    namur_outputs_t outputs;

    namur_init(&state);
    memset(&inputs, 0, sizeof(inputs));

    inputs.channels[0].current_ua = 2200u;
    inputs.channels[0].dip_nc_mode = 1u;
    namur_process(&inputs, &state, &outputs);
    assert(outputs.channels[0].fault == NAMUR_FAULT_NONE);
    assert(outputs.channels[0].logical_on == 0u);
    assert(outputs.channels[0].led_on == 0u);

    inputs.channels[0].current_ua = 100u;
    namur_process(&inputs, &state, &outputs);
    assert(outputs.channels[0].fault == NAMUR_FAULT_LEAD_BREAK);
    assert(outputs.channels[0].logical_on == 0u);
    assert(outputs.channels[0].led_on == 0u);
}

int main(void)
{
    test_fault_thresholds();
    test_hysteresis_hold_and_latch();
    test_nc_inversion_normal_only();
    puts("All NAMUR logic tests passed.");
    return 0;
}
