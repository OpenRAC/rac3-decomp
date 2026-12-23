#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005FFD10);

/* localdecomp:start func_L39_005FFD20 */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, s32, s32);

/* Advances a pulsing color and returns it: dt is the pulse speed in degrees per second (at 50
   frames per second), the counter ramps the alpha up over 20 frames, and flag replaces the
   result with a fixed red. */
s32 func_L39_005FFD20(f32 degrees_per_second, f32 *phase, s32 *frames, s32 flag) {
    s32 color;
    u32 alpha, color_a, color_b;
    *frames += 1;
    if (*frames > 20) {
        *frames = 20;
    }
    *phase = func_0038DAB8(*phase, degrees_per_second * 0.017453292f * 0.0200000014f);
    alpha = (*frames * 5) << 24;
    color_a = alpha | 0xFF0F;
    color_b = alpha | 0xFFFFFF;
    color = func_0038DBD8(func_0038D0B0(*phase) * 0.5f + 0.5f, color_a, color_b);
    if (flag) {
        color = 0x600000FF;
    }
    return color;
}
/* localdecomp:end func_L39_005FFD20 */

/* localdecomp:start func_L39_005FFDF8 */
typedef struct S_005FFDF8_b { u8 pad00[0x10]; s32 f10; } S_005FFDF8_b;
typedef struct S_005FFDF8_a { u8 pad00[0x24]; S_005FFDF8_b *f24; u8 pad28[0x98 - 0x28]; s32 f98; } S_005FFDF8_a;
typedef struct S_005FFDF8_c { u8 pad00[0x2548]; s32 f2548; } S_005FFDF8_c;
extern S_005FFDF8_c *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern S_005FFDF8_a *D_L39_002C2840[8][4];

/* Restores the class collision of the mobys listed for each player, skipping players whose value
   at +0x2548 is a0. */
void func_L39_005FFDF8(s32 team) {
    s32 i, j;
    for (i = 0; i < 8; i++) {
        if (D_L39_0024CE20[i] != 0 && D_L39_0024CE20[i]->f2548 == team) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            S_005FFDF8_a *moby = D_L39_002C2840[i][j];
            if (moby != 0) {
                moby->f98 = moby->f24->f10;
            }
        }
    }
}
/* localdecomp:end func_L39_005FFDF8 */
