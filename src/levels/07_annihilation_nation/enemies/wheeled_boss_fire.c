#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/enemies/wheeled_boss_fire.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B4308 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003B4308;
extern void moby_point_position(void *, s32, void *);
extern u8 *arena_homing_shot_spawn(u8 *, void *, void *, s32, u8, s32, s32);
/* Fires one shot from joint 13 along the moby's rotation plus the aim angles at pvars+0x610. */
void wheeled_boss_fire(u8 *moby) {
    V4_003B4308 muzzle_position, direction;
    struct Moby *self = (struct Moby *)moby;
    u8 *pvars = self->pvar;
    moby_point_position(moby, 13, (f32 *)&muzzle_position);
    vec_add_ba(&direction, &self->rotation, pvars + 0x610);
    arena_homing_shot_spawn(moby, &muzzle_position, &direction, *(s32 *)(pvars + 0x90), pvars[0x45], 4, 0);
}
/* localdecomp:end func_L07_003B4308 */

/* localdecomp:start func_L07_003B4370 */
extern void wheeled_boss_set_state(u8 *, s32);
extern s32 rand_below(s32);

/* Chooses the next attack from the phase byte and the count of attacks made at pvars+0x668: a
   volley (state 9), or a wait leading to the arm sweep (state 6 or 7) with a random timer. */
void wheeled_boss_choose_attack(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    switch (moby[0x95]) {
    case 1:
        if (pvars[0x668] >= 6) {
            pvars[0x668] = 0;
            wheeled_boss_set_state(moby, 6);
            *(s16 *)(pvars + 0x660) = rand_below(0x53) + 0xD0;
            break;
        }
        /* fall through */
    case 0:
        wheeled_boss_set_state(moby, 9);
        pvars[0x666] = 3;
        break;
    case 2:
        if (pvars[0x668] >= 3) {
            pvars[0x668] = 0;
            wheeled_boss_set_state(moby, 6);
            *(s16 *)(pvars + 0x660) = rand_below(0xA7) + 0x1A1;
        } else {
            wheeled_boss_set_state(moby, 9);
            pvars[0x666] = rand_below(2) + 3;
        }
        break;
    case 3:
        wheeled_boss_set_state(moby, 7);
        *(s16 *)(pvars + 0x660) = rand_below(0x14D) + 0x341;
        break;
    }
}
/* localdecomp:end func_L07_003B4370 */

/* localdecomp:start func_L07_003B4470 */
#include "vu0.h"
__asm__(".extern D_L07_001DE468, 4");
extern f32 wheeled_boss_wheel_radii[3] __attribute__((section(".sdata")));
/* Spins the six wheels: turns each wheel's rotation layer by the distance it moved since its old
   position in ref divided by its radius, with a share of sideways movement, and stores the new
   wheel positions. */
