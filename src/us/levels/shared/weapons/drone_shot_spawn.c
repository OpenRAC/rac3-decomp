#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

/* NTSC-U version of `drone_shot_spawn`, with a 120-frame lifetime. */
/* localdecomp:start func_L19_003B65B0 */
extern struct Moby *moby_spawn_us(s32, s32);
extern s32 frame_counter_thran_us;
__asm__(".extern D_L19_001DF240, 16");

/* Spawns an enemy shot (class 0x1AEA) at pos with a velocity, a target, an owner and a homing
   kind, expiring 120 frames from now. The fifth argument is ignored. Returns the moby, or 0. */
struct Moby *drone_shot_spawn_us(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1) {
    struct Moby *n = moby_spawn_us(0x1AEA, 0x80);
    struct DroneShotVars *st;

    if (n != 0) {
        n->state = 0;
        n->update_dist = 0xFF;
        st = n->pvar;
        *(vu0_q *)&n->position = *(vu0_q *)a1;
        *(vu0_q *)&st->unk_00 = *(vu0_q *)a1;
        *(vu0_q *)&st->unk_10 = *(vu0_q *)a2;
        st->kind = t1;
        st->target = a3;
        st->unk_24 = frame_counter_thran_us + 120;
        st->owner = a0;
    }
    return n;
}
/* localdecomp:end func_L19_003B65B0 */
