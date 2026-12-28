#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_003A5928 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 item_weapon_rows_us[];
extern u8 item_flags_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern u8 n60_fire_rumble_us[];
extern struct Pad *hero_pad_us;
extern s32 game_mode_current_us;
extern s32 n60_fire_timer_us;
extern s32 n60_fire_count_us;
extern s32 n60_fire_sound_pending_us;
extern u8 D_L01_001DB030;
extern u8 D_L01_001E2A40_003A5928[];
extern u8 camera_forward_us[];
extern s32 D_L01_001DE3A0_003A5928;
__asm__(".extern D_L01_001DE3A0_003A5928, 4");
extern s32 n60_bullet_life_us;
__asm__(".extern D_L01_001DE380, 4");
extern u8 n60_muzzle_offset_first_us[8];
__asm__(".extern D_L01_001DE340, 8");
extern u8 n60_muzzle_offset_second_us[8];
__asm__(".extern D_L01_001DE350, 8");

extern void vec_set_length_us(u8 *, GatlingVec4 *, f32);
extern s32 timer_tick_us(s32 *);
extern f32 rand_range_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);

/* Returns the address of the hero's data. */
static __inline__ u8 *hero_003A70A8(void) {
    return ((u8 *)&hero_us);
}

/* Per-frame update of the N60: places its two muzzle points, finds a target and aims at it, and
   while the fire button is held spawns bullets with muzzle effects and rumble. */
