# Architecture and development stages

## Layer separation

The bridge will be divided into four independent layers:

1. **Board support** — GPIO, UART peripherals, timers, watchdog. Keep board-specific pin choices in configuration.
2. **Electrical transport** — ordinary UART RX/TX, single-wire open-drain/half-duplex, or a transceiver-backed bus. This layer owns safe pin direction and bus turnaround.
3. **Protocol codecs** — parse and generate device-specific frames. No assumptions about baud rate, packet layout, or checksum are allowed until captured.
4. **Semantic bridge** — map display actions and controller telemetry into common typed values (power, speed, battery, brake, assist level, faults).

## Common message model (planned)

The bridge will use typed internal events rather than forwarding raw bytes blindly:

- `DisplayPowerRequest`
- `AssistLevelRequest`
- `SpeedLimitRequest`
- `DirectionRequest`
- `CruiseRequest`
- `BrakeState`
- `VehicleSpeed`
- `BatteryState`
- `ControllerFault`

Each protocol adapter will explicitly declare which messages it supports. Unsupported commands must be rejected, not silently approximated.

## Stage plan

### Stage 0 — passive capture (committed)

Two RX-only UART capture channels. No output drivers or controller commands.

### Stage 1 — electrical identification

Add an interface only after the signal is measured. Candidate options:
- protected logic-level UART input/output,
- open-drain single-wire transceiver,
- half-duplex single-wire driver with explicit turnaround,
- isolated interface if grounding or common-mode conditions require it.

### Stage 2 — protocol decoder

Implement framing, packet validation, checksums, sequence handling, and telemetry extraction. Include captured test vectors.

### Stage 3 — translation

Translate only verified semantics between the two protocols. Preserve safe defaults and reject unknown commands.

### Stage 4 — controlled output

Add TX only after protocol validation on a bench setup with the motor mechanically disabled or safely unloaded. Keep throttle inhibited by hardware and firmware during initial tests.

## Portability

The code uses Arduino-ESP32 HardwareSerial and PlatformIO board environments for:
- generic ESP32 DevKit (ESP32-WROOM-32 class)
- ESP32-S3 DevKitC-1

Additional ESP32 boards can be added by changing the PlatformIO board ID and GPIO configuration. A non-ESP32 board such as the user's mentioned "U3R" needs its exact manufacturer/model before a valid PlatformIO target and UART pin mapping can be selected.
