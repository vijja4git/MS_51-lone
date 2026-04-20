#include "ms51_registers.h"

void ms51_clock_init(void)
{
    /*
     * Minimal placeholder clock setup for SDCC builds.
     * Keep hardware-specific tuning localized in BSP.
     */
    CKDIV = 0x00u;
}
