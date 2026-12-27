#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00427920 */
#include "vu0.h"


extern s32 timer_tick(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void gatling_draw_beam(void *);

/*
 * Steps the turret's muzzle effect: waits out the timer at pVar +0x270, then takes joint 3's
 * matrix, moves 0.3 along its second row and runs `gatling_draw_beam`.
 * @param obj the turret moby.
 */
void gatling_turret_muzzle_step(struct Moby *moby) {
    vu0_v4 joint[4];
    vu0_v4 step;

    if (timer_tick((u8 *)moby->pvar + 0x270) != 0) {
        return;
    }
    moby_joint_matrix(moby, 3, joint);
    vec_set_length(&step, &joint[1], 0.3f);
    vec_add_ab(&joint[3], &joint[3], &step);
    gatling_draw_beam(moby);
}
/* localdecomp:end func_L40_00427920 */
