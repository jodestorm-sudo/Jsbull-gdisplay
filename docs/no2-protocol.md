# No.2 / China UART protocol research

## Status

A substantial public implementation exists in EBiCS_Firmware, file Src/display_No_2.c:
https://github.com/EBiCS/EBiCS_Firmware/blob/master/Src/display_No_2.c

It implements the No.2 display dialect on an STM32/Lishui controller firmware. This is a concrete protocol reference, not proof that the user's JSBull TD228-2 runs this dialect.

A separate ESP32 project, zombodotcom/espBike, independently labels the No.2 / China dialect as common among S866/SW900-family displays and APT/Lishui controllers:
https://github.com/zombodotcom/espBike

Its README explicitly warns that its own bike's protocol assignment and electrical interface still require hardware confirmation.

The SW900 speedometer reverse-engineering video by Miha Electron reports 9600 baud, 14-byte controller-to-display packets, XOR checksum, and analysis of the display TX direction:
https://www.youtube.com/watch?v=r6fnaGhW0Wc

The 14-byte packet described in the video is consistent with the EBiCS No.2 controller-to-display response length. The video description alone does not establish that every SW900 variant uses this dialect.

## Direction and frame lengths in EBiCS No.2 implementation

The EBiCS source shows a bidirectional UART exchange:

| Direction | Frame length | Evidence |
|---|---:|---|
| Display → controller | 20 bytes | EBiCS receives into DMA buffer and validates byte 19 against XOR of bytes 0–18 |
| Controller → display | 14 bytes | EBiCS builds a 14-byte response beginning 02 0E 01 ... and places XOR in byte 13 |

This distinction matters: the 14-byte response is not the whole protocol. The display also sends a 20-byte configuration/control frame.

## Display → controller: 20-byte frame

The EBiCS code reads these fields after validating the XOR checksum:

| Byte(s) | Meaning | Interpretation in source |
|---|---|---|
| 3 | Throttle mode | Raw value |
| 4 | Assist level | 0–15; source shifts left 4 when scaling to 0–255 |
| 5 bit 6 | Zero start | Boolean |
| 5 bit 5 | Headlight | Boolean |
| 5 bit 1 | Push assist | Boolean |
| 6 | Gear ratio | Raw value |
| 7–8 | Wheel size | Big-endian, inches ×10 |
| 9 | PAS start delay | Raw value |
| 10 | Boost power | Raw value |
| 12 | Maximum speed limit | Raw value |
| 13 | Current limit | Raw value |
| 14–15 | Minimum voltage | Big-endian, ×10 |
| 18 low nibble | PAS magnet count | 0–15 |
| 18 bit 6 | Cruise control | Boolean |
| 19 | XOR checksum | XOR of bytes 0–18 |

The source does not document every byte (including bytes 0–2, 11, 16–17) in this implementation. Do not assign meanings to those bytes without further evidence.

## Controller → display: 14-byte frame

The EBiCS source's initial response template is:

    02 0E 01 00 80 00 00 2C 00 F9 00 00 FF 0A

Fields written by the controller firmware:

| Byte(s) | Meaning | Encoding |
|---|---|---|
| 0–2 | Header / fixed fields | Template begins 02 0E 01 |
| 3 | Error code | Raw value |
| 4 bit 5 | Brake active | 1 = active |
| 6–7 | Current | Big-endian, units of 0.1 A |
| 8–9 | Wheel revolution period | Big-endian milliseconds |
| 13 | XOR checksum | XOR of bytes 0–12 |

Bytes 5, 10, 11 and 12 remain fixed in the shown implementation's template unless another part of the firmware changes them. Their semantic meaning is not established by this source.

## Checksum

The EBiCS helper computes XOR over all bytes except the final checksum byte.

- 20-byte display frame: byte 19 = XOR(bytes 0..18).
- 14-byte controller frame: byte 13 = XOR(bytes 0..12).

The checksum is an 8-bit XOR, not a CRC-16 or additive checksum.

## Serial settings

- Miha Electron's SW900 reverse-engineering video description states 9600 baud.
- The espBike implementation uses 9600 baud, 8 data bits, no parity, 1 stop bit (8N1), and suggests testing inverted RX if the capture is garbage.
- EBiCS source confirms UART/DMA use but the inspected file does not itself establish baud/framing.
- Treat 9600 8N1 as a candidate to test on the actual JSBull/display pair, not a confirmed JSBull specification.

## Important compatibility limitation

"SW900" is a product family, not a guarantee of one universal protocol. The Sciwil SW900 product page confirms UART communication but does not publish packet bytes. Other SW900 listings/manuals explicitly warn about protocol variants, including Lithium No.2. The actual display's protocol code/revision and a raw capture remain necessary.

More importantly, the JSBull TD228-2 controller's reported physical meter connection differs from the five-wire meter harness in the related published JSBull-labelled manual. The actual JSBull meter line may not expose the same two separate UART conductors. Do not assume that a two-wire full-duplex SW900 connection can be attached to a single yellow/green-striped controller lead.

## Practical next reverse-engineering sequence

1. Identify the display's exact rear label and protocol code.
2. Confirm display connector pinout and signal voltage with a high-impedance meter and suitable oscilloscope/logic-analyser front end.
3. Capture display TX and controller TX independently if the harness exposes both.
4. At candidate 9600 8N1, check for a repeating 20-byte frame from display and a 14-byte response from controller.
5. Validate checksum on multiple consecutive frames before decoding fields.
6. Correlate display button/PAS changes with byte 4 and flag changes in byte 5; correlate speed, brake and wheel rotation with controller response fields.
7. Compare JSBull captures against the No.2 reference before implementing any translation or transmission.

Never connect an unknown controller signal directly to an Arduino R3 or ESP32. Establish maximum voltage, ground reference, and driver topology first. Do not inject test bytes into a live motor controller until the protocol and electrical layer are established.

## References

- EBiCS source: https://github.com/EBiCS/EBiCS_Firmware/blob/master/Src/display_No_2.c
- ESP32 passive-sniffer project and protocol notes: https://github.com/zombodotcom/espBike
- SW900 packet reverse-engineering video: https://www.youtube.com/watch?v=r6fnaGhW0Wc
- Sciwil SW900 product page (UART capability, no packet specification): https://www.sciwil.com/product/lcd-display-sw900/
- Generic SW900 wiring manual (wire assignments vary by version): https://manuals.plus/m/541aa1af22dc46f46847ee55041443deb767b998b37512a20395eb9862f39fe2


## Source cross-check: header comments disagree with implementation

The companion EBiCS header, Inc/display_No_2.h, contains comments that do not consistently match the assignments in Src/display_No_2.c. For reverse engineering, prefer the executable assignments in the .c file and mark disputed fields as unresolved:

- Header says wheel size is bytes 14–15; implementation reads bytes 7–8.
- Header says speed maximum is byte 15; implementation reads byte 12.
- Header comments PushAssist as byte 5 bit 2; implementation extracts bit 1.
- Header labels Voltage_min_x10 as bytes 14–15, which agrees with the implementation.
- Header labels the PAS magnet count as byte 18 bits 0–3, matching the implementation.
- Header's comments and struct are not a complete formal wire specification.

These discrepancies are a warning against blindly copying field offsets from comments or third-party summaries. Confirm each field by changing one display setting at a time and observing the corresponding byte in real captures.
