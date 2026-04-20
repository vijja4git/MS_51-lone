#include "platform.h"

void platform_init(void)
{
}

void platform_wait_cycle_ms(uint16_t period_ms)
{
    (void)period_ms;
}

void platform_read_inputs(platform_input_frame_t *frame)
{
    (void)frame;
}

void platform_write_outputs(const platform_output_frame_t *frame)
{
    (void)frame;
}
