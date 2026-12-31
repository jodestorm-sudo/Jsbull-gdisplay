# JSBull GDisplay Bridge

ESP32 firmware development project for the JSBull TD228-2 controller and the user's SMP900-VA03 / SW900-VA-family display.

## Target display
The display is identified as SMP900-VA03. The closest matching manufacturer manual is SCWIL SW-900VA, Protocol: Lithium II, V6.03. See docs/sw900-lithium-ii.md.

Lithium II is not assumed to be generic No.2 / China. The manual confirms UART by default but does not publish packet framing or baud. The 9600 baud / 14-byte XOR evidence comes from a separate SW900 reverse-engineering project and remains a candidate pending capture from this exact display.

## Firmware status
- Captures controller-to-display traffic on green/display RX.
- Captures display-to-controller traffic on yellow/display TX.
- Uses 9600 8N1 as a configurable candidate.
- Recognises candidate 14-byte XOR-valid packets on controller-to-display traffic.
- Logs raw bytes and candidate frames.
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
- docs/sw900-lithium-ii.md — exact display family and Lithium II research.
- docs/no2-protocol.md — separate No.2 / China comparison only.
- docs/protocol-research.md — JSBull TD228-2 controller research.
- docs/architecture.md — bridge architecture and stages.
