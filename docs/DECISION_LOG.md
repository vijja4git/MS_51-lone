# Decision Log

## Decision: Keep NAMUR logic fully MCU-independent in `src/app/*`
- **Alternatives considered**
  - Embed threshold and DIP behavior directly in `main.c`.
  - Implement per-channel logic in BSP modules.
- **Why alternatives were rejected**
  - Mixing decision logic into `main.c` or BSP couples behavior to register-level code and prevents host-side verification.
  - It weakens portability and makes behavior changes risky.
- **Impact/Risk**
  - Positive: deterministic, testable core behavior independent of MS51 details.
  - Risk: requires explicit mapping code between platform frames and app frames.

## Decision: Curate a minimal SDCC-compatible `MS51_16K.h` subset
- **Alternatives considered**
  - Depend on a full vendor BSP header chain that can include Keil-specific constructs.
  - Omit a register header and mock all registers unconditionally.
- **Why alternatives were rejected**
  - Full vendor chains often introduce toolchain friction for fresh clones with SDCC.
  - Omitting register declarations entirely makes firmware builds unrealistic.
- **Impact/Risk**
  - Positive: build stability with SDCC while keeping register access in one place.
  - Risk: subset may need expansion for board-specific features; documented and localized.

## Decision: Keep baseline clock init as explicit no-op placeholder
- **Alternatives considered**
  - Write to assumed clock divider/register symbols immediately in baseline.
  - Pull in a larger vendor-specific header just for clock symbols.
- **Why alternatives were rejected**
  - Assumed symbols can break SDCC builds when register maps differ.
  - Pulling larger vendor chains increases compatibility and maintenance risk.
- **Impact/Risk**
  - Positive: deterministic compilation from fresh clone with curated header subset.
  - Risk: production board must add validated clock configuration in `src/bsp/ms51/clock.c`.

## Decision: 20 ms cooperative polling loop in `main.c`
- **Alternatives considered**
  - Interrupt-driven scheduling.
  - RTOS task model.
- **Why alternatives were rejected**
  - Requirements only mandate a 20 ms loop and simple deterministic processing.
  - More complex scheduling increases integration burden without clear benefit here.
- **Impact/Risk**
  - Positive: transparent execution flow and straightforward timing intent.
  - Risk: busy-wait delay is coarse in this baseline and should be calibrated for production.

## Decision: ADC current conversion in BSP from averaged counts
- **Alternatives considered**
  - Pass raw ADC counts into app logic and convert there.
  - Use floating-point conversion.
- **Why alternatives were rejected**
  - App should reason in domain units (uA) and stay free of hardware scaling concerns.
  - Integer arithmetic is predictable and efficient for 8051 targets.
- **Impact/Risk**
  - Positive: clear separation of responsibilities and efficient runtime behavior.
  - Risk: conversion assumptions (5V, 500 ohm) must match hardware; documented in docs.
