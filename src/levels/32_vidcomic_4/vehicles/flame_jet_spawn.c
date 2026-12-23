#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

typedef struct FlameJetVars {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} FlameJetVars;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    FlameJetVars *f68;
} S_003BED60_arg;

/* declared by functions of L32_003BE008.c, which this file was cut from */
void flame_jet_warmup(void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003BE8E0 */
typedef int u128_t __attribute__((mode(TI)));

extern s32 flame_jet_default_warmup_frames;
__asm__(".extern D_L32_001DF1D8, 4");
extern u8 *moby_spawn(s32, s32);

/* Spawns a flame jet (class 0x1D82) at pos with a warm-up of the given number of frames, or the
   default when that is 0 or less, and returns it. */
u8 *flame_jet_spawn(void *pos, s32 warmup_frames) {
    u8 *moby = moby_spawn(0x1D82, 0x40);
    u8 *pvars;

    if (moby == 0) {
        return 0;
    }
    pvars = *(u8 **)(moby + 0x68);
    *(u8 *)(moby + 0x30) = 0xFF;
    *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
    if (warmup_frames <= 0) {
        s32 default_frames = flame_jet_default_warmup_frames;
        *(s32 *)(pvars + 0x4) = default_frames;
        *(s32 *)(pvars + 0x8) = default_frames;
    } else {
        *(s32 *)(pvars + 0x4) = warmup_frames;
        *(s32 *)(pvars + 0x8) = warmup_frames;
    }
    return moby;
}
/* localdecomp:end func_L32_003BE8E0 */