void wheeled_boss_spin_wheels(u8 *moby, vu0_v4 *old_positions) {
    extern void moby_pose_chain(void *, s32, s32 *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 vec3_dot(void *, void *);
    extern f32 vec_length(void *);
    extern void quaternion_from_axis_angle(void *, void *, f32);
    extern void quat_multiply(void *, void *, void *);
    vu0_v4 position, movement;
    vu0_v4 matrix[4];
    vu0_v4 spin;
    s32 joint;
    s32 *jointp=&joint;
    vu0_v4 *row3=&matrix[3];
    vu0_v4 *matp=matrix;
    u8 *pvars = *(u8 **)(moby+0x68);
    u8 *wheel_quat=pvars+0x1C0;
    vu0_v4 *wheel_position=(vu0_v4 *)(pvars+0x330);
    s32 i=0;
    f32 roll, distance, scale, turn;
    /* `wheeled_boss_wheel_radii` holds three wheel radii, shared by both sides. */
    do {
        f32 size=*(f32 *)(moby+0x2C);
        size*=0.0009765625f;
        joint=i;
        moby_pose_chain(moby,1,jointp,matp);
        vec_scale(&position,row3,size);
        vec_rotate_by_matrix(&position,&position,moby+0xC0);
        vec_add_ab(&position,&position,moby+0x10);
        *wheel_position=position;
        vec_sub_ab(&movement,&position,old_positions);
        roll=vec3_dot(&movement,moby+0xC0)/wheeled_boss_wheel_radii[i%3]*0.75f;
        distance=vec_length(&movement);
        turn=roll+(roll<0.0f ? distance * -0.25f : distance * 0.25f);
        i++; old_positions++; wheel_position++;
        quaternion_from_axis_angle(&spin,&matrix[1],-turn);
        quat_multiply(wheel_quat,wheel_quat,&spin);
        scale=1.0f/sqrt_asm(vec3_dot(wheel_quat,wheel_quat)+*(f32 *)(wheel_quat+12)**(f32 *)(wheel_quat+12));
        vec_scale(wheel_quat,wheel_quat,scale);
        *(f32 *)(wheel_quat+12) *= scale;
        wheel_quat+=0x40;
    }while(i<6);
}
/* localdecomp:end func_L07_003B4470 */

/* localdecomp:start func_L07_003B4688 */
extern void moby_point_position(void *, s32, void *);

/* Stores the positions of joints 0 to 5, the wheels, at pvars+0x330. */
void wheeled_boss_save_wheel_positions(void *moby) {
    s32 i;
    u8 *position;

    i = 0;
    position = (u8 *)(*(s32 *)((u8 *)moby + 0x68)) + 0x330;
    do {
        moby_point_position(moby, i, position);
        i++;
        position += 0x10;
    } while (i < 6);
}
/* localdecomp:end func_L07_003B4688 */

/* localdecomp:start func_L07_003B46E8 */
/* Poses the boss's joint layers: turns the upper body towards the point at pvars+0x80 (limited
   to 60 degrees, swaying during the sweep), updates the arm layers and spins one part
   continuously. */
void wheeled_boss_update_pose(u8 *moby) {
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 cosine_ease(f32, f32, f32);
    extern f32 math_soft_clamp(f32 x, f32 lo, f32 hi);
    extern void joint_layer_drive(void *, void *, s32, f32, f32);
    extern void quat_from_axis_rotation(void *, s32, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *shoulder_layer, *elbow_layer, *spin_quat;
    s32 i, j, k;
    if (*(s32 *)(pvars + 0xD8) & 0x10) {
        *(f32 *)(pvars + 0x638) = angle_sub(fast_atan2(*(f32 *)(pvars + 0x80) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x84) - *(f32 *)(moby + 0x14)), *(f32 *)(moby + 0xF8));
        if (moby[0x20] == 7) {
            f32 t = *(f32 *)(pvars + 0x658);
            if (t > 1.0f) t = 2.0f - t;
            *(f32 *)(pvars + 0x638) = angle_add(*(f32 *)(pvars + 0x638), cosine_ease(-0.34906584f, 0.34906584f, t));
        }
        *(f32 *)(pvars + 0x638) = math_soft_clamp(*(f32 *)(pvars + 0x638), -1.0471976f, 1.0471976f);
    } else *(s32 *)(pvars + 0x638) = 0;
    joint_layer_drive(moby, pvars + 0x5D0, 12, 0.014400000683963299f, 0.4320000410079956f);
    spin_quat = pvars + 0x3A0;
    k = 7;
    elbow_layer = pvars + 0x4D0;
    j = 6;
    shoulder_layer = pvars + 0x3D0;
    for (i = 1; i >= 0; i--) {
        joint_layer_drive(moby, shoulder_layer, j, 0.0432f, 0.4320000410079956f);
        j += 3;
        shoulder_layer += 0x80;
        joint_layer_drive(moby, elbow_layer, k, 0.0432f, 0.4320000410079956f);
        k += 3;
        elbow_layer += 0x80;
    }
    *(f32 *)(pvars + 0x654) = angle_add(*(f32 *)(pvars + 0x654), 0.25132743f);
    quat_from_axis_rotation(spin_quat, 1, *(f32 *)(pvars + 0x654));
}
/* localdecomp:end func_L07_003B46E8 */

/* localdecomp:start func_L07_003B48E8 */
/* localdecomp:start func_L07_003B48E8 */
/* Fold x into [lo, hi]: relative position, absolute value, 0.4/0.5 wrap, sign back. */
f32 math_soft_clamp(f32 x, f32 lo, f32 hi) {
    f32 range = hi - lo;
    f32 mid = (lo + hi) * 0.5f;
    f32 offset;
    s32 negative = 0;

    offset = x - mid / range;
    if (offset < 0.0f) {
        offset = -offset;
        negative = 1;
    }
    if (0.4f < offset) {
        f32 eased = (offset - 0.4f) * 0.5f + 0.4f;

        if (0.5f < eased)
            eased = 0.5f;
        offset = eased;
    }
    if (negative)
        offset = -offset;
    return mid + range * offset;
}
/* localdecomp:end func_L07_003B48E8 */
/* localdecomp:end func_L07_003B48E8 */

/* localdecomp:start func_L07_003B4978 */
typedef struct { u8 pad[0x16C]; u8 *p; } FlameTextureListView;
extern FlameTextureListView particle_texture_lists_l07;
/* Emits two flame particles from the end of arm side (joint side*3+8), shooting out along the
   joint's axis (reversed for side 1). */
void wheeled_boss_arm_muzzle_flames(void *moby, u8 side) {
    extern void moby_joint_matrix(void *, s32, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, u32, s32, s32, s32, s32, f32, f32, f32);
    struct { vu0_q matrix[4]; vu0_q position, direction, jitter, velocity; } flame;
    s32 i;
    s32 lifetime;
    f32 start_size,end_size;
    u8 *particle;
    moby_joint_matrix(moby, side * 3 + 8, flame.matrix);
    flame.direction = flame.matrix[0];
    if (side == 1) vec_neg(&flame.direction, &flame.direction);
    vec_scale(&flame.position, &flame.direction, 1.0f);
    vec_add_ab(&flame.position, &flame.matrix[3], &flame.position);
    i=1;
    do {
        flame.jitter = flame.position;
        vec_jitter(&flame.jitter, 1.0f);
        vec_scale(&flame.velocity, &flame.direction, rand_range(0.10000001f, 0.50000006f));
        vec_jitter(&flame.velocity, 0.060000002f);
        lifetime = rand_int(20,30);
        start_size = rand_range(52500.0f,105000.0f);
        end_size = rand_range(315000.0f,525000.0f);
        particle = particle_spawn_flame(&flame.position,&flame.velocity,lifetime,0x808080,rand_below(2) ? 3 : -3,127,0,0,start_size,end_size,0.0f);
        if (particle) particle[2] = *particle_texture_lists_l07.p;
        --i;
    } while (i >= 0);
}
/* localdecomp:end func_L07_003B4978 */

/* localdecomp:start func_L07_003B4B68 */
void wheeled_boss_arm_flame(void *, u8, f32, u8);

/* Runs the flame jets of both arms. With frame -1 it just draws them; otherwise nothing happens
   before frame 21, and every fourth frame also carries the damage value in pvars+0x44. */
void wheeled_boss_flame_jets(void *moby, s16 frame, f32 strength) {
    s32 i;
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    if (frame != -1 && frame < 0x15) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if ((frame & 3) == 0 && frame != -1) {
            wheeled_boss_arm_flame(moby, i, strength, pvars[0x44]);
        } else {
            wheeled_boss_arm_flame(moby, i, strength, 0);
        }
    }
}
/* localdecomp:end func_L07_003B4B68 */

