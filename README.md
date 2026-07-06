# ACS712 — Hall-effect current sensor

Sample sketch for the **[Current Sensor 30A ACS712](https://circuit.rocks/products/current-sensor-30a-acs712)**, sold by [Circuitrocks](https://circuit.rocks/).

Reads the analog output of an ACS712 Hall-effect current sensor and prints the current in amperes. Auto-calibrates zero on startup. **No external library required.**

## What you need

- 1x ACS712 module (the 30A version — see variants below for 5A / 20A)
- 1x Arduino Uno (or compatible 5V board)
- Jumper wires
- A DC load to measure (motor, LED strip, small pump, etc.)
- Wire suitable for your load's current

## Wiring

| ACS712 pin      | Connect to      |
|-----------------|-----------------|
| VCC             | Arduino 5V      |
| GND             | Arduino GND     |
| OUT             | Arduino A0      |
| Screw terminal 1| Load supply +   |
| Screw terminal 2| Load +          |

The two screw terminals go **in series** with the load. Current flows: supply → terminal 1 → module → terminal 2 → load → GND. Don't confuse this with the VCC/GND on the module — those are 5 V power for the module's own logic and don't carry the load current.

> **Safety:** the ACS712 electrically isolates the load side from the logic side (that's the whole point of Hall-effect sensing). But the load-side terminals carry whatever current the load draws. For mains AC, use an enclosed module rated for mains, correct-gauge wire, and proper isolation practices. This sample assumes low-voltage DC loads (motors, LEDs, hobby stuff).

## ACS712 variants

The module comes in three sensitivities. **Set `SENSITIVITY_V_PER_A` in the sketch to match yours:**

| Part      | Range | Sensitivity     |
|-----------|-------|-----------------|
| ACS712-05B| ±5 A  | 185 mV/A        |
| ACS712-20A| ±20 A | 100 mV/A        |
| ACS712-30A| ±30 A | 66 mV/A (default in this sketch) |

Check the tiny label on the chip if unsure.

## How to use

1. Wire everything up. **Leave the load disconnected** during the initial calibration.
2. Open `acs712.ino` in the Arduino IDE.
3. Select **Tools → Board → Arduino Uno** and the correct COM port.
4. Click **Upload**.
5. Open **Tools → Serial Monitor**, baud rate **9600**.
6. The sketch prints `Calibrating zero...` for ~500 ms. Don't touch the load during this — it needs a clean zero-current baseline.
7. After `Ready. Connect load.`, plug in the load. Current in amps prints every 200 ms.

## What the values mean

- **volts** — raw voltage at the OUT pin.
- **amps** — computed current. Positive means current flows one direction; negative means the other. Swap the two screw terminals if the sign is backwards for your setup.

The idle output is ~VCC/2 (~2.5 V) with no load. The sketch auto-measures the actual zero at startup and subtracts it.

## Notes

- **AC current** — the ACS712 sees instantaneous current. For AC, you'd sample at ~1 kHz+ and compute RMS in code, not just print average. This sketch is set up for **DC** loads.
- **Noise floor** — the ±30 A variant has the coarsest sensitivity (66 mV/A). Below ~500 mA of load, ADC noise (~5 mV) dominates and readings jump ±0.1 A. For low currents, use the ±5 A variant instead.
- **Bandwidth** — the ACS712 has a bandwidth of ~80 kHz. Fast transient currents (motor commutation spikes) show up clearly; slow enough to filter with the sketch's averaging.

## Datasheet

[ACS712 datasheet & pinout (circuit.rocks)](https://circuit.rocks/products/current-sensor-30a-acs712)

## Troubleshooting

- **Output is stuck at 2.5 V regardless of load** — module lost VCC or GND, or the load's not actually flowing current (broken wire, switch off).
- **Current reads the wrong sign** — swap the two screw terminals.
- **Reading is off by ~2x** — wrong `SENSITIVITY_V_PER_A` for your variant. Check the chip label.
- **Reading drifts over time** — normal thermal effects. Re-run the calibration by resetting the board (with load disconnected).

## License

MIT — see [LICENSE](LICENSE).

## Got stuck?

Drop by [circuit.rocks](https://circuit.rocks/) — happy to help our customers get their modules working.
