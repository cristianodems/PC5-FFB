# Arduino wheel — experimental PC5-FFB v0.1 input codec

This standalone C11 module is not yet connected to the PC5 title or Wine. It neither opens a USB device nor sends a report, changes firmware, EEPROM or torque. No PS5 compatibility assertion is made. The existing PC5 2.7.2 baseline build #2 passed; the codec is a subsequent change.

## Capture 02 verified profile (supersedes provisional byte offsets in capture 01)

VID:PID 2341:8037, interface 2, IN 0x84, OUT 0x05. Full 1249-byte HID report descriptor acquired by GET_DESCRIPTOR 0x22 on Windows. SHA-256 cf9885105484eae5afa70c6058b36b1d0254f52feb25ae275775a0ec4fd2b1a3. FNV-1a 64-bit 34f0b47a5fee25e5 is used only to discriminate this profile. Do not match other firmware based on VID/PID alone.

Report ID 4, 13 bytes total. Bit offsets below exclude the ID byte. Physical labels are based on user GUI configuration.

| Usage | Bit offset | Width | Declared logical range | Observed min/max |
|---|---:|---:|---|---|
| X (steering) |0|16|0–65535|28886–45839|
| Y (brake) |16|16|0–65535|0–65535|
| Z (throttle) |32|12|0–4095|0–4095|
| Rx (clutch) |44|12|0–4095|0–4095|
| Ry (handbrake) |56|12|0–4095|0–1|
| Hat |68|4|1–8|0 only|
| Buttons 1–24 |72|24|0/1 each|mask 0x000008 only|

53,213 reports at mean interval 2.0013 ms. The C module was compiled on the host with cc -std=c11 -Wall -Wextra -Werror -pedantic -shared -fPIC arduino_ffb_input.c -o arduino_ffb_input.so and every report compared against independent little-endian bit extraction, with no mismatches. Wrong report IDs, truncated reports, changed descriptor byte, wrong interface and truncated descriptor were rejected. This is an offline decoder test, not hardware or console validation.

## FFB reports declared by descriptor

The HID Physical Interface Device usage page (0x0f) is present, including effect type selectors, effect parameters, operation, device control, block allocation and pool features. Report sizes below include the report ID.

| Direction/type | Report ID : bytes (hex ID, decimal length) |
|---|---|
| PID state IN | 02:3 |
| PID OUT | 01:15, 02:8, 03:10, 04:9, 05:4, 06:4, 0A:4, 0B:2, 0C:2, 0D:2 |
| PID Feature | 05:4, 06:5, 07:5 |
| Other non-PID reports | F1 OUT:64, F2 IN:64 |

Report IDs are scoped by report type; input ID 04 and output ID 04 do not share a layout. No actual PID effect commands were captured. Do not send speculative output, including F1 configuration traffic. Future PC5 transport must first demonstrate USB enumeration, descriptor retrieval, read-only input, disconnect safety and unchanged controller operation on PS5 13.60. The next stage is a USB enumeration/input probe in the actual PC5 runtime, not an Arduino firmware update. Raw captures are private and not included.
