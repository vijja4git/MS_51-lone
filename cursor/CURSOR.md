# CURSOR WORKING CONTEXT

## Scope
MS51-only firmware for a 2-channel NAMUR interface with SDCC firmware build and host-run logic tests. N76E003 compatibility is intentionally excluded.

## File Responsibilities
- `src/main.c`
  - Application orchestration loop (20 ms period).
  - Bridges platform input/output frames and NAMUR app types.
- `include/namur_config.h`
  - Shared constants for thresholds, hysteresis window, ADC assumptions, and loop period.
- `src/app/namur_types.h`
  - Pure NAMUR domain types: channel input/output, fault enum, state model.
- `src/app/namur_logic.h` / `src/app/namur_logic.c`
  - MCU-independent behavior:
    - fault classification (<150 uA lead break, >6000 uA short circuit),
    - hysteresis latch (>2100 ON, <1200 OFF, hold in band),
    - NO/NC DIP behavior in normal (non-fault) state,
    - channel LED off during fault,
    - global fault LED aggregation.
- `include/platform.h`
  - Hardware abstraction consumed by `main.c`.
- `src/bsp/ms51/*`
  - MS51-only implementation:
    - `clock.c`: explicit no-op clock placeholder (safe baseline for curated header).
    - `gpio.c`: DIP reads and LED writes.
    - `adc.c`: ADC init, 8-sample averaging, and ADC-to-uA conversion.
    - `delay.c`: blocking delay primitive.
    - `platform_ms51.c`: platform facade wiring app-facing platform API to BSP modules.
    - `ms51_registers.h`: local boundary include to curated register definitions.
- `external/nuvoton/ms51/include/MS51_16K.h`
  - Curated minimal SDCC-friendly register declarations (avoids Keil-only chains).
- `tests/test_namur_logic.c`
  - Host unit tests validating mandatory behavior.
- `tests/mocks/mock_platform.c`
  - Host-only stub for platform link completeness in test context.
- `Makefile`
  - `make` firmware build to `.ihx` and `.hex`.
  - `make test` host test compile/run.
- `docs/*`
  - Requirements intent, behavior narrative, setup, testing, hardware mapping, and architectural decisions.

## Call Flow
1. `main()` calls `platform_init()` and `namur_init()`.
2. Every `NAMUR_MAIN_LOOP_PERIOD_MS` (20 ms):
   - `platform_read_inputs()` acquires DIP state and converted current in uA per channel.
   - `namur_process()` computes channel logical output and faults from pure input/state.
   - `platform_write_outputs()` drives channel LEDs and global fault LED.
   - `platform_wait_cycle_ms(20)` delays until next cycle.

## Dependency Graph
- Application layer:
  - `src/main.c` -> `include/platform.h`, `src/app/namur_logic.h`, `include/namur_config.h`
  - `src/app/namur_logic.c` -> `src/app/namur_logic.h`, `src/app/namur_types.h`, `include/namur_config.h`
- Platform abstraction:
  - `include/platform.h` is the single API boundary seen by `main.c`.
- MS51 BSP:
  - `src/bsp/ms51/platform_ms51.c` -> `platform_ms51.h`, `platform.h`, `namur_config.h`
  - `clock.c`, `gpio.c`, `adc.c`, `delay.c` -> `platform_ms51.h`, `ms51_registers.h`
  - `ms51_registers.h` -> `external/nuvoton/ms51/include/MS51_16K.h`
- Tests:
  - `tests/test_namur_logic.c` -> `src/app/namur_logic.h`, `src/app/namur_types.h`, `include/namur_config.h`

## What Changed and Why
- Replaced initial inconsistent symbol set with one cohesive API (`namur_inputs_t`, `namur_outputs_t`, `namur_state_t`) to keep compilation deterministic.
- Enforced strict isolation:
  - No register headers or MCU specifics in `src/app/*`.
  - Register interactions only within `src/bsp/ms51/*`.
- Added curated MS51 header with a minimal register subset and explicit SDCC-only guard to keep compatibility assumptions visible and documented.
- Adjusted `clock.c` to a no-op placeholder after SDCC validation showed `CKDIV` is not defined in the curated subset; this preserves clean builds while keeping the extension point explicit for board-specific clock setup.
- Added host tests to lock threshold/fault/hysteresis/NO-NC behavior independent of hardware.
- Added complete setup/build/test documentation so a fresh clone can run both firmware and host verification workflows.
