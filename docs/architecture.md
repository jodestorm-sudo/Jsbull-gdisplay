# Architecture and development stages

## Layer separation
1. Board support — GPIO, UART peripherals, timers, watchdog.
2. Electrical transport — protected UART RX/TX or bus-specific transceiver.
3. Protocol codecs — device-specific framing, commands, checksums and field decoding.
4. Semantic bridge — map verified display actions and controller telemetry into typed values.

## Current display identity
The user's physical rear label reads:
- Model: SW900-VA03
- Serial: 250707ESK002D

The closest manufacturer manual located is SCWIL SW-900VA, Protocol: Lithium II, V6.03, with a five-wire UART connector. This supports an SW900-VA family target, but does not prove the exact packet-level firmware variant. The manual does not publish the byte protocol.

## Current implementation
Stage 0 passive capture:
- Independent RX capture for controller-to-display (green/display RX) and display-to-controller (yellow/display TX).
- Candidate 9600 8N1.
- Experimental 14-byte XOR candidate probe on controller-to-display traffic.
- Experimental 20-byte XOR candidate probe on display-to-controller traffic, added to test the EBiCS No.2 comparison hypothesis.
- Raw capture remains visible on both directions.
- Candidate matches are diagnostics only; they do not identify Lithium II or establish byte meanings.
- No TX pins configured; no active bridge behaviour.

## Protocol separation
SW900-VA / Lithium II is the target display family/manual label.
No.2 / China is a different protocol family described in EBiCS_Firmware. It remains a comparison reference only; do not assume compatibility.

## Next stages
Stage 1 — measure signal voltage, idle level, polarity and driver topology; add protected interfaces only after measurement.
Stage 2 — capture real packets in both directions. Confirm packet boundaries, baud/framing, checksum and byte meanings. Add captured test vectors and unit tests.
Stage 3 — determine the JSBull controller-side protocol independently. Reconcile the reported single yellow/green-striped meter lead with the related manual's five-wire meter connection.
Stage 4 — translate only verified semantics. Reject unsupported commands.
Stage 5 — enable TX only after protocol validation on a bench with the motor disabled or safely unloaded. Throttle defaults to zero on boot, reset, watchdog event or link loss. Brake inhibits throttle. Use link-loss timeout, watchdog and explicit enable interlock.
