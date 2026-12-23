#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00350040 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00350040;
typedef struct { V_00350040 p; V_00350040 a; V_00350040 pad; V_00350040 b; } RangerShotJointMatrix;
extern u8 *galactic_ranger_shot_spawn(u8 *, f32, f32, V_00350040 *, V_00350040 *, s32, s32, s32, s32);
extern void moby_joint_matrix(u8 *, s32, RangerShotJointMatrix *);

/* Fires a Galactic Ranger shot from the moby's joint 0, starting at the joint's position and
   aimed along its second axis. */
void moby_fire_ranger_shot(u8 *moby) {
    RangerShotJointMatrix joint_matrix;
    V_00350040 muzzle_pos, aim_dir;
    moby_joint_matrix(moby, 0, &joint_matrix);
    muzzle_pos = joint_matrix.b;
    aim_dir = joint_matrix.a;
    galactic_ranger_shot_spawn(moby, 0.0f, 0.65f, &muzzle_pos, &aim_dir, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010);
}
/* localdecomp:end func_L01_00350040 */
