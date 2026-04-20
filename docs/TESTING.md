# TESTING

## Scope
Two levels of verification are implemented:

1. **Host unit tests** for `src/app/namur_logic.c` using `cc`.
2. **Firmware build verification** with SDCC producing `.ihx` and `.hex`.

## Unit tests (`make test`)
The host test executable compiles:

- `tests/test_namur_logic.c`
- `tests/mocks/mock_platform.c`
- `src/app/namur_logic.c`

Covered behavior:

- Lead-break fault threshold (`< 150 uA`).
- Short-circuit fault threshold (`> 6000 uA`).
- Hysteresis ON transition (`> 2100 uA`) and OFF transition (`< 1200 uA`).
- Hysteresis hold region (`1200..2100 uA`) preserving prior latch.
- NO/NC DIP behavior (invert in normal state only).
- Channel LED forced OFF during faults.
- Global fault LED ON when any channel faults.
- Channel independence across two channels.

## Firmware build (`make`)
`make` compiles MS51 firmware sources with SDCC and links:

- `src/main.c`
- `src/app/namur_logic.c`
- `src/bsp/ms51/clock.c`
- `src/bsp/ms51/gpio.c`
- `src/bsp/ms51/adc.c`
- `src/bsp/ms51/delay.c`
- `src/bsp/ms51/platform_ms51.c`

Artifacts:

- `build/namur_ms51.ihx`
- `build/namur_ms51.hex`

## Recommended bring-up validation (on hardware)
1. Verify both channels detect expected current bands:
   - fault-low, normal/hysteresis, fault-high.
2. Toggle DIP switches in normal bands and confirm NO/NC inversion behavior.
3. Confirm global fault LED responds when either channel faults.
4. Measure cycle timing near 20 ms and adjust delay calibration if needed.