/* localdecomp:start func_L07_003B4C30 */
#include "vu0.h"
extern u8 *flame_jet_texture_list __attribute__((section(".data")));
/* Emits one flame jet from arm side along its joint axis, sized by amount (0 to 1); at full
   strength it adds a second, short-lived one. */
void wheeled_boss_arm_flame(void *moby, u8 side, f32 strength, u8 damage)
{
    extern void moby_joint_matrix(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_jitter(void *, f32);
    extern u8 *particle_spawn_damaging_flame(void *, void *, void *, f32, f32, f32, u32, s32, s32, s32, s32);
    vu0_v4 matrix[4];
    vu0_v4 position;
    vu0_v4 velocity;
    u8 *particle;
    moby_joint_matrix(moby, side * 3 + 8, matrix);
    if (side == 1) vec_neg(matrix, matrix);
    vec_set_length(&position, matrix, 1.0f);
    vec_add_ab(&position, &matrix[3], &position);
    vec_set_length(&velocity, matrix, 0.40000003576278687f);
    vec_jitter(&velocity, 0.04000000283122063f);
    particle = particle_spawn_damaging_flame(moby, &position, &velocity, *(f32 *)((u8 *)moby + 0x18), 84000.0f, strength * 420000.0f,
        0x7F808080, (s32)(strength * 42.0f), 5, damage, 0);
    if (particle) particle[2] = flame_jet_texture_list[0];
    if (strength >= 1.0f) {
        vec_jitter(&position, 0.2f);
        particle = particle_spawn_damaging_flame(moby, &position, &velocity, *(f32 *)((u8 *)moby + 0x18), 84000.0f, 84000.0f,
            0x7F808080, 8, 0, 0, 0);
        if (particle) particle[2] = flame_jet_texture_list[0];
    }
}
/* localdecomp:end func_L07_003B4C30 */
