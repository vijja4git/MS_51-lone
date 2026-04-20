# WORKING LOGIC

## Processing Cycle
The firmware loop executes every `20 ms`:
1. Read DIP mode and measured current for each channel.
2. Evaluate NAMUR status through MCU-agnostic logic.
3. Drive channel LEDs and global fault LED.

## Channel Decision Rules
For each channel current `I` in microamps:

1. **Lead break fault**  
   If `I < 150`, classify as `FAULT_LEAD_BREAK`.

2. **Short circuit fault**  
   If `I > 6000`, classify as `FAULT_SHORT_CIRCUIT`.

3. **Normal range with hysteresis**
   - If `I > 2100`, latch ON.
   - If `I < 1200`, latch OFF.
   - If `1200 <= I <= 2100`, hold previous latched state.

## Output Rules
- Channel LED is forced OFF in any fault.
- In normal state:
  - DIP `0` (NO): output follows latched state.
  - DIP `1` (NC): output inverts latched state.
- Global fault LED is ON if either channel has a fault.

## ADC and Current Conversion
- ADC mode: 12-bit (`0..4095`).
- 8 samples are averaged per channel each cycle.
- Current conversion:
  - `I(uA) = ADC_counts * 5000(mV) * 1000 / (4095 * 500 ohm)`

