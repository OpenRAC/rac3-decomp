#include "common.h"

/* localdecomp:start func_L01_00350040 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00350040;
typedef struct { V_00350040 p; V_00350040 a; V_00350040 pad; V_00350040 b; } T_00350040;
extern u8 *func_L01_003B1750(u8 *, f32, f32, V_00350040 *, V_00350040 *, s32, s32, s32, s32);
extern void func_003C2EC0(u8 *, s32, T_00350040 *);

/* Fires a Galactic Ranger shot from the moby's joint 0, starting at the joint's position and
   aimed along its second axis. */
void func_L01_00350040(u8 *moby) {
    T_00350040 joint_matrix;
    V_00350040 muzzle_pos, aim_dir;
    func_003C2EC0(moby, 0, &joint_matrix);
    muzzle_pos = joint_matrix.b;
    aim_dir = joint_matrix.a;
    func_L01_003B1750(moby, 0.0f, 0.65f, &muzzle_pos, &aim_dir, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010);
}
/* localdecomp:end func_L01_00350040 */
