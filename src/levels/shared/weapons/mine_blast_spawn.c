#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_003B8498 */
#include "vu0.h"


extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);

/* Spawns a class 0x1C9E moby at pos and fills its pvars; returns it, or 0 if none is free. With
   a direction (a6) it flies that way for a fixed time; without one the two durations a4 and a5
   are converted from 60 to 50 frames per second. */
struct Moby *mine_blast_spawn(vu0_v4 *pos, s32 a1, u8 a2, u8 a3, s16 duration_a, s16 duration_b, void *dir,
                              f32 f0, f32 f1, f32 f2, f32 f3) {
    struct Moby *moby;
    MineBlastVars *pvars;
    s32 life = 0x57; /* FRAMES(105) */

    moby = (struct Moby *)moby_spawn(0x1C9E, 0xC0);
    if (moby == 0) {
        return 0;
    }
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    moby->state = 0;
    pvars = *(MineBlastVars **)&moby->pvar;
    moby->position = *pos;
    pvars->unk_A0 = f0;
    pvars->unk_A4 = f1;
    pvars->unk_B4 = a1;
    pvars->unk_B8 = f2;
    pvars->unk_BC = a2;
    pvars->unk_BD = a3;
    pvars->unk_A8 = f3;
    if (dir != 0) {
        vec_set_length(pvars, dir, 1.0f);
        pvars->unk_BE = 1;
        pvars->life = life;
        pvars->unk_AC = 0x53;
        pvars->unk_BD = 0;
    } else {
        pvars->unk_BE = 0;
        qzero(pvars);
        pvars->unk_AC = (duration_a * 5 + 2) / 6;
        pvars->life = (duration_b * 5 + 2) / 6;
    }
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L32_003B8498 */
