#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L20_003F1A78.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L20_003F4320 */

/* Spawns a moby of class 0x1D91 at the position a0 with radius x and a second value y, and puts
   it in state 0. Returns it, or 0 if none was free. */
struct Moby *moby_1d91_spawn(u8 *position, f32 radius, f32 y) {
    struct Moby *moby;
    struct Moby1d91Vars *pvars;

    moby = moby_spawn(0x1D91, 0xB0);
    if (moby == 0) {
        return 0;
    }
    moby->state = 0;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0xFF;
    pvars = moby->pvar;
    *(vu0_q *)&moby->position = *(vu0_q *)position;
    pvars->unk_90 = 10.0f;
    qzero(pvars);
    pvars->unk_94 = 10.0f;
    pvars->radius = radius;
    pvars->unk_9C = y;
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L20_003F4320 */
