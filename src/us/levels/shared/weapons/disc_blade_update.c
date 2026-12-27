#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/enemy.h"
extern s32 ammo_get(s32);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L01_0036EFC0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 timer;
    /* 0x04 */ f32 angle;
} DiscGunVars;
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern u8 D_L01_001DB030;
extern s32 game_mode_current_us;
extern vu0_v4 disc_blade_muzzle_offset_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD980, 8");
extern vu0_v4 disc_blade_barrel_offset_a_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DD990, 8");
extern vu0_v4 D_L01_001DD9A0_0036EFC0 __attribute__((section(".sdata")));
extern s32 disc_blade_barrel_toggle_us;
__asm__(".extern D_L01_001DD9B0, 4");
extern vu0_v4 D_L01_001E2A40_0036EFC0;
extern vu0_v4 camera_matrix_us;
/* Update for the Disc Blade Gun. Marks the aim-assist target and, when fire is held, launches a
   disc (from level 4, alternately from two barrel points). */
void disc_blade_update_us(struct Moby *moby) {
    extern s32 func_L01_004FC518_0036EFC0(s32, s32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern s32 timer_tick_us(s32 *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void moby_anim_blend_flags(void *, s32, s32, s32, s32);
    extern struct DiscBladeTarget *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern s32 target_mark_draw(void *, void *, s32);
    extern f32 vec_distance_us(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour_us(f32, f32);
    extern s32 ammo_get(s32);
    extern void moby_anim_blend_us(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern void vec_rotate_axis_us(void *, void *, void *, f32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void *blade_disc_spawn(void *, void *, void *, s32, void *, s32, s32, f32);
    vu0_v4 A, B, C;
    DiscGunVars *vars = moby->pvar;
    struct Moby *target;
    u8 *camera;
    s32 k, lowk, mask;
    f32 reach, d, ang;
    struct DamageRecord *r;
    u8 st;

    if (moby->state == 0) {
        vars->timer = 0;
        moby->state = 1;
    }
    if (hero_us.state == 1)
        func_L01_004FC518_0036EFC0(0x1D, 1);
    k = (weapon_table_l01_us + item_weapon_rows_us[0x4F])->level;
    if (k == 3)
        *(s16 *)&moby->bangles = 7;
    if (k == 2)
        *(s16 *)&moby->bangles = 3;
    else if (k == 1)
        *(s16 *)&moby->bangles = k;
    vec_rotate_by_matrix_us(&A, disc_blade_muzzle_offset_us, moby->matrix);
    vec_add_ab(&A, &A, (&moby->position));
    timer_tick_us(&vars->timer);
    B = hero_us.body_moby->matrix[0];
    vec_set_length_us(&B, &B, 0.3499999940395355f);
    if (moby->prev_seq == moby->cur_seq && (moby->anim_flags & 2))
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    reach = 20.0f;
    if (k >= 3)
        reach = 35.0f;
    if (D_L01_001DB030)
        target = gun_target(&A, &B, 0.3490658402442932f, 0.1745329201221466f, 50.0f, 0.7853981852531433f, 0.7853981852531433f, 0);
    else
        target = gun_target(&A, &B, 0.5323254466056824f, 0.5323254466056824f, reach, 0.7853981852531433f, 0.7853981852531433f, 0);
    if (target) {
        target_mark_draw(&C, target, 0);
        if (hero_us.look_cam_mode == 0) {
            d = vec_distance_us(&D_L01_001E2A40_0036EFC0, &C) / 150.0f;
            ang = angle_add_us(vars->angle, 0.03490658476948738f);
            d = d * 0.6499999761581421f;
            vars->angle = ang;
            reticle_marker_add(0, moby, 0xFF0FFF0F, &C, 0x26, -1, 4,
                              fabs_asm(0.8999999761581421f - d), -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
    if (hero_us.state == 0x1D || hero_us.look_cam_mode) {
        s32 ret;
        target = 0;
        ret = crosshair_colour_us(0.9800000190734863f, 150.0f);
        if (0.9800000190734863f < hero_us.look_cam_weight)
            target = hero_us.look_cam_target;
        reticle_marker_add(0, moby, ret, 0, 0x5A, -1, 4,
                          0.800000011920929f, 3.1415927410125732f, 90.0f, 0.5f, 0.5f, 80.0f, 40.0f);
    } else {
        hero_us.crosshair_phase = 0;
        hero_us.crosshair_alpha = 0;
    }
    if (game_mode_current_us)
        goto release;
    if (hero_us.no_firing)
        goto release;
    if (vars->timer != 0)
        goto release;
    if (moby->prev_seq >= 2)
        goto release;
    mask = hero_pad_us->held;
    if (!(mask & hero_us.item_slots[0].fire_button)) {
        if (!(mask & 8))
            goto release;
        if (hero_us.state != 0x1D)
            goto release;
    }
    if (hero_us.item_slots[0].ticks < 0x17)
        goto release;
    if (!ammo_get(-1))
        goto release;
    if (moby->cur_seq == 0)
        moby_anim_blend_us(moby, 1, 0, 4);
    moby_anim_blend_us(moby, 2, 0, 0);
    ammo_use(-1, 1);
    hero_fire_anim_us(-1);
        if (target) {
        r = moby_damage_record_us(target);
        if (((st = target->state) != 0xFE && st != 0xFD) || (r && r->health >= 0.0f) || target->in_view != 0 || hero_us.gun_points_up == 0) {
            vec_sub_ab(&B, &target->position, &A);
        }
    }
    lowk = k < 4;
    if (!lowk) {
        if (hero_us.state == 0x1D || hero_us.look_cam_mode)
            B = camera_matrix_us;
        vec_set_length_us(&B, &B, 0.699999988079071f);
    } else {
        if (hero_us.state != 0x1D && hero_us.look_cam_mode == 0) {
            if (target)
                vec_rotate_axis_us(&B, &B, &hero_us.body_moby->matrix[1], -1.0559241771697998f);
            else
                vec_rotate_axis_us(&B, &B, &hero_us.body_moby->matrix[1], -0.39269909262657166f);
        } else {
            B = camera_matrix_us;
        }
        vec_set_length_us(&B, &B, 0.3499999940395355f);
    }
    if (!lowk) {
        if (disc_blade_barrel_toggle_us) {
            vec_rotate_by_matrix_us(&C, disc_blade_barrel_offset_a_us, moby->matrix);
            vec_add_ab(&C, &C, (&moby->position));
            moby_play_sound_us(1, 0, moby);
            blade_disc_spawn(moby, &C, &B, 0x10000, target, 0, 0, (weapon_table_l01_us + item_weapon_rows_us[0x4F])->damage);
            disc_blade_barrel_toggle_us = 0;
        } else {
            vec_rotate_by_matrix_us(&C, &D_L01_001DD9A0_0036EFC0, moby->matrix);
            vec_add_ab(&C, &C, (&moby->position));
            moby_play_sound_us(1, 0, moby);
            blade_disc_spawn(moby, &C, &B, 0x10000, target, 0, 0, (weapon_table_l01_us + item_weapon_rows_us[0x4F])->damage);
            disc_blade_barrel_toggle_us = 1;
        }
    } else {
        moby_play_sound_us(1, 0, moby);
        blade_disc_spawn(moby, &A, &B, 0x10000, target, 0, 0, (weapon_table_l01_us + item_weapon_rows_us[0x4F])->damage);
    }
    vars->timer = 0x1E;
    return;
release:
    if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) && !ammo_get(-1))
        moby_play_sound_us(2, 0, moby);
}
/* localdecomp:end func_L01_0036EFC0 */
