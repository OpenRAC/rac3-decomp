#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/moby_types.h"


/* localdecomp:start func_L08_003AA1F8 */
extern s32 thrown_explosive_tint_frames;
extern s32 timer_tick(void *);

/* Ticks the timer at pvars +0x10 and tints the moby by the share left: neutral gray when full,
   turning red as it runs out. */
void thrown_explosive_tint(struct Moby *moby) {
    struct ThrownExplosiveTintVars *pvars;
    ThrownExplosiveMoveView tint;
    f32 fraction_left;

    pvars = moby->pvar;
    if (pvars != 0) {
        *(vu0_q *)&tint = 0;
        tint.x = 128.0f;
        tint.z = 128.0f;
        tint.y = 128.0f;
        tint.w = 255.0f;
        timer_tick(&pvars->timer);
        fraction_left = (f32)pvars->timer / (f32)((thrown_explosive_tint_frames * 5 + 2) / 6);
        moby->glow_color = ((s32)((tint.y - 64.0f) * fraction_left + 64.0f) << 16) | 0xFF000000 | ((s32)((tint.z - 64.0f) * fraction_left + 64.0f) << 8) | (s32)((tint.x - 255.0f) * fraction_left + 255.0f);
    }
}
/* localdecomp:end func_L08_003AA1F8 */
