// SPDX-License-Identifier: GPL-3.0-or-later
// Experimental read-only USB HID input codec. No hardware access or FFB output.
#include <stddef.h>
#include <stdint.h>

enum {
    PC5_FFB_VID = 0x2341, PC5_FFB_PID = 0x8037,
    PC5_FFB_INTERFACE = 2, PC5_FFB_EP_IN = 0x84, PC5_FFB_EP_OUT = 0x05,
    PC5_FFB_INPUT_ID = 4, PC5_FFB_INPUT_SIZE = 13,
    PC5_FFB_DESCRIPTOR_SIZE = 1249
};

typedef struct {
    uint16_t x, y, z, rx, ry;
    uint8_t hat;       // Raw HID hat: 1..8 declared; 0 observed, not a directional value.
    uint32_t buttons;  // Bits 0..23 correspond to buttons 1..24.
} pc5_ffb_input;

// FNV-1a is a profile discriminator, not an authentication mechanism.
// Never select the wheel by VID/PID alone.
int pc5_ffb_matches(uint16_t vid, uint16_t pid, unsigned interface_number,
                    const uint8_t *descriptor, size_t len)
{
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    if (vid != PC5_FFB_VID || pid != PC5_FFB_PID ||
        interface_number != PC5_FFB_INTERFACE || !descriptor ||
        len != PC5_FFB_DESCRIPTOR_SIZE)
        return 0;
    for (size_t i = 0; i < len; ++i)
        hash = (hash ^ descriptor[i]) * UINT64_C(0x100000001b3);
    return hash == UINT64_C(0x34f0b47a5fee25e5);
}

// Call only after profile match. Other IDs (including PID state) are not input.
// On failure the caller's state is left untouched; caller owns disconnect reset.
int pc5_ffb_decode(const uint8_t *p, size_t len, pc5_ffb_input *out)
{
    if (!p || !out || len != PC5_FFB_INPUT_SIZE || p[0] != PC5_FFB_INPUT_ID)
        return 0;
    pc5_ffb_input v = {0};
    v.x = (uint16_t)(p[1] | (uint16_t)p[2] << 8);
    v.y = (uint16_t)(p[3] | (uint16_t)p[4] << 8);
    v.z = (uint16_t)(p[5] | (uint16_t)(p[6] & 15) << 8);
    v.rx = (uint16_t)((p[6] >> 4) | (uint16_t)p[7] << 4);
    v.ry = (uint16_t)(p[8] | (uint16_t)(p[9] & 15) << 8);
    v.hat = p[9] >> 4;
    v.buttons = (uint32_t)p[10] | (uint32_t)p[11] << 8 | (uint32_t)p[12] << 16;
    *out = v;
    return 1;
}
