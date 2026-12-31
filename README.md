# JSBull GDisplay Bridge

ESP32 firmware development project for the JSBull TD228-2 controller and the user's **SW900-VA03** display.

## Target display
The physical rear label reads:
- Model: SW900-VA03
- Serial: 250707ESK002D

The closest matching manufacturer manual located is SCWIL SW-900VA, Protocol: Lithium II, V6.03. This is a family/manual match, not proof that every packet detail is identical. See docs/sw900-lithium-ii.md.

Lithium II is not assumed to be generic No.2 / China. The manual confirms UART by default but does not publish packet framing or baud. The 9600 baud / 14-byte XOR evidence comes from a separate SW900 reverse-engineering project and remains a candidate pending capture from this exact display.

## Firmware status
- Captures controller-to-display traffic on green/display RX.
- Captures display-to-controller traffic on yellow/display TX.
- Uses 9600 8N1 as a configurable candidate.
- Probes for candidate 14-byte XOR-valid packets on controller-to-display traffic.
- Probes for candidate 20-byte XOR-valid packets on display-to-controller traffic (the EBiCS No.2 comparison frame length).
- Logs raw bytes from both UART directions and candidate frames.
- Candidate XOR matches are diagnostic clues only; they do not prove the display uses No.2 or decode Lithium II.
- Keeps all transmission disabled.

It does not yet decode verified Lithium II telemetry or translate messages to the JSBull controller. No exact packet-field map has been verified for this display revision.

## Hardware safety
- Red is display VCC and may be 24–72 V; never connect it to an ESP32.
- Blue is K/electric-lock; do not connect it to a GPIO.
- Black is ground.
- Green is display RX (controller to display).
- Yellow is display TX (display to controller).
- Measure green/yellow signal levels and determine output topology before attaching an MCU. Use suitable protection/buffering or isolation.
- RX-only capture; no TX is enabled.

## Build
    pio run -e esp32dev
    pio run -e esp32-s3-devkitc-1

GPIO defaults are placeholders. Firmware has not yet been compiled against the user's exact board.

## Research
- docs/sw900-lithium-ii.md — SW900-VA03 identity and Lithium II family research.
- docs/no2-protocol.md — separate No.2 / China comparison only.
- docs/protocol-research.md — JSBull TD228-2 controller research.
- docs/architecture.md — bridge architecture and stages.
