#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "vu0.h"


/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern u8 *moby_array;

/* localdecomp:start func_L09_003BF3E0 */

extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 zero_vector_phoenix_attack;
__asm__(".extern D_001D66B0, 16");
extern f32 angle_sub(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void matrix_from_angles_xyz(void *, void *);

/* Sweeps the boss's aim back and forth, between the direction of the hero and the opposite one
   relative to its side, and counts each completed swing in the pvars. */
void boss_sweep_aim(struct Moby *boss) {
    struct BossSweepAimVars *pvars = boss->pvar;
    vu0_v4 angles;
    struct Moby *weapon;
    f32 target_angle;

    weapon = moby_array + (pvars->moby_index << 8);
    angles = *(vu0_v4 *)&zero_vector_phoenix_attack;
    angles.y = -0.017453292f;
    angles.x = pvars->unk_CDC;
    target_angle = angle_sub(boss->rotation.z, 1.5707964f);
    if (pvars->old_direction == -1) {
        target_angle = angle_sub(angle_add(fast_atan2(hero.pos.x - weapon->position.x,
                                                      hero.pos.y - weapon->position.y),
                                        3.1415927f),
                          target_angle);
        angle_approach(&angles, target_angle, pvars->goal, 0.0050265486f, 0.0050265486f, 0.029670598f, pvars->old_direction);
        if (angle_between(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = pvars->old_direction;
            pvars->old_direction = 1;
            if (old_direction != 1) {
                pvars->unk_D2E++;
            }
        }
    } else {
        target_angle = angle_sub(fast_atan2(hero.pos.x - weapon->position.x,
                                        hero.pos.y - weapon->position.y),
                          target_angle);
        angle_approach(&angles, target_angle, pvars->goal, 0.0050265486f, 0.0050265486f, 0.029670598f, pvars->old_direction);
        if (angle_between(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = pvars->old_direction;
            pvars->old_direction = -1;
            if (old_direction != -1) {
                pvars->unk_D2E++;
            }
        }
    }
    pvars->unk_CDC = angles.x;
    matrix_from_angles_xyz(pvars->unk_C50, &angles);
}
/* localdecomp:end func_L09_003BF3E0 */

/* localdecomp:start func_L09_003BF5F0 */
extern vu0_q boss_chase_camera_side_offset __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE730, 4");
extern vu0_v4 world_up_axis_tyhrranosis __attribute__((section(".sdata")));
extern void camera_scripted_set_position(s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Keeps the scripted camera at the boss, turning smoothly to look at the hero, and puts the
   weapon moby beside it, shifted sideways by up to 1.3 units depending on how far the hero is. */
void boss_chase_camera_update(struct Moby *boss) {
    struct BossChaseCameraVars *pvars = boss->pvar;
    struct BossChaseCameraWeapon *weapon = moby_array + (pvars->moby_index << 8);
    vu0_v4 position, a, b;
    struct Hero *ratchet;
    f32 height_drop, side, flat_distance, gap;

    weapon->unk_34 &= 0xFFF9;
    position = boss->position;
    camera_scripted_set_position(0, &position);
    pvars->angles = 0.0f;
    flat_distance = vec_distance_xy(&boss->position, &hero.body_center);
    ratchet = &hero;
    angle_spring(pvars->unk_D64, -fast_atan2(flat_distance, ratchet->body_center.z - boss->position.z),
        pvars->unk_D74, 0.0432f, 0.43200004f, 0.041887905f, 0);
    angle_spring(&pvars->unk_D68,
        fast_atan2(ratchet->body_center.x - boss->position.x,
                      ratchet->body_center.y - boss->position.y),
        pvars->unk_D78, 0.0432f, 0.43200004f, 0.041887905f, 0);
    pvars->unk_D6C = 0.0f;
    camera_scripted_set_angles(0, &pvars->angles);
    a = boss->position;
    *(vu0_q *)&b = boss_chase_camera_side_offset;
    height_drop = 0.0f;
    if (ratchet->pos.z < 332.0f)
        height_drop = 332.0f - ratchet->pos.z;
    side = 0.0f;
    gap = vec_distance_xy(&boss->position, &ratchet->pos) - height_drop;
    if (gap <= -5.0f)
        side = -1.3f;
    else if (gap >= 15.0f)
        side = 1.3f;
    else
        side = cosine_ease(0.0f, 1.3f, (gap - -5.0f) / 20.0f) * 2.0f - 1.3f;
    b.x *= side;
    b.y *= side;
    vec_rotate_axis(&b, &b, &world_up_axis_tyhrranosis, pvars->unk_D68);
    vec_add_ab(&a, &a, &b);
    weapon->unk_10 = a;
    weapon->unk_F8 = pvars->unk_D68;
}
/* localdecomp:end func_L09_003BF5F0 */
