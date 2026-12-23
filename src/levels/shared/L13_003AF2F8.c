#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
} S_3AC810;

/* localdecomp:start func_L13_003AF2F8 */
#include "vu0.h"
__asm__(".extern D_L13_001DE7B4, 4");
__asm__(".extern D_L13_001DE7B8, 4");
extern f32 D_L13_001DE7B4;
extern f32 D_L13_001DE7B8;
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);

/* Twists a joint layer's yaw towards the target, within the two angle limits; the angle is
   negated for moby flag 0x8000. */
void func_L13_003AF2F8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 joint_pos;
    vu0_v4 to_target;
    f32 yaw;
    f32 limit;

    func_003C2F58(moby, 1, &joint_pos);
    vec_sub_ba(&to_target, pvars + 0x130, &joint_pos);
    yaw = func_0038DB00(func_0038D160(to_target.x, to_target.y), *(f32 *)(moby + 0xF8));
    if (*(u16 *)(moby + 0x34) & 0x8000) {
        yaw = -yaw;
    }
    limit = D_L13_001DE7B4 * 0.017453292f;
    if (yaw < limit) {
        *(f32 *)(pvars + 0x2D8) = limit;
        func_0038DB00(yaw, limit);
    } else {
        limit = D_L13_001DE7B8 * 0.017453292f;
        if (limit < yaw) {
            *(f32 *)(pvars + 0x2D8) = limit;
            func_0038DB00(yaw, limit);
        } else {
            *(f32 *)(pvars + 0x2D8) = yaw;
        }
    }
}
/* localdecomp:end func_L13_003AF2F8 */

/* localdecomp:start func_L13_003AF3B8 */
#include "vu0.h"

__asm__(".extern D_L13_001DE7C8, 4");
__asm__(".extern D_L13_001DE7C4, 4");
extern f32 D_L13_001DE7C8;
extern f32 D_L13_001DE7C4;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 4");
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L13_003B4618(void *, void *, void *, s32, s32);

/* Fires a shot from joint 2 towards the target, with yaw and pitch kept within a cone around the
   joint's direction. On level 16 it holds fire if the line back through the muzzle is blocked. */
void func_L13_003AF3B8(u8 *moby) {
    vu0_v4 joint_matrix[4];
    vu0_v4 direction;
    vu0_v4 back_point;
    u8 *pvars;
    f32 pitch;
    f32 yaw;
    f32 joint_angle;
    f32 limit;
    s32 flags;

    pvars = *(u8 **)(moby + 0x68);
    func_003C2EC0(moby, 2, joint_matrix);
    vec_sub_ba(&direction, pvars + 0x130, &joint_matrix[3]);
    joint_angle = func_0038D160(func_0038CED8(&joint_matrix[0]), joint_matrix[0].z);
    pitch = func_0038DB00(func_0038D160(func_0038CED8(&direction), direction.z), joint_angle);
    limit = D_L13_001DE7C8 * 0.017453292f;
    if (limit < pitch) {
        pitch = limit;
    } else if (pitch < -limit) {
        pitch = -limit;
    }
    pitch = func_0038DAB8(pitch, joint_angle);
    joint_angle = func_0038D160(joint_matrix[0].x, joint_matrix[0].y);
    yaw = func_0038DB00(func_0038D160(direction.x, direction.y), joint_angle);
    limit = D_L13_001DE7C8 * 0.017453292f;
    if (limit < yaw) {
        yaw = limit;
    } else if (yaw < -limit) {
        yaw = -limit;
    }
    yaw = func_0038DAB8(yaw, joint_angle);
    func_00382760(&direction, D_L13_001DE7C4 * 0.020000001f, yaw, pitch);
    flags = 0x08000001;
    if (pvars[0x5F]) {
        flags = 0x08010001;
    }
    func_0038CF68(&back_point, joint_matrix, -1.0f);
    vec_add_ab(&back_point, &back_point, &joint_matrix[3]);
    if (func_003D3CB0(&back_point, &joint_matrix[3], 0x12, moby, 0) == 0 || D_001D545C != 0x10) {
        func_L13_003B4618(moby, &joint_matrix[3], &direction, pvars[0x44], flags);
    }
}
/* localdecomp:end func_L13_003AF3B8 */

/* localdecomp:start func_L13_003AF5E8 */
#include "vu0.h"

__asm__(".extern D_L13_001DE6B8_003AF5E8, 4");
__asm__(".extern D_L13_001DE6BC_003AF5E8, 4");
extern f32 D_L13_001DE6B8_003AF5E8;
extern f32 D_L13_001DE6BC_003AF5E8;
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_003C2F58(void *, s32, void *);

/* Melee hit: damages everything in a ball just beyond joint 2 and in another at joint 3. An
   infected one (pvars +0x5F) adds flag 0x10000. */
void func_L13_003AF5E8(u8 *moby) {
    vu0_v4 joint_matrix[4];
    vu0_v4 hit_pos;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 damage_flags = 1;

    func_003C2EC0(moby, 2, joint_matrix);
    func_0038CF68(&hit_pos, joint_matrix, D_L13_001DE6BC_003AF5E8);
    vec_add_ab(&hit_pos, &joint_matrix[3], &hit_pos);
    if (pvars[0x5F] != 0) {
        damage_flags = 0x10001;
    }
    func_L01_00446780(moby, (u8 *)&hit_pos, damage_flags, 0, 1, 0, D_L13_001DE6B8_003AF5E8, pvars[0x45], 1.0f);
    func_003C2F58(moby, 3, &hit_pos);
    func_L01_00446780(moby, (u8 *)&hit_pos, damage_flags, 0, 1, 0, D_L13_001DE6B8_003AF5E8, pvars[0x45], 1.0f);
}
/* localdecomp:end func_L13_003AF5E8 */
