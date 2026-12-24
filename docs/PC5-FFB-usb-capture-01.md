# PC5-FFB v0.1 — USB capture 01 (Windows)

## Verified transport

- Target VID:PID 2341:8037; device revision 0100; USB 2.0.
- Configuration descriptor: 107 bytes, 3 interfaces.
- HID interface 02, class 03/subclass 00/protocol 00, HID 1.01.
- HID report descriptor advertised length: 1249 bytes (0x04e1); descriptor body absent from this capture.
- Interrupt IN endpoint 0x84 and interrupt OUT endpoint 0x05, both max packet 64 bytes, bInterval 1.
- 17,396 received input reports over 34.81 s; mean period 2.001 ms (~500 Hz). Each has 13 bytes including report ID 0x04.
- No output report or feature report was captured. The endpoint's existence is not proof of PS5 FFB compatibility.

## Observed input report 0x04

Offsets are zero-based, including the report ID. Multi-byte values below are candidate little-endian fields; the report descriptor is needed to verify bit-level boundaries and usages.

| Offset(s) | Observed values | Interpretation |
|---|---|---|
| 0 | 04 | Report ID |
| 1–2 | 32768 throughout | Candidate X steering; no motion captured |
| 3–4 | 0–65535 | Candidate Y brake (GUI mapping) |
| 5–6 | 0–4095 | Candidate Z throttle (GUI mapping) |
| 7 | 0 | Constant; usage not verified |
| 8–9 | 0 or 511 | Variable; usage/packing unverified |
| 10–12 | 08 00 00 | Constant; usage not verified |

Representative neutral report: 04 00 80 00 00 00 00 00 00 00 08 00 00. Candidate axes are not yet authoritative. Do not build an FFB output writer or a fixed joystick decoder from this table alone.

## Next validation

Capture with USBPcap configured for newly connected devices, start while the wheel is disconnected, reconnect to the same root hub, then test steering with the encoder powered and motor drive safely disabled. Obtain the actual HID report descriptor (GET_DESCRIPTOR type 0x22, index 0, interface 2). Confirm all axis and button usages and report lengths, then separately verify USB enumeration on target PS5 firmware 13.60 from the PC5 title. No Arduino firmware or EEPROM modifications.

Only anonymous protocol measurements are recorded here; no raw capture, device instance IDs or unrelated USB traffic is published.
