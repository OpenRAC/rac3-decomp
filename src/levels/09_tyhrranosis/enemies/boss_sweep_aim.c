#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L09_003BF2F8.c, which this file was cut from */
extern u8 *moby_array;

/* localdecomp:start func_L09_003BF3E0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003BF3E0;

typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
} BossAimHeroPosition;
extern BossAimHeroPosition hero;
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
void boss_sweep_aim(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    V4_003BF3E0 angles;
    u8 *weapon;
    f32 target_angle;

    weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    angles = *(V4_003BF3E0 *)&zero_vector_phoenix_attack;
    angles.y = -0.017453292f;
    angles.x = *(f32 *)(pvars + 0xCDC);
    target_angle = angle_sub(*(f32 *)(boss + 0xF8), 1.5707964f);
    if (*(s8 *)(pvars + 0xD2F) == -1) {
        target_angle = angle_sub(angle_add(fast_atan2(hero.x80 - *(f32 *)(weapon + 0x10),
                                                      hero.x84 - *(f32 *)(weapon + 0x14)),
                                        3.1415927f),
                          target_angle);
        angle_approach(&angles, target_angle, pvars + 0xCD8, 0.0050265486f, 0.0050265486f, 0.029670598f, *(s8 *)(pvars + 0xD2F));
        if (angle_between(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = *(s8 *)(pvars + 0xD2F);
            *(s8 *)(pvars + 0xD2F) = 1;
            if (old_direction != 1) {
                pvars[0xD2E]++;
            }
        }
    } else {
        target_angle = angle_sub(fast_atan2(hero.x80 - *(f32 *)(weapon + 0x10),
                                        hero.x84 - *(f32 *)(weapon + 0x14)),
                          target_angle);
        angle_approach(&angles, target_angle, pvars + 0xCD8, 0.0050265486f, 0.0050265486f, 0.029670598f, *(s8 *)(pvars + 0xD2F));
        if (angle_between(angles.x, target_angle) < 0.017453292f) {
            s8 old_direction = *(s8 *)(pvars + 0xD2F);
            *(s8 *)(pvars + 0xD2F) = -1;
            if (old_direction != -1) {
                pvars[0xD2E]++;
            }
        }
    }
    *(f32 *)(pvars + 0xCDC) = angles.x;
    matrix_from_angles_xyz(pvars + 0xC50, &angles);
}
/* localdecomp:end func_L09_003BF3E0 */

/* localdecomp:start func_L09_003BF5F0 */
extern u128_t boss_chase_camera_side_offset __attribute__((section(".sdata")));
__asm__(".extern D_L09_001DE730, 4");
extern vu0_v4 world_up_axis_tyhrranosis __attribute__((section(".sdata")));
extern void camera_scripted_set_position(s32, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void camera_scripted_set_angles(s32, void *);
extern f32 cosine_ease(f32, f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Keeps the scripted camera at the boss, turning smoothly to look at the hero, and puts the
   weapon moby beside it, shifted sideways by up to 1.3 units depending on how far the hero is. */
void boss_chase_camera_update(u8 *boss) {
    u8 *pvars = *(u8 **)(boss + 0x68);
    u8 *weapon = moby_array + (*(s32 *)(pvars + 0xCD0) << 8);
    vu0_v4 position, a, b;
    u8 *ratchet;
    f32 height_drop, side, flat_distance, gap;

    *(u16 *)(weapon + 0x34) &= 0xFFF9;
    *(u128_t *)&position = *(u128_t *)(boss + 0x10);
    camera_scripted_set_position(0, &position);
    *(f32 *)(pvars + 0xD60) = 0.0f;
    flat_distance = vec_distance_xy(boss + 0x10, (u8 *)&hero + 0xD0);
    ratchet = (u8 *)&hero;
    angle_spring(pvars + 0xD64, -fast_atan2(flat_distance, *(f32 *)(ratchet + 0xD8) - *(f32 *)(boss + 0x18)),
        pvars + 0xD74, 0.0432f, 0.43200004f, 0.041887905f, 0);
    angle_spring(pvars + 0xD68,
        fast_atan2(*(f32 *)(ratchet + 0xD0) - *(f32 *)(boss + 0x10),
                      *(f32 *)(ratchet + 0xD4) - *(f32 *)(boss + 0x14)),
        pvars + 0xD78, 0.0432f, 0.43200004f, 0.041887905f, 0);
    *(f32 *)(pvars + 0xD6C) = 0.0f;
    camera_scripted_set_angles(0, pvars + 0xD60);
    *(u128_t *)&a = *(u128_t *)(boss + 0x10);
    *(u128_t *)&b = boss_chase_camera_side_offset;
    height_drop = 0.0f;
    if (*(f32 *)(ratchet + 0x88) < 332.0f)
        height_drop = 332.0f - *(f32 *)(ratchet + 0x88);
    side = 0.0f;
    gap = vec_distance_xy(boss + 0x10, ratchet + 0x80) - height_drop;
    if (gap <= -5.0f)
        side = -1.3f;
    else if (gap >= 15.0f)
        side = 1.3f;
    else
        side = cosine_ease(0.0f, 1.3f, (gap - -5.0f) / 20.0f) * 2.0f - 1.3f;
    b.x *= side;
    b.y *= side;
    vec_rotate_axis(&b, &b, &world_up_axis_tyhrranosis, *(f32 *)(pvars + 0xD68));
    vec_add_ab(&a, &a, &b);
    *(u128_t *)(weapon + 0x10) = *(u128_t *)&a;
    *(f32 *)(weapon + 0xF8) = *(f32 *)(pvars + 0xD68);
}
/* localdecomp:end func_L09_003BF5F0 */
