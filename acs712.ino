/*
 * ACS712 Hall-Effect Current Sensor Demo
 * ---------------------------------------
 * Reads the analog output of an ACS712 current sensor and prints the
 * current in amperes. Works for both AC (RMS estimate) and DC (average).
 *
 * No external library required.
 *
 * Target board: Arduino Uno (or any 5V Arduino)
 * Wiring (ACS712 module):
 *   ACS712 VCC -> Arduino 5V
 *   ACS712 GND -> Arduino GND
 *   ACS712 OUT -> Arduino A0
 *
 *   The two screw terminals go IN LINE with the load (in series). If you
 *   want to measure the current a motor draws, wire the motor's power
 *   through the ACS712's terminals.
 *
 * !! WARNING — the ACS712 measures the current flowing THROUGH the module.
 *    If you're measuring mains AC, this puts mains voltage on the module.
 *    Do not attempt mains measurement unless you know what you're doing:
 *    proper enclosure, isolation, correct wire gauge. Low-voltage DC
 *    (motors, LEDs, hobby loads) is the safe use case.
 *
 * Variants:
 *   ACS712-05B  ->  ±5A  (185 mV/A sensitivity)
 *   ACS712-20A  -> ±20A  (100 mV/A)
 *   ACS712-30A  -> ±30A  (66  mV/A)   <-- default assumed here
 *
 * (c) 2026 Circuitrocks. Released under the MIT License.
 * https://github.com/circuitrocks
 */

const uint8_t OUT_PIN = A0;
const float   VREF    = 5.0f;
const int     ADC_RES = 1023;

// Change to match your variant. See header comment.
const float SENSITIVITY_V_PER_A = 0.066f;   // 30A version = 66 mV/A

// Idle output should be VCC/2 = 2.5 V. Actual varies ~2.4-2.6 V.
// The sketch auto-calibrates this on startup — leave load disconnected.
float zeroOffsetV = 2.5f;

float readVoltage() {
  return analogRead(OUT_PIN) * VREF / ADC_RES;
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("ACS712 current sensor"));
  Serial.println(F("Calibrating zero... leave load disconnected."));

  // Average 200 readings for a stable zero.
  float sum = 0.0f;
  for (int i = 0; i < 200; i++) {
    sum += readVoltage();
    delay(2);
  }
  zeroOffsetV = sum / 200.0f;

  Serial.print(F("Zero offset: "));
  Serial.print(zeroOffsetV, 3);
  Serial.println(F(" V"));
  Serial.println(F("Ready. Connect load."));
  Serial.println(F("volts\tamps"));
}

void loop() {
  // Average several samples to reduce ADC noise.
  const int N = 20;
  float sum = 0.0f;
  for (int i = 0; i < N; i++) {
    sum += readVoltage();
    delayMicroseconds(200);
  }
  float volts = sum / N;

  float amps = (volts - zeroOffsetV) / SENSITIVITY_V_PER_A;

  Serial.print(volts, 3);
  Serial.print('\t');
  Serial.println(amps, 3);

  delay(200);
}
