#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* declared by functions of L32_003BE008.c, which this file was cut from */
void flame_jet_warmup(void *);
void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L32_003BE8E0 */

extern s32 flame_jet_default_warmup_frames;
__asm__(".extern D_L32_001DF1D8, 4");
extern struct Moby *moby_spawn(s32, s32);

/* Spawns a flame jet (class 0x1D82) at pos with a warm-up of the given number of frames, or the
   default when that is 0 or less, and returns it. */
struct Moby *flame_jet_spawn(void *pos, s32 warmup_frames) {
    struct Moby *moby = moby_spawn(0x1D82, 0x40);
    struct FlameJetVars *pvars;

    if (moby == 0) {
        return 0;
    }
    pvars = moby->pvar;
    moby->update_dist = 0xFF;
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    if (warmup_frames <= 0) {
        s32 default_frames = flame_jet_default_warmup_frames;
        pvars->timer = default_frames;
        pvars->default_frames = default_frames;
    } else {
        pvars->timer = warmup_frames;
        pvars->default_frames = warmup_frames;
    }
    return moby;
}
/* localdecomp:end func_L32_003BE8E0 */
