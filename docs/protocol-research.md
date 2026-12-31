# JSBull TD228-2 protocol research

## Controller identification

The user's controller label identifies a JSBull two-mode brushless controller with:
- 36/42/48/52/58/60/64/72/84 V nominal options
- 45–60 A maximum current
- automatic 60°/120° phase-angle identification
- 18 MOSFETs

A published YC Yier TD228+TD050 manual contains a photograph whose yellow controller label visibly says JsBull and repeats those specifications. This is the closest publicly available manual located for the photographed unit.

## What the published manual says

Section 5.1 of the manual lists:
- Multiple Date Meter (LCD Display): red, black, blue, green, yellow
- Key On/Off: red/blue
- Throttle: red/black/green
- Hall wire plug: red/black/yellow/green/blue
- Low-level brake: black/yellow
- High-level brake: purple
- Cruise: black/white
- 3-speed: blue/black/red
- Forward/reverse: blue/brown
- Intelligent Recognition: white/blue
- Anti-Alarm: red/green
- Anti-theft Alarm Signal: orange
- Phase Meter: orange

Source: https://manuals.plus/asin/B0D9N94QXK.pdf (Section 5.1; Figure 5.1 shows the JsBull label).

**Caution:** The manual's product title is YC Yier TD228+TD050, although its Figure 5.1 controller label visibly says JsBull. The user's physical harness differs from the manual's listed Multiple Data Meter colours: the user reports one yellow wire with a green stripe labelled Multiple Data Meter. The harness/manual discrepancy is unresolved. Do not assume the manual's five-wire list describes the exact harness revision.

## Protocol status — not yet established

No reliable public source located so far provides the JSBull TD228-2 application-layer protocol, baud rate, UART framing, packet format, checksum, or proof that the user's yellow/green-striped lead is:
- one-way telemetry,
- single-wire half-duplex,
- open-drain multidrop,
- or another signalling method.

A single physical signal conductor does not by itself prove bidirectional communication. It could be receive-only, transmit-only, or bidirectional with a suitable shared-bus electrical design.

Do not label this as UART, K-line, LIN, or any other protocol until measurements support that identification.

## Required reverse-engineering measurements

1. Confirm exact PCB revision and connector pinout from the actual controller.
2. With the controller operating normally and no ESP32 attached, measure the meter signal's DC idle voltage using a high-impedance meter.
3. Use a suitably rated oscilloscope or logic analyser input stage to capture the line. Confirm the analyser's voltage limits and use a divider/buffer or isolated probe as required.
4. Capture at power-on, idle, throttle changes, brake changes, 3-speed changes, and wheel rotation. Do not command motor motion while probing exposed wiring.
5. Determine whether the line is actively driven high/low, open-drain/open-collector, or analog.
6. Decode bit timing and test candidate baud rates and framing only after a clean waveform is available.
7. To test for half-duplex, determine whether the controller ever releases the line and whether it responds to a documented/observed display request. Do not inject arbitrary bytes into an operating motor controller.
8. Separately capture the display's output using a protected interface. Establish its electrical levels and protocol independently.
9. Only then implement a protocol adapter and enable controlled transmission.

## Firmware design decision

Stage 0 firmware is receive-only and deliberately has no TX pin configured. It provides two configurable UART RX capture inputs so later hardware revisions can observe two independently buffered signals.

If the JSBull interface proves to be a single-wire bus, Stage 1 will add a hardware-appropriate half-duplex/open-drain interface. The ESP32 GPIO must never be connected directly until the signal voltage and driver topology are known.

## Safety and functional requirements for the eventual bridge

- No throttle command unless an explicit, deliberate enable condition is active.
- Throttle output defaults to zero on boot, reset, watchdog event, or loss of either link.
- Brake input must force throttle to zero.
- Link-loss timeout and watchdog.
- Validate frame length, checksum/CRC, counters, and legal ranges.
- No replay of stale throttle or direction commands.
- Direction changes only while stopped.
- Separate electrical interface drivers from protocol decoders and message translation.


## New public protocol findings — No.2 / China UART

See [No.2 protocol research](no2-protocol.md) for the packet-level findings. In brief, EBiCS_Firmware contains a concrete No.2 implementation:
- Display → controller: 20-byte frame, XOR checksum in byte 19.
- Controller → display: 14-byte frame, XOR checksum in byte 13.
- Display frame carries assist level, throttle mode, light/push-assist/zero-start flags, wheel size, PAS settings, speed limit, current limit, minimum voltage, PAS magnet count and cruise flag.
- Controller frame carries error, brake state, current in 0.1 A units and wheel revolution period in milliseconds.

Miha Electron's SW900 reverse-engineering video independently reports 9600 baud, 14-byte controller-to-display packets and XOR checksum. An ESP32 sniffer project also maps No.2 as a common S866/SW900-family dialect and cites the EBiCS implementation.

**Compatibility is not confirmed for this JSBull TD228-2 or the user's exact display.** The No.2 protocol is now a strong candidate to test, not a proven match. The actual controller meter harness has a reported single yellow/green-striped conductor, unlike the usual separate display RX/TX pair. This electrical discrepancy must be resolved before any active bridge is built.


## Display research correction — SMP900-VA03 / SW-900VA Lithium II

The target display is now identified from prior user-provided model information as SMP900-VA03, an SW900-VA-family display. The closest matching manufacturer manual is SCWIL SW-900VA, Protocol: Lithium II, V6.03. It documents a five-wire UART connector:
- Red VCC
- Blue K/electric lock
- Black GND
- Green display RX (controller to display)
- Yellow display TX (display to controller)

This is a stronger match than the generic No.2 / China candidate discussed above. Do not treat Lithium II as No.2 / China; byte compatibility has not been established. See docs/sw900-lithium-ii.md.

The manual confirms UART by default but does not specify baud or packet structure. The 9600 baud / 14-byte XOR recognizer now in firmware is based on Miha Electron's separate SW900 reverse-engineering video and is explicitly experimental until captures from the user's actual display confirm it. The display's rear serial label includes a two-digit protocol code in the field shown as "111 22 333333 555 6666 36V"; obtain that code to narrow the exact variant.

The JSBull controller-side meter connection remains a separate unresolved electrical/protocol problem. Do not infer that the controller uses the display's same 5-wire UART just because the display connector has five wires.
