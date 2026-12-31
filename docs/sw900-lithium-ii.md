# Exact display research: SMP900-VA03 / SW-900VA family

The physical rear label supplied by the user reads **Model: SW900-VA03** and **Serial: 250707ESK002D**. The display has a five-wire connector: red, black, blue, green and yellow.

The closest matching manufacturer documentation located is the SCWIL SW-900VA manual, Protocol: Lithium II, Version V6.03. The SW900-VA family match is useful, but the rear label does not expose the manual's two-digit protocol-code field. This is not proof of identical packet firmware.

Official manual:
https://www.sciwil.com/wp-content/uploads/User%20Manual%20SW-900VA_Protocol%202_%20V6.03.pdf

## Hardware
- Model: SW-900VA; protocol label: Lithium II; manual version: V6.03.
- Working voltage: DC 24/36/48/60/72 V; rated current: 12 mA.
- 3.5-inch LCD; UART by default, CAN optional; IP66.
- Five-pin connector.

## Connector pin definitions

| Pin | Wire | Function | Direction from display perspective |
|---:|---|---|---|
| 1 | Red | VCC / display power | Supply into display |
| 2 | Blue | K / electric lock | Switched key/enable line |
| 3 | Black | GND | Common |
| 4 | Green | RX | Controller to display |
| 5 | Yellow | TX | Display to controller |

The manual warns that waterproof connector wire sequences may be concealed. Verify orientation and continuity on the actual loom.

## Lithium II is not No.2 / China
Lithium II is the protocol name printed in the SCWIL manual. It must not be silently equated with generic No.2 / China protocol in EBiCS_Firmware. No source found establishes byte-level compatibility. The earlier No.2 research remains comparison material only.

## Documented display functions
PAS levels (3/5/9 modes), battery percentage, speed/max/average speed, trip/odometer, riding time, battery voltage, motor power and current. Status indicators include brake, headlight, low voltage, cruise and walk mode. Bluetooth, NFC and CAN are optional variants.

## Settings documented by the manual

| Setting | Meaning | Values |
|---|---|---|
| P00 | Factory reset | Optional |
| P01 | Backlight brightness | 1–3 |
| P02 | Units | 0 km, 1 mile |
| P03 | System voltage | 24/36/48/60/72 V |
| P04 | Auto-off | 0 never; otherwise minutes |
| P05 | PAS level mode | 3/5/9 levels |
| P06 | Wheel size | Inches, 0.1 increments |
| P07 | Motor magnets for speed gauge | 1–100 |
| P08 | Speed limit | 0–100 km/h |
| P09 | Start mode | 0 direct start, 1 kick-to-start |
| P10 | Drive mode | 0 PAS, 1 throttle, 2 PAS + throttle |
| P11 | PAS sensitivity | 1–24 |
| P12 | PAS starting intensity | 0–5 |
| P13 | PAS sensor magnets | 5/8/12 |
| P14 | Current limit | Default 12 A; range 1–20 A |
| P15 | Display low-voltage value | Range not specified in extracted manual |
| P16 | Clear ODO | Hold Plus for 5 seconds |
| P17 | Cruise | 0 off, 1 on |
| P18 | Throttle level control | 0 unlevelled, 1 follows PAS levels |
| P19 | Auto-light | 0 off, 1 on |
| P20 | Light sensor sensitivity | 20–100 |
| P21 | Boot password | 4 digits |
| P22 | Advanced settings password | 4 digits |

Manual operation: hold Plus and Minus to enter/exit settings; Plus/Minus changes values; M saves and advances. Keypad variants may differ.

## Error codes

| Code | Meaning |
|---:|---|
| E00 | Normal |
| E01 | Reserved |
| E02 | Brake error |
| E03 | PAS sensor error |
| E04 | Walk assist mode |
| E05 | Real-time cruise |
| E06 | Low-voltage protection |
| E07 | Motor error |
| E08 | Throttle error |
| E09 | Controller error |
| E10 | Communications error |
| E12 | BMS communications error |
| E13 | Front-light error |

These display codes are not yet mapped to wire-protocol bytes.

## Serial-code clue
The manual describes a serial-code layout with a two-digit protocol-code field. The user's actual rear label contains only Model SW900-VA03 and Serial 250707ESK002D; no separate protocol-code field is printed. Do not keep asking for a code that is not present.

## UART packet evidence and limits
The SCWIL manual confirms UART by default but publishes no baud, bit framing, packet lengths, command IDs, byte meanings, checksum, polling interval or electrical output topology.

Miha Electron's SW900 reverse-engineering video reports 9600 baud, 14-byte controller-to-display packets, XOR checksum, analysis of display-TX traffic, and an inline interceptor using an LGT8F328P:
https://www.youtube.com/watch?v=r6fnaGhW0Wc

This is useful SW900-family evidence but is not proven to be the exact Lithium II V6.03 firmware variant. The video description mentions a downloadable schematic/firmware archive, but the archive URL was not exposed in the accessible description. No byte offsets are inferred from the video summary.

## Firmware implementation
- Explicit SMP900-VA03 / SW900-VA family profile.
- Five-wire roles recorded.
- Separate RX capture directions: controller-to-display on green; display-to-controller on yellow.
- Candidate 9600 8N1.
- Experimental 14-byte sliding-window XOR recognizer on controller-to-display traffic.
- Raw capture from both directions.
- TX remains disabled. The recognizer validates checksum only and does not decode fields.

## Validation plan
1. Read the two-digit protocol code from the rear serial label.
2. Verify connector pinout with continuity testing while powered off.
3. Establish VCC, K, ground and signal voltage before attaching an MCU.
4. Capture both UART directions independently with a protected logic analyser.
5. Try 9600 8N1 as a candidate; verify actual bit timing and polarity.
6. Confirm repeated 14-byte XOR-valid frames and timing.
7. Change one setting at a time and correlate packet bytes.
8. Derive display-to-controller controls and checksum independently.
9. Implement a Lithium II codec only after captures verify it.

Never connect red VCC or blue K to an ESP32 GPIO. Red may carry 24–72 V. Measure green/yellow signal levels and use suitable protection/buffering or isolation.

## Sources
- SCWIL SW-900VA Protocol 2 V6.03 manual:
  https://www.sciwil.com/wp-content/uploads/User%20Manual%20SW-900VA_Protocol%202_%20V6.03.pdf
- Miha Electron SW900 UART reverse-engineering video:
  https://www.youtube.com/watch?v=r6fnaGhW0Wc
