# HARDWARE CONNECTIONS

## Target MCU and approach
- MCU family: Nuvoton MS51 only.
- Firmware is split into:
  - application logic (`src/app/*`) for NAMUR behavior,
  - board support package (`src/bsp/ms51/*`) for registers and pins.

## Example pin assignment used in BSP
The current BSP implementation models these pins in `src/bsp/ms51/gpio.c`:

- Channel 1 LED: `P2.0`
- Channel 2 LED: `P2.1`
- Global fault LED: `P2.2`
- Channel 1 DIP (NC select): `P2.3`
- Channel 2 DIP (NC select): `P2.4`

ADC inputs in `src/bsp/ms51/platform_ms51.c`:
- Channel 1 current sense: ADC channel 0
- Channel 2 current sense: ADC channel 1

## Notes for hardware bring-up
1. Ensure NAMUR loop current is converted by a 500-ohm shunt resistor.
2. Confirm ADC input protection and filtering for industrial wiring environments.
3. If board pin mapping differs, update only BSP files (`gpio.c`, `platform_ms51.c`) and keep app logic unchanged.

