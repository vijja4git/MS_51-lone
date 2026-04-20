# VOLTAGE REFERENCES

This project converts MS51 ADC readings to NAMUR loop current using these fixed
assumptions:

- ADC reference voltage: **5.000 V**
- ADC resolution: **12-bit** (`0..4095`)
- Shunt resistor: **500 ohm**

## Conversion Formula

1. `V_shunt(mV) = ADC_counts * Vref(mV) / ADC_max`
2. `I(uA) = V_shunt(mV) * 1000 / R(ohm)`

Combined integer implementation used in `platform_ms51.c`:

`I(uA) = ADC_counts * Vref(mV) * 1000 / (ADC_max * R(ohm))`

With configured constants:

`I(uA) = ADC_counts * 5000 * 1000 / (4095 * 500)`

### Example points

- 0 counts -> 0 uA
- 983 counts (~1.2 V shunt) -> ~2400 uA
- 1720 counts (~2.1 V shunt) -> ~4200 uA

The example points illustrate conversion behavior only; NAMUR logical
thresholds remain fixed by current values in `include/namur_config.h`.
