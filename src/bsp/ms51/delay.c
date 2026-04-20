#include <stdint.h>

void ms51_delay_wait_ms(uint16_t period_ms)
{
    volatile uint16_t ms;
    volatile uint8_t loops;

    for (ms = 0u; ms < period_ms; ms++) {
        for (loops = 0u; loops < 200u; loops++) {
            /* Busy-wait placeholder calibrated per board/clock. */
        }
    }
}
