# PLANNING

## Current Objective
Create a new MS51-only firmware repository for a 2-channel NAMUR interface using SDCC, with a production-style layered architecture and host-testable NAMUR logic that is isolated from MCU register code.

## Implementation Steps
1. Establish repository structure and required documents.
2. Define architecture boundaries:
   - `src/app/*` for MCU-agnostic NAMUR logic.
   - `src/bsp/ms51/*` for MS51 hardware and register interactions.
   - `include/*` for shared configuration and platform abstractions.
3. Implement NAMUR functional logic:
   - 2 channels, threshold and hysteresis behavior, fault handling, DIP NO/NC behavior.
   - Global fault aggregation.
4. Implement MS51 BSP:
   - clock, GPIO, ADC, delay, and platform glue.
   - keep register-level definitions in MS51 BSP area only.
5. Implement firmware application loop:
   - 20 ms cycle.
   - read and average ADC (8 samples), convert using 5V and 500-ohm shunt.
   - call NAMUR logic and drive outputs.
6. Implement host-side unit tests for NAMUR logic with platform mocks.
7. Implement Makefile targets:
   - `make` for firmware (`.ihx` and `.hex`).
   - `make test` for host tests.
8. Complete all documentation and cross-check consistency.

## Risks
- MS51 register naming can vary by header source; curated compatible register header may be needed.
- SDCC/device include path differences can break fresh-clone builds if not documented.
- Host tests could accidentally depend on embedded headers if include boundaries are unclear.

## Validation Plan
1. Build firmware using `make` and verify `.ihx` and `.hex` outputs.
2. Run `make test` and confirm all NAMUR logic tests pass.
3. Verify architectural boundaries by inspection:
   - no register headers included in `src/app/*`.
   - all register access in `src/bsp/ms51/*`.
4. Validate docs completeness and consistency with implementation.

## Progress Update
- Completed:
  - Mandatory repository structure creation.
  - NAMUR app layer implementation in `src/app/*`.
  - MS51 BSP implementation in `src/bsp/ms51/*`.
  - Main loop integration at 20 ms period in `src/main.c`.
  - Host tests and Makefile workflow.
  - Full docs set in `docs/*`.
  - Build and validation:
    - `make` generates `build/namur_ms51.ihx` and `build/namur_ms51.hex`.
    - `make test` passes host NAMUR logic tests.
- Remaining:
  - Final consistency sweep and git operations.
