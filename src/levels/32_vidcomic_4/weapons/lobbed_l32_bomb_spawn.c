#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L32_003B47A0 */
extern f32 lobbed_l32_bomb_scale;
extern struct Moby *moby_spawn(s32, s32);
void moby_set_state(s32, s32, s32);

/* Spawns a lobbed projectile (class 0x1C1C) that flies from start to end with the given arc
   height, and returns it, or 0 if there is no free moby. */
struct Moby *lobbed_l32_bomb_spawn(vu0_q *start, vu0_q *end, f32 arc_height) {
    struct Moby *moby = moby_spawn(0x1C1C, 0x50);
    struct LobbedBombVars *pvars;
    if (moby == 0)
        return 0;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x40;
    moby->scale = lobbed_l32_bomb_scale * moby->pclass->scale;
    pvars = moby->pvar;
    *(vu0_q *)&pvars->unk_00 = *start;
    *(vu0_q *)&pvars->target_pos = *end;
    pvars->arc_height = arc_height;
    moby_set_state((s32)moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L32_003B47A0 */
