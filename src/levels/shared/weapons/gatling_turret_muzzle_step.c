#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00427920 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00427920;

extern s32 timer_tick(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void gatling_draw_beam(void *);

/* gatling_turret_muzzle_step: Steps the turret's muzzle effect: waits out the timer at pVar +0x270, then takes joint 3's matrix, moves 0.3 along its second row and runs `gatling_draw_beam`.
 * @param obj the turret moby.
 */
void gatling_turret_muzzle_step(u8 *moby) {
    V4_00427920 joint[4];
    V4_00427920 step;

    if (timer_tick(*(u8 **)(moby + 0x68) + 0x270) != 0) {
        return;
    }
    moby_joint_matrix(moby, 3, joint);
    vec_set_length(&step, &joint[1], 0.3f);
    vec_add_ab(&joint[3], &joint[3], &step);
    gatling_draw_beam(moby);
}
/* localdecomp:end func_L40_00427920 */
