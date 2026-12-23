#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct V_003A8330 {
    f32 x, z, y, w;
} __attribute__((aligned(16))) V_003A8330;

/* localdecomp:start func_L08_003AA1F8 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_003A8330.c */


extern s32 thrown_explosive_tint_frames;
extern s32 timer_tick(void *);

/* Ticks the timer at pvars +0x10 and tints the moby by the share left: neutral gray when full,
   turning red as it runs out. */
void thrown_explosive_tint(u8 *moby) {
    u8 *pvars;
    V_003A8330 tint;
    f32 fraction_left;

    pvars = *(u8 **)(moby + 0x68);
    if (pvars != 0) {
        *(u128_t *)&tint = 0;
        tint.x = 128.0f;
        tint.z = 128.0f;
        tint.y = 128.0f;
        tint.w = 255.0f;
        timer_tick(pvars + 0x10);
        fraction_left = (f32)*(s32 *)(pvars + 0x10) / (f32)((thrown_explosive_tint_frames * 5 + 2) / 6);
        *(s32 *)(moby + 0x78) = ((s32)((tint.y - 64.0f) * fraction_left + 64.0f) << 16) | 0xFF000000 | ((s32)((tint.z - 64.0f) * fraction_left + 64.0f) << 8) | (s32)((tint.x - 255.0f) * fraction_left + 255.0f);
    }
}
/* localdecomp:end func_L08_003AA1F8 */