void n60_update_us(struct Moby *obj) {
    extern void func_L01_004FC518_003A5928(s32, s32);
    extern void moby_anim_blend_flags(struct Moby *, s32, s32, s32, s32);
    extern void vec_rotate_by_matrix_us(void *, void *, void *);
    extern f32 vec_distance_us(void *, void *);
    extern f32 angle_add_us(f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour_us(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern void n60_bullet_spawn(struct Moby *, void *, void *, s32, s32, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void n60_muzzle_flames_us(struct Moby *);
    extern void n60_muzzle_draw(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    vu0_q a, b, c;
    struct N60Vars *v = obj->pvar;
    u8 *target;
    u8 *p10;
    s32 t;
    f32 d;
    f32 ang;
    f32 w;
    f32 f13;

    if (obj->state == 0) {
        obj->update_dist = 0xFF;
        n60_fire_count_us = 0;
        v->unk_58 = -1;
        obj->state = 1;
    }
    if (weapon_table_l01_us[item_weapon_rows_us[0x2F]].level >= 2) item_flags_us[0x2F] |= 0x20;
    if (weapon_table_l01_us[item_weapon_rows_us[0x2F]].level >= 3) item_flags_us[0x2F] |= 2;
    t = weapon_table_l01_us[item_weapon_rows_us[0x2F]].level;
    if (t == 2) {
        obj->bangles = 3;
    } else if (t == 1) {
        obj->bangles = 1;
    }
    if (((struct Hero *)hero_003A70A8())->state == 1) func_L01_004FC518_003A5928(0x1D, 1);
    if (obj->prev_seq == obj->cur_seq && (obj->anim_flags & 2)) {
        moby_anim_blend_flags(obj, 1, 0, 2, 0);
    }
    vec_rotate_by_matrix_us(&a, n60_muzzle_offset_first_us, obj->matrix);
    vec_add_ab(&a, &a, &obj->position);
    *(vu0_q *)&v->pos = a;
    vec_rotate_by_matrix_us(&b, n60_muzzle_offset_second_us, obj->matrix);
    vec_add_ab(&b, &b, &obj->position);
    *(vu0_q *)&v->pos2 = b;
    p10 = &v->pos;
    vec_set_length_us(&v->unk_40, &obj->matrix[1], -20.0f);
    vec_set_length_us(&v->aim, (GatlingVec4 *)(((u8 *)((struct Hero *)hero_003A70A8())->body_moby) + 0xC0), 1.0f);
    if (D_L01_001DB030 != 0) {
        target = gun_target(p10, &v->aim, DEG_TO_RAD(20.0f), DEG_TO_RAD(10.0f), 50.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f), 0);
    } else {
        target = gun_target(p10, &v->aim, DEG_TO_RAD(3.0f), DEG_TO_RAD(6.0f), 35.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f), 0);
    }
    if (((struct Hero *)hero_003A70A8())->lockon_target != 0) {
        ((struct Hero *)hero_003A70A8())->aimed_target = ((struct Hero *)hero_003A70A8())->lockon_target;
        target = ((struct Hero *)hero_003A70A8())->lockon_target;
    }
    if (target != 0) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(&v->aim, &c, &v->pos);
        vec_set_length_us(&v->aim, &v->aim, 20.0f);
        vec_add_ab(v, &v->aim, &a);
        if (((struct Hero *)hero_003A70A8())->state != 0x1D && ((struct Hero *)hero_003A70A8())->look_cam_mode == 0) {
            d = vec_distance_us(D_L01_001E2A40_003A5928, &c) / 150.0f;
            ang = angle_add_us(v->reticle_roll, DEG_TO_RAD(2.0f));
            v->reticle_roll = ang;
            w = fabs_asm(0.9f - d * 0.65f);
            reticle_marker_add(0, obj, 0xFF0FFF0F, &c, 0x26, -1, 4, w, -ang, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            ((struct Hero *)hero_003A70A8())->aimed_target = target;
        }
    }
    if (((struct Hero *)hero_003A70A8())->gun_points_up != 0 && ((struct Hero *)hero_003A70A8())->state != 0x1D &&
        (((struct Hero *)hero_003A70A8())->look_cam_mode == 0 || ((struct Hero *)hero_003A70A8())->lockon_target != 0)) {
        vec_set_length_us(&v->aim, &obj->matrix[1], -20.0f);
        vec_add_ab(v, &v->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    } else if (((struct Hero *)hero_003A70A8())->state == 0x1D ||
               (((struct Hero *)hero_003A70A8())->look_cam_mode != 0 && ((struct Hero *)hero_003A70A8())->lockon_target == 0)) {
        vec_set_length_us(&v->aim, (GatlingVec4 *)camera_forward_us, 20.0f);
        vec_add_ba(v, &v->aim, &a);
        reticle_marker_add(0, obj, crosshair_colour_us(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        ((struct Hero *)hero_003A70A8())->aimed_target = target;
    } else if (((struct Hero *)hero_003A70A8())->state == 0x1D ||
               (((struct Hero *)hero_003A70A8())->look_cam_mode != 0 && ((struct Hero *)hero_003A70A8())->lockon_target != 0)) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(&v->aim, &c, &v->pos);
        vec_set_length_us(&v->aim, &v->aim, 20.0f);
        vec_add_ab(v, &v->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    } else if (target == 0) {
        vec_set_length_us(&v->aim, (GatlingVec4 *)(((u8 *)((struct Hero *)hero_003A70A8())->body_moby) + 0xC0), 20.0f);
        vec_add_ab(v, &v->aim, &a);
        ((struct Hero *)hero_003A70A8())->crosshair_phase = 0;
        ((struct Hero *)hero_003A70A8())->crosshair_alpha = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && game_mode_current_us == 0 && ((struct Hero *)hero_003A70A8())->item_slots[0].ticks >= 23 &&
         (hero_pad_us->held & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0) ||
        ((hero_pad_us->held & 8) != 0 && ((struct Hero *)hero_003A70A8())->state == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           func_L01_00322F80 (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            n60_fire_count_us = n60_fire_count_us + 1;
            v->unk_54 = 20;
        } while (0);
        if (timer_tick_us(&n60_fire_timer_us) != 0) {
            if (ammo_use(-1, 1) != 0) {
                hero_fire_anim_us(-1);
                n60_fire_sound_pending_us = 1;
                v->unk_58 = rumble_start(n60_fire_rumble_us, 0);
                vec_set_length_us((u8 *)&c, &v->aim, rand_range_us(60.0f, 80.0f) * NTSC_FRAME_TIME);
                moby_play_sound_us(3, 0, obj);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (D_L01_001DE3A0_003A5928 != 0) {
                    n60_bullet_spawn(obj, &v->pos2, &c, 0x10000, n60_bullet_life_us, (weapon_table_l01_us + item_weapon_rows_us[0x2F])->damage, f13);
                    D_L01_001DE3A0_003A5928 = 0;
                } else {
                    n60_bullet_spawn(obj, &v->pos, &c, 0x10000, n60_bullet_life_us, (weapon_table_l01_us + item_weapon_rows_us[0x2F])->damage, f13);
                    D_L01_001DE3A0_003A5928 = 1;
                }
                n60_fire_timer_us = 14;
                draw_callback_add(n60_muzzle_draw, obj);
                n60_muzzle_flames_us(obj);
            } else if ((hero_pad_us->pressed & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0 || n60_fire_sound_pending_us == 1) {
                moby_play_sound_us(4, 0, obj);
                n60_fire_sound_pending_us = 0;
            }
        }
    } else {
        s32 n;
        hero_fire_stop();
        n = v->unk_54;
        n60_fire_timer_us = 0;
        if (n <= 0) n60_fire_count_us = 0;
    }
    if (!((hero_pad_us->held & ((struct Hero *)hero_003A70A8())->item_slots[0].fire_button) != 0 && ammo_get(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (v->unk_58 < 0) return;
        rumble_stop(v->unk_58, 0);
        v->unk_58 = -1;
    }
    if (v->unk_58 > 0) {
        if (rumble_step_active(v->unk_58 - 1, 0) == 0) {
            v->unk_58 = -1;
        }
    }
}
/* localdecomp:end func_L01_003A5928 */
