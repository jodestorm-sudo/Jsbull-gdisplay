# JSBull GDisplay Bridge

Reverse-engineering and ESP32 bridge firmware for the JSBull TD228-2 controller interface.

## Current status

**New research lead:** a public No.2 / China UART implementation has been found in EBiCS_Firmware. It documents a 20-byte display-to-controller frame and a 14-byte controller-to-display response, both XOR-checksummed. See [No.2 protocol research](docs/no2-protocol.md). This is a candidate protocol only; it is not yet verified against this exact JSBull controller/display pair.

**Stage 0 — safe passive capture scaffold.** The exact application protocol, electrical levels, baud rate, and whether the controller meter signal is one-wire half-duplex or one-way have not yet been verified. This firmware therefore does not transmit to either device and does not drive the controller signal.

The published TD228+TD050 manual shows a five-conductor "Multiple Date Meter (LCD Display)" harness (red, black, blue, green, yellow), while the physical JSBull harness reported for this project has one yellow/green-striped lead labelled "Multiple Data Meter". Treat that discrepancy as unresolved until the actual unit is measured. See [protocol research](docs/protocol-research.md).

## Hardware safety

- Do **not** connect controller battery voltage to an ESP32.
- Do **not** connect an unknown signal directly to an ESP32 GPIO.
- Measure signal voltage and determine whether it is push-pull, open-collector/open-drain, or another electrical layer before attaching the interface.
- Use a suitably rated divider/buffer/transceiver; a divider alone is not a substitute for an appropriate bus driver.
- Share signal ground only after checking the system grounding and isolation requirements.
- Initial capture is receive-only. TX is intentionally not implemented.

## Build

Install PlatformIO, then:

```sh
pio run -e esp32dev
pio run -e esp32-s3-devkitc-1
```

Flash:

```sh
pio run -e esp32dev -t upload
pio device monitor
```

Set the actual GPIO pins and baud rates in `include/bridge_config.h` after the electrical interface is measured. Defaults are placeholders and must not be connected to live hardware as-is.

## Capture output

The USB serial console emits records such as:

```
[123456 ms] CTRL_RX baud=9600 data= A5 01 02 ...
[123789 ms] DISPLAY_RX baud=9600 data= 55 10 ...
```

The baud rate is a configurable starting point, not a claim about either device. Capture at several candidate rates and compare results.

## Roadmap

1. Identify the exact controller PCB/harness revision and signal electrical characteristics.
2. Capture controller-side traffic passively and determine baud/framing/idle polarity.
3. Capture display-side traffic independently.
4. Decode packet framing, command IDs, checksums, counters, and timing.
5. Implement protocol adapters and a translation layer.
6. Enable transmission only after a verified protocol and safe output stage exist.
7. Add failsafe behaviour: throttle command defaults to zero, watchdog, link-loss timeout, and explicit enable interlock.

## Repository structure

- `src/main.cpp` — passive serial capture firmware.
- `include/bridge_config.h` — board pins and capture settings.
- `docs/protocol-research.md` — sourced facts and unresolved questions.
