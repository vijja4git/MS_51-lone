# PURPOSE

This repository contains **MS51-only** firmware for a 2-channel NAMUR input interface.

## System goals
- Process two independent NAMUR channels.
- Detect lead-break and short-circuit faults from measured current.
- Apply hysteresis-based normal-state switching with channel latch behavior.
- Support per-channel NO/NC output behavior selected via DIP input.
- Drive per-channel LEDs and a global fault LED.

## Architectural goals
- Keep NAMUR decision logic portable and testable on host.
- Keep MCU register access isolated to `src/bsp/ms51/*`.
- Build firmware using SDCC and produce `.ihx` + `.hex` artifacts.
- Provide a fresh-clone workflow for both firmware build and host tests.
