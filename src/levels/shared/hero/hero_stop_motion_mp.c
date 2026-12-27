#include "common.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */

/* localdecomp:start func_L39_00638458 */
#include "vu0.h"

extern void mp_hero_clear_move_speeds(void *);

/* Stops the multiplayer hero: zeroes his motion vectors and speeds, calling `mp_hero_clear_move_speeds`
   along the way. */
void hero_stop_motion_mp(struct MpHero *ratchet) {
    qzero(&ratchet->outside_push);
    mp_hero_clear_move_speeds(ratchet);
    *(s32 *)&ratchet->full_speed = 0;
    *(s32 *)&ratchet->yaw_rate = 0;
    *(s32 *)&ratchet->unk_1A8 = 0;
    qzero(&ratchet->velocity);
    qzero(&ratchet->outside_push);
    qzero(&ratchet->resolved_velocity);
    qzero(&ratchet->vertical_velocity);
    qzero(&ratchet->momentum);
    qzero(&ratchet->direction_C0);
    qzero(&ratchet->push);
}
/* localdecomp:end func_L39_00638458 */
