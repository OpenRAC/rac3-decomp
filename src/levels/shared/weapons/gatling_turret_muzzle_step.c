#include "common.h"

/* localdecomp:start func_L40_00427920 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_00427920;

extern s32 func_0038CAD0(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L40_004276F0(void *);

/* gatling_turret_muzzle_step: Steps the turret's muzzle effect: waits out the timer at pVar +0x270, then takes joint 3's matrix, moves 0.3 along its second row and runs func_L40_004276F0.
 * @param obj the turret moby.
 */
void func_L40_00427920(u8 *moby) {
    V4_00427920 joint[4];
    V4_00427920 step;

    if (func_0038CAD0(*(u8 **)(moby + 0x68) + 0x270) != 0) {
        return;
    }
    func_003C2EC0(moby, 3, joint);
    func_0038CF68(&step, &joint[1], 0.3f);
    vec_add_ab(&joint[3], &joint[3], &step);
    func_L40_004276F0(moby);
}
/* localdecomp:end func_L40_00427920 */
