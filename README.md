## MS51 NAMUR 2-Channel Firmware (SDCC)

MS51-only firmware repository for a 2-channel NAMUR input interface with:

- portable NAMUR decision logic (`src/app`)
- MS51 BSP/register code (`src/bsp/ms51`)
- SDCC firmware build (`make`)
- host-side unit tests (`make test`)

## Quick Start

See:

- Setup + commands: `docs/SETUP_AND_COMMANDS.md`
- Testing details: `docs/TESTING.md`
- Hardware mapping: `docs/HARDWARE_CONNECTIONS.md`
- Logic behavior: `docs/WORKING_LOGIC.md`
- Voltage/current conversion assumptions: `docs/VOLTAGE_REFERENCES.md`
- Architecture intent: `docs/PURPOSE.md`
- Decision traceability: `docs/DECISION_LOG.md`

## Build

```sh
make
```

Produces:

- `build/namur_ms51.ihx`
- `build/namur_ms51.hex`

## Test

```sh
make test
```
