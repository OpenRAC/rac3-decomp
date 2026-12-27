#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_00402D48 */
extern void moby_set_state(void *, s32, s32);
extern void gui_set_screen_size_forward(void *);
extern void final_boss_explosion_chunk_move(struct Moby *a0, struct FinalBossExplosionChunkL20Vars *a1);

/* Update for a moving trail moby: state 1 counts down a fuse, state 2 moves it and lays
   particles until 120 frames pass or the range is used up, and state 3 hands it to
   `gui_set_screen_size_forward`. */
void final_boss_explosion_chunk_update(struct Moby *moby) {
    struct FinalBossExplosionChunkL20Vars *pvars = moby->pvar;
    s32 done;

    switch (moby->state) {
    case 1:
        if (moby->state_time == 0) {
            moby_set_state(moby, 2, -1);
        } else {
            moby->state_time -= 1;
        }
        break;
    case 2:
        done = 0;
        moby->state_time += 1;
        if (moby->state_time < 120) {
            final_boss_explosion_chunk_move(moby, pvars);
            pvars->unk_1C += pvars->unk_20;
            if (pvars->unk_24 <= pvars->unk_1C) {
                done = 1;
            }
        } else {
            done = 1;
        }
        if (done) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        gui_set_screen_size_forward(moby);
        break;
    }
}
/* localdecomp:end func_L20_00402D48 */
