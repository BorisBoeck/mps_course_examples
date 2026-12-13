#include "font5x7.h"
#include <string.h>

void font5x7_get(char c, uint8_t out[5])
{
    if ((c >= 'a') && (c <= 'z')) c = (char)(c - 'a' + 'A');
    switch (c)
    {
        case ' ': { static const uint8_t g[5] = {0x00, 0x00, 0x00, 0x00, 0x00}; memcpy(out, g, 5); return; }
        case ':': { static const uint8_t g[5] = {0x00, 0x36, 0x36, 0x00, 0x00}; memcpy(out, g, 5); return; }
        case '.': { static const uint8_t g[5] = {0x00, 0x60, 0x60, 0x00, 0x00}; memcpy(out, g, 5); return; }
        case '-': { static const uint8_t g[5] = {0x08, 0x08, 0x08, 0x08, 0x08}; memcpy(out, g, 5); return; }
        case '%': { static const uint8_t g[5] = {0x63, 0x13, 0x08, 0x64, 0x63}; memcpy(out, g, 5); return; }
        case '0': { static const uint8_t g[5] = {0x3E, 0x51, 0x49, 0x45, 0x3E}; memcpy(out, g, 5); return; }
        case '1': { static const uint8_t g[5] = {0x00, 0x42, 0x7F, 0x40, 0x00}; memcpy(out, g, 5); return; }
        case '2': { static const uint8_t g[5] = {0x42, 0x61, 0x51, 0x49, 0x46}; memcpy(out, g, 5); return; }
        case '3': { static const uint8_t g[5] = {0x21, 0x41, 0x45, 0x4B, 0x31}; memcpy(out, g, 5); return; }
        case '4': { static const uint8_t g[5] = {0x18, 0x14, 0x12, 0x7F, 0x10}; memcpy(out, g, 5); return; }
        case '5': { static const uint8_t g[5] = {0x27, 0x45, 0x45, 0x45, 0x39}; memcpy(out, g, 5); return; }
        case '6': { static const uint8_t g[5] = {0x3C, 0x4A, 0x49, 0x49, 0x30}; memcpy(out, g, 5); return; }
        case '7': { static const uint8_t g[5] = {0x01, 0x71, 0x09, 0x05, 0x03}; memcpy(out, g, 5); return; }
        case '8': { static const uint8_t g[5] = {0x36, 0x49, 0x49, 0x49, 0x36}; memcpy(out, g, 5); return; }
        case '9': { static const uint8_t g[5] = {0x06, 0x49, 0x49, 0x29, 0x1E}; memcpy(out, g, 5); return; }
        case 'A': { static const uint8_t g[5] = {0x7E, 0x11, 0x11, 0x11, 0x7E}; memcpy(out, g, 5); return; }
        case 'B': { static const uint8_t g[5] = {0x7F, 0x49, 0x49, 0x49, 0x36}; memcpy(out, g, 5); return; }
        case 'C': { static const uint8_t g[5] = {0x3E, 0x41, 0x41, 0x41, 0x22}; memcpy(out, g, 5); return; }
        case 'D': { static const uint8_t g[5] = {0x7F, 0x41, 0x41, 0x22, 0x1C}; memcpy(out, g, 5); return; }
        case 'E': { static const uint8_t g[5] = {0x7F, 0x49, 0x49, 0x49, 0x41}; memcpy(out, g, 5); return; }
        case 'F': { static const uint8_t g[5] = {0x7F, 0x09, 0x09, 0x09, 0x01}; memcpy(out, g, 5); return; }
        case 'G': { static const uint8_t g[5] = {0x3E, 0x41, 0x49, 0x49, 0x7A}; memcpy(out, g, 5); return; }
        case 'H': { static const uint8_t g[5] = {0x7F, 0x08, 0x08, 0x08, 0x7F}; memcpy(out, g, 5); return; }
        case 'I': { static const uint8_t g[5] = {0x00, 0x41, 0x7F, 0x41, 0x00}; memcpy(out, g, 5); return; }
        case 'J': { static const uint8_t g[5] = {0x20, 0x40, 0x41, 0x3F, 0x01}; memcpy(out, g, 5); return; }
        case 'K': { static const uint8_t g[5] = {0x7F, 0x08, 0x14, 0x22, 0x41}; memcpy(out, g, 5); return; }
        case 'L': { static const uint8_t g[5] = {0x7F, 0x40, 0x40, 0x40, 0x40}; memcpy(out, g, 5); return; }
        case 'M': { static const uint8_t g[5] = {0x7F, 0x02, 0x0C, 0x02, 0x7F}; memcpy(out, g, 5); return; }
        case 'N': { static const uint8_t g[5] = {0x7F, 0x04, 0x08, 0x10, 0x7F}; memcpy(out, g, 5); return; }
        case 'O': { static const uint8_t g[5] = {0x3E, 0x41, 0x41, 0x41, 0x3E}; memcpy(out, g, 5); return; }
        case 'P': { static const uint8_t g[5] = {0x7F, 0x09, 0x09, 0x09, 0x06}; memcpy(out, g, 5); return; }
        case 'Q': { static const uint8_t g[5] = {0x3E, 0x41, 0x51, 0x21, 0x5E}; memcpy(out, g, 5); return; }
        case 'R': { static const uint8_t g[5] = {0x7F, 0x09, 0x19, 0x29, 0x46}; memcpy(out, g, 5); return; }
        case 'S': { static const uint8_t g[5] = {0x46, 0x49, 0x49, 0x49, 0x31}; memcpy(out, g, 5); return; }
        case 'T': { static const uint8_t g[5] = {0x01, 0x01, 0x7F, 0x01, 0x01}; memcpy(out, g, 5); return; }
        case 'U': { static const uint8_t g[5] = {0x3F, 0x40, 0x40, 0x40, 0x3F}; memcpy(out, g, 5); return; }
        case 'V': { static const uint8_t g[5] = {0x1F, 0x20, 0x40, 0x20, 0x1F}; memcpy(out, g, 5); return; }
        case 'W': { static const uint8_t g[5] = {0x7F, 0x20, 0x18, 0x20, 0x7F}; memcpy(out, g, 5); return; }
        case 'X': { static const uint8_t g[5] = {0x63, 0x14, 0x08, 0x14, 0x63}; memcpy(out, g, 5); return; }
        case 'Y': { static const uint8_t g[5] = {0x07, 0x08, 0x70, 0x08, 0x07}; memcpy(out, g, 5); return; }
        case 'Z': { static const uint8_t g[5] = {0x61, 0x51, 0x49, 0x45, 0x43}; memcpy(out, g, 5); return; }
        default: memset(out, 0, 5); return;
    }
}
