# PC5-FFB v0.1 — diagnóstico e integração experimental

Target: PC5 2.7.2, PS5 system software 13.60 (not yet validated), Arduino Pro Micro / ATmega32U4 with an existing Windows-compatible force-feedback wheel firmware. No Arduino flashing, serial commands, EEPROM writes or changes to the wheel are required or permitted by this project.

## Observed Windows USB profile

| Item | Value |
|---|---|
| USB vendor/product | 2341:8037 |
| Device revision | 0100 |
| CDC control interface | 00 (class 02, subclass 02, protocol 01) |
| Joystick interface | 02 (class 03, subclass 00, protocol 00) |
| HID top-level usage | Generic Desktop (0001), Joystick (0004) |
| Firmware version (reported by configuration GUI) | fw-v250acxm |

The VID/PID is not a unique wheel identifier: other Arduino Micro firmware can use it. Check the interface and HID report descriptor before selecting a device. The serial port is for configuration, not game input. Windows FFB is user-confirmed, not a PS5 test result.

Reported GUI mapping: steering X, brake Y, throttle Z, clutch Rx, handbrake Ry; 1080 degrees, 4096 CPR. These are configuration hints, not verified descriptor offsets. Report IDs, lengths, ranges, endpoints, PID output/feature reports and the actual number of buttons remain unknown.

## Integration milestones

1. Build the unmodified PC5 runtime as baseline. The fork's CI adds retries for transient container registry failures only; it does not enable FFB.
2. Determine if the PC5 title can enumerate the USB joystick on system software 13.60 without opening or claiming interfaces. A libSceUsbd/libusb-style backend is a research candidate, not a verified PC5 API. If unavailable, stop and document the error; do not alter console protection or Arduino firmware.
3. Acquire the wheel's actual USB HID report descriptor and endpoint metadata (Windows passive USB capture during replug is suitable). Use the existing firmware's descriptor, not guessed offsets or generic G29 report layouts.
4. Read joystick inputs only, with motor power off. Verify all axes, button changes, disconnect/reconnect, neutral state and unchanged DualSense operation. PC5's Wine DirectInput bridge (patch 0034) is a candidate for delivering input to a game; generic USB transport must be proven separately.
5. Only after input tests pass, implement the exact supported force-feedback report protocol, effect lifecycle, bounded torque, explicit opt-in, immediate stop and disconnect handling. Never send speculative output or feature reports. Validate with a low-force test and a safe mechanical setup before game testing.

## Test record

- [x] Windows composite USB device and joystick interface identified.
- [x] Existing Windows FFB operation reported working.
- [ ] Baseline PC5 artifact completed and tested on the target PS5.
- [ ] USB report descriptor obtained.
- [ ] Console enumeration confirmed from the PC5 runtime.
- [ ] Read-only axes/buttons verified in DirectInput.
- [ ] Force feedback verified on PS5.

No compatibility claim is made before actual console testing. Keep the working upstream PC5 installation available, do not overwrite it with an untested artifact, and never upload device instance paths or serial identifiers to this public repository.
