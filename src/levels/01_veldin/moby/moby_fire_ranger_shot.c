#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_00350040 */
typedef struct {
    /* 0x00 */ vu0_v4 p;
    /* 0x10 */ vu0_v4 a;
    /* 0x20 */ vu0_v4 pad;
    /* 0x30 */ vu0_v4 b;
} RangerShotJointMatrix;
extern u8 *galactic_ranger_shot_spawn(struct Moby *, f32, f32, vu0_v4 *, vu0_v4 *, s32, s32, s32, s32);
extern void moby_joint_matrix(struct Moby *, s32, RangerShotJointMatrix *);

/* Fires a Galactic Ranger shot from the moby's joint 0, starting at the joint's position and
   aimed along its second axis. */
void moby_fire_ranger_shot(struct Moby *moby) {
    RangerShotJointMatrix joint_matrix;
    vu0_v4 muzzle_pos, aim_dir;
    moby_joint_matrix(moby, 0, &joint_matrix);
    muzzle_pos = joint_matrix.b;
    aim_dir = joint_matrix.a;
    galactic_ranger_shot_spawn(moby, 0.0f, 0.65f, &muzzle_pos, &aim_dir, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010);
}
/* localdecomp:end func_L01_00350040 */
