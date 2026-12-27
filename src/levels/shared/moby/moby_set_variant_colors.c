#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L06_0034A0E0 */
typedef struct {
    u8 pad0[0x8F0];
    u32 colors[4];
    u8 pad_900[0x4];
    s32 unk_904;
    u8 pad_908[0x30];
    s32 red;
    s32 green;
    s32 blue;
} S;
typedef struct {
    /* 0x00 */ u8 pad0[0x68];
    /* 0x68 */ S *pvars;
} O;
/*
 * Sets the moby's four packed colors and an RGB triple at pvars +0x938 from the variant: 0 red, 1
 * green, 2 blue, 3 olive, 4 purple, 5 orange, anything else red.
 */
void moby_set_variant_colors(O *moby) {
    S *pvars = moby->pvars;
    s32 variant = pvars->unk_904;
    if (variant == 0) {
        pvars->colors[0] = 0x7F1010FF; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x30101080; pvars->colors[3] = 0x101030;
        pvars->red = 0xFF; pvars->green = 0; pvars->blue = 0;
    } else if (variant == 1) {
        pvars->colors[0] = 0x7F10FF10; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x30108010; pvars->colors[3] = 0x103010;
        pvars->red = 0; pvars->green = 0xFF; pvars->blue = 0;
    } else if (variant == 2) {
        pvars->colors[0] = 0x7FFF1010; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x30801010; pvars->colors[3] = 0x301010;
        pvars->red = 0; pvars->green = 0; pvars->blue = 0xFF;
    } else if (variant == 3) {
        pvars->colors[0] = 0x7F007F7F; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x20006666; pvars->colors[3] = 0x3030;
        pvars->red = 0x75; pvars->green = 0x75; pvars->blue = 0;
    } else if (variant == 4) {
        pvars->colors[0] = 0x7F96006B; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x2096006B; pvars->colors[3] = 0x450030;
        pvars->red = 0x6B; pvars->green = 0; pvars->blue = 0x96;
    } else if (variant == 5) {
        pvars->colors[0] = 0x7F004C8C; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x20004C8C; pvars->colors[3] = 0x2C42;
        pvars->red = 0x8C; pvars->green = 0x4C; pvars->blue = 0;
    } else {
        pvars->colors[0] = 0x7F1010FF; pvars->colors[1] = 0x6FFFFFFF; pvars->colors[2] = 0x30101080; pvars->colors[3] = 0x101030;
        pvars->red = 0xFF; pvars->green = 0; pvars->blue = 0;
    }
}
/* localdecomp:end func_L06_0034A0E0 */
