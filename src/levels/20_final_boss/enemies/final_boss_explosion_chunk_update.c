#include "common.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_00402D48 */
extern void moby_set_state(void *, s32, s32);
extern void func_L03_00507030(void *);
extern void final_boss_explosion_chunk_move(u8 *a0, u8 *a1);

/* Update for a moving trail moby: state 1 counts down a fuse, state 2 moves it and lays
   particles until 120 frames pass or the range is used up, and state 3 hands it to
   func_L03_00507030. */
void final_boss_explosion_chunk_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 done;

    switch (moby[0x20]) {
    case 1:
        if (*(u16 *)(moby + 0x96) == 0) {
            moby_set_state(moby, 2, -1);
        } else {
            *(u16 *)(moby + 0x96) -= 1;
        }
        break;
    case 2:
        done = 0;
        *(u16 *)(moby + 0x96) += 1;
        if (*(u16 *)(moby + 0x96) < 120) {
            final_boss_explosion_chunk_move(moby, pvars);
            *(f32 *)(pvars + 0x1C) += *(f32 *)(pvars + 0x20);
            if (*(f32 *)(pvars + 0x24) <= *(f32 *)(pvars + 0x1C)) {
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
        func_L03_00507030(moby);
        break;
    }
}
/* localdecomp:end func_L20_00402D48 */
