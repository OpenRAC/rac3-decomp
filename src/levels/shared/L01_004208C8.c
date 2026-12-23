#include "common.h"

LINKER_REMNANT("asm/levels", func_L01_004208C8);

/* localdecomp:start func_L01_004208E0 */
typedef struct {
    s16 h0;
    s16 texture;
} E_41E1B0;

typedef struct {
    u8 pad0[6];
    u8 log2_width;
    u8 log2_height;
} T_41E1B0;

extern E_41E1B0 *D_L01_001DFD20;
extern T_41E1B0 *D_L01_001DFD24;
extern s32 D_L01_001E1068;
extern s32 D_001D4BD0;
extern s32 D_001D4BD4;
extern s32 D_L01_001DFD0C;
extern long func_00396A38(int);

/* Draws a HUD sprite as a textured rectangle with subpixel (1/16 pixel) position and size,
   tinted by col with alpha a. */
void func_L01_004208E0(int sprite, int x, int y, int w, int h, int alpha, unsigned int rgb) {
    T_41E1B0 *texture = &D_L01_001DFD24[D_L01_001DFD20[sprite].texture];
    int texture_width = 1 << texture->log2_width;
    int texture_height = 1 << texture->log2_height;
    u8 *packet;

    *(s32 *)(D_L01_001E1068 + 0) = 0x10000005;
    *(s32 *)(D_L01_001E1068 + 4) = 0;
    *(s32 *)(D_L01_001E1068 + 8) = 0;
    *(s32 *)(D_L01_001E1068 + 0xC) = 0x50000005;
    packet = (u8 *)D_L01_001E1068 + 0x10;
    D_L01_001E1068 = (s32)packet;
    *(long *)(packet + 0) = 0x7400000000008001UL;
    *(long *)(packet + 8) = 0x5353106;
    *(long *)(packet + 0x10) = func_00396A38(sprite);
    *(long *)(packet + 0x18) = 342;
    *(long *)(packet + 0x20) = (long)(u8)rgb | (long)(rgb & 0xFF00) | ((long)(u8)(rgb >> 16) << 16) | ((long)alpha << 24);
    *(long *)(packet + 0x28) = 0;
    *(long *)(packet + 0x30) = (x + D_001D4BD0 - 8) | ((long)(y + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    *(long *)(packet + 0x38) = (texture_height << 20) + (texture_width << 4);
    *(long *)(packet + 0x40) = (x + w + D_001D4BD0 - 8) | ((long)(y + h + D_001D4BD4 - 8) << 16) | ((long)D_L01_001DFD0C << 32);
    *(long *)(packet + 0x48) = 0;
    D_L01_001E1068 = D_L01_001E1068 + 0x50;
}
/* localdecomp:end func_L01_004208E0 */

LINKER_REMNANT("asm/levels", func_L01_00420AE0);
