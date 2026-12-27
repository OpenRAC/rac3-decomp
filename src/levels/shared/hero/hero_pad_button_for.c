#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/hero/hero_pad_button_for.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_camera_records.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/globals_camera.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
#include "structs/effects_types.h"


/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern struct Hero hero;
extern s32 game_mode_current;
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity;

/* localdecomp:start func_L01_00512DF8 */
extern u8 camera_setting[];
extern u8 hero_body_kind[];

/* Maps a default button mask to the one in use: with a non-zero camera setting and Ratchet as
   the hero, R1 becomes R2, L1 becomes L2 and X also accepts L1. */
long hero_pad_button_for(long buttons) {
    if (camera_setting[0] != 0 && hero_body_kind[0] == 0) {
        switch (buttons) {
        case 0x40:
            return 0x44;
        case 4:
            return 1;
        case 8:
            return 2;
        }
    }
    return buttons;
}
/* localdecomp:end func_L01_00512DF8 */

/* localdecomp:start func_L01_00512E68 */
extern struct Hero hero_00512E68;
extern u8 display_is_50hz_00512E68[];
extern struct Pad *hero_pad;
extern struct CameraTransform camera_transform;
extern vu0_q D_L01_001E2AC0[];
/* Updates the hero's first-person and lock-strafe camera near the end of his tick: handles the
   button that swaps between the two, builds the look frame, moves the camera and eye, and
   decides when the hero camera starts or stops. */
void hero_camera_update(void) {
    extern s32 pad_button_for(s32, s32);
    extern void hero_camera_set(s32);
    extern f32 vec3_dot(void *, void *);
    extern void copy_memory_aligned(void *, void *, s32);
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void mat4_identity(void *);
    extern void matrix_transpose_rotation(HeroFacingMatrix *, HeroFacingMatrix *);
    extern void fps_cam_frame_matrix_off(void *);
    extern void fps_cam_frame_matrix_on(void *);
    extern void vec_scale(void *, void *, f32);
    extern void approach_float(void *, f32, f32);
    extern void fps_cam_update(void *, void *, void *, void *, void *, s32, f32);
    extern void hero_eye_update(void);
    extern void vec_rotate_by_matrix(GatlingVec4 *, f32 *, GatlingVec4 *);
    extern void matrix_from_angles_xyz(void *, void *);
    extern void hero_fp_gun_place(void);
    HeroFacingMatrix matrix;
    GatlingVec4 target;
    struct FpsCamCamState *cam_state;
    struct Moby *hand_item;
    s32 swap_pressed;
    s32 view_setting;
    hero_00512E68.look_cam_flags &= 0xFFF7;
    if (hero_00512E68.look_cam_mode) {
        swap_pressed = hero_pad->held & pad_button_for(4, 0);
        if (swap_pressed && display_is_50hz_00512E68[0xA4] == 1 && (hero_00512E68.state == 1 || hero_00512E68.state == 29)) {
            hero_00512E68.look_cam_flags |= 8;
            hero_camera_set(2);
        } else if (!swap_pressed && display_is_50hz_00512E68[0xA4] == 1 &&
                   (hero_00512E68.look_cam_mode == 2 || (hero_00512E68.look_cam_mode == 1 && vec3_dot(&hero_00512E68.look_cam_offset.x, &hero_00512E68.look_cam_offset.x) == 0.0f))) {
            *(s32 *)&((struct Hero *)&hero_00512E68)->look_cam_offset_len_spd = 0;
            hero_camera_set(1);
            if (hero_00512E68.look_cam_offset_len < 2.0f) hero_00512E68.look_cam_offset_len = 2.0f;
        }
        copy_memory_aligned(hero_00512E68.unk_1480, &hero_00512E68, 0x30);
        *(vu0_q *)&hero_00512E68.unk_14A0.x = D_L01_001E2AC0[0];
        vec_set_length(&hero_00512E68.unk_14A0, &hero_00512E68.unk_14A0, 1.0f);
        vec3_cross(&hero_00512E68.unk_1480[16], hero_00512E68.unk_1480, &hero_00512E68.unk_14A0);
        vec_set_length(&hero_00512E68.unk_1480[16], &hero_00512E68.unk_1480[16], 1.0f);
        vec3_cross(hero_00512E68.unk_1480, &hero_00512E68.unk_14A0, &hero_00512E68.unk_1480[16]);
        vec_set_length(hero_00512E68.unk_1480, hero_00512E68.unk_1480, 1.0f);
        mat4_identity(&matrix);
        matrix_transpose_rotation(&matrix, hero_00512E68.unk_1480);
        copy_memory_aligned(&hero_00512E68.unk_14B0[0], &matrix, 0x30);
        if ((((struct Hero *)&hero_00512E68)->unk_20.z > 0.99999f && hero_00512E68.gravity_boots_on == 0 && !level_custom_gravity) || hero_00512E68.state == 43 || hero_00512E68.state == 44)
            fps_cam_frame_matrix_off(&hero_00512E68.look_cam_matrix[0].x);
        else
            fps_cam_frame_matrix_on(&hero_00512E68.look_cam_matrix[0].x);
        if (hero_00512E68.state_type == 17) {
            target.q = *(vu0_q *)&hero_00512E68.pos;
            target.f[2] += 0.1f;
        } else {
            vec_scale(&target, &hero_00512E68.unk_14A0, 0.7f);
            vec_add_ba(&target, &target, &hero_00512E68.pos);
        }
        view_setting = display_is_50hz_00512E68[0xA4];
        if (!view_setting && (hero_00512E68.state == 1 || hero_00512E68.state == 29)) hero_00512E68.look_cam_flags |= 8;
        if (hero_00512E68.state_type == 3 || hero_00512E68.state_type == 20) {
            if (hero_00512E68.look_cam_limit_up != -0.7853982f) approach_float(&hero_00512E68.look_cam_limit_up, -0.7853982f, 0.041887906f);
        } else {
            if (hero_00512E68.look_cam_limit_up != -1.0471976f) approach_float(&hero_00512E68.look_cam_limit_up, -1.0471976f, 0.041887906f);
        }
        cam_state = (struct FpsCamCamState *)hero_00512E68.look_cam_matrix;
        fps_cam_update(cam_state, hero_pad, (u8 *)cam_state - 0x20, (u8 *)cam_state - 0x30, &target, view_setting, 1.0f);
        hero_eye_update();
        if (hero_00512E68.look_cam_mode && hero_00512E68.item_slots[0].item != 9) {
            hero_00512E68.lockon_strafing = 2;
            hero_00512E68.move_angle = hero_00512E68.look_cam_yaw;
            hero_00512E68.move_dir = hero_00512E68.look_cam_facing;
        }
    } else if (!display_is_50hz_00512E68[0xA4]) {
        hero_00512E68.look_cam_pitch = camera_transform.pitch;
        hero_00512E68.look_cam_yaw = camera_transform.yaw;
        *(vu0_q *)&hero_00512E68.look_cam_facing = camera_transform.vector;
        copy_memory_aligned(&hero_00512E68.look_cam_matrix[0].x, &camera_transform.vector, 0x30);
        vec_set_length(&hero_00512E68.look_cam_matrix[3], &hero_00512E68.unk_10[16], hero_00512E68.look_eye_height);
        vec_add_ab(&hero_00512E68.look_cam_matrix[3], &hero_00512E68.look_cam_matrix[3], &hero_00512E68.pos);
        hero_00512E68.look_eye = hero_00512E68.look_cam_matrix[3];
    }
    if (hero_camera_allowed() || ((hero_00512E68.state == 1 || hero_00512E68.state == 29) && hero_00512E68.look_cam_ready)) {
        if (!hero_00512E68.look_cam_mode) {
            hand_item = hero_00512E68.item_slots[0].moby;
            if (hand_item && hand_item->oclass != 71) {
                vec_sub_ab(&hero_00512E68.unk_14BC[36], &hand_item->position, &hero_00512E68.pos);
                vec_rotate_by_matrix(&hero_00512E68.unk_14BC[36], (f32 *)&hero_00512E68.unk_14BC[36], &hero_00512E68.unk_10[48]);
                matrix_from_angles_xyz(&hero_00512E68.unk_14BC[52], &hand_item->rotation);
            }
            hero_00512E68.look_cam_mode = display_is_50hz_00512E68[0xA4] ? display_is_50hz_00512E68[0xA4] : 2;
            hero_00512E68.unk_16A8 = 1.0f;
            hero_00512E68.unk_16AC = 0;
            *(s32 *)&((struct Hero *)&hero_00512E68)->pull_back = 0;
        }
    } else if (hero_00512E68.state != 1 && hero_00512E68.state != 29) hero_00512E68.look_cam_mode = 0;
    if (!hero_00512E68.body_kind && hero_00512E68.look_cam_mode == 2) hero_fp_gun_place();
}
/* localdecomp:end func_L01_00512E68 */

/* localdecomp:start func_L01_005133E8 */
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u8 mirror_mode_active;
__asm__(".extern D_001D5477, 16");
extern f32 hero_fp_gun_bob_speeds[2];
__asm__(".extern D_L01_001DC080, 4");
extern f32 hero_fp_gun_bob_phase[];
extern u8 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
extern u8 camera_transform_005133E8[];
extern u8 coll_hit_point_l01[];
extern vu0_q D_L01_001E2A50[];
/* First person only: places the hand item's moby in front of the camera using offsets from its
   weapon row, with a small bob, and pulls it back when a line test finds something in front. */
void hero_fp_gun_place(void) {
    extern s32 hero_slot_holds_item_30(s32);
    extern void moby_update_bounds(struct Moby *);
    extern void mat4_from_mat3(void *, void *);
    extern s32 hero_camera_allowed(void);
    extern void approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern void vec4_transform(HeroFacingVector *, HeroFacingVector *, HeroFacingMatrix *);
    extern void matrix_from_angles(HeroFacingMatrix *, u8 *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_to_angles(void *, void *);
    extern void matrix_from_angles_xyz(void *, void *);
    extern void vec_scale(f32 *, f32 *, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern f32 vec_distance(void *, void *);
    extern void approach_eased(f32 *, f32 *, f32, f32, f32, f32);
    extern void copy_matrix_rows3(void *, void *);
    Mat4Rows matrix, rotation;
    GatlingVec4 offset, point, delta;
    struct Hero *ratchet = &hero;
    struct Moby *item_moby = ratchet->item_slots[0].moby;
    u8 *weapon_row;
    u8 *view_offsets;
    struct ClassL01_0050f410Record *base;
    f32 bob_speed, item_radius, pull_back;
    if (item_moby == 0) return;
    if (item_moby->oclass == 0x47) {
        if (ratchet->item_slots[0].unk_3C == 0 && item_moby->state == 0) {
            item_moby->in_view = 0;
            item_moby->mode_flags |= 1;
        } else {
            item_moby->in_view = 1;
            item_moby->mode_flags &= ~1;
        }
        return;
    }
    if (hero_slot_holds_item_30(0)) {
        item_moby->in_view = 0;
        item_moby->mode_flags |= 1;
        if ((*(void (**)(u8 *))&item_moby->update)) ((*(void (**)(u8 *))&item_moby->update))(item_moby);
        moby_update_bounds(item_moby);
        return;
    }
    weapon_row = &weapon_table_l01[item_weapon_rows[ratchet->item_slots[0].item]];
    mat4_from_mat3(&matrix, ratchet->look_cam_matrix);
    view_offsets = weapon_row + 0xA0;
    offset.q = *(vu0_q *)view_offsets;
    offset.f[0] += ratchet->unk_16B8;
    matrix.row[3].q = *(vu0_q *)&ratchet->look_cam_matrix[3];
    matrix.row[3].f[3] = 1.0f;
    if (mirror_mode_active != 0 && !hero_camera_allowed()) offset.f[1] = -offset.f[1];
    {
        struct Hero *motion = &hero;
        if (motion->speed_own_b > 0.02f) {
            bob_speed = hero_fp_gun_bob_speeds[1] * 0.017453292f * 0.020000001f;
        } else {
            bob_speed = hero_fp_gun_bob_speeds[0] * 0.017453292f * 0.020000001f;
        }
    }
    approach_float(hero_fp_gun_bob_phase, bob_speed, 0.010053097f);
    base = (u8 *)hero_fp_gun_bob_phase - 0x16C4;
    base->unk_16C0 = angle_add(base->unk_16C0, base->unk_16C4);
    offset.f[2] += fast_sin(base->unk_16C0) * 0.02f;
    vec4_transform(&item_moby->position, &offset, (HeroFacingMatrix *)&matrix);
    if (!hero_camera_allowed()) {
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(item_moby->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(base->carried));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(item_moby->position) : "j"(qr));
        }
    }
    matrix_from_angles((HeroFacingMatrix *)&rotation, view_offsets + 0x10);
    matrix_multiply(item_moby->matrix, &matrix, &rotation);
    matrix_to_angles(item_moby->matrix, &item_moby->rotation);
    matrix_from_angles_xyz((u8 *)hero_fp_gun_bob_phase - 0x1C4, &item_moby->rotation);
    item_moby->in_view = 1;
    item_moby->mode_flags &= ~1;
    moby_update_bounds(item_moby);
    if (((frame_counter ^ 1) & 1) != 0) {
        f32 scale = 0.0009765625f;
        item_radius = item_moby->bsphere.w * scale;
        vec_scale(point.f, (f32 *)item_moby, scale);
        vec_set_length(delta.f, &item_moby->matrix[1].x, item_radius * -1.2f);
        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)&delta));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)&point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&delta) : "j"(qr));
        }
        if (coll_line(camera_transform_005133E8, &delta, 0, base->body_moby, 0)) {
            pull_back = (base->unk_16B8 - item_radius) + vec_distance(coll_hit_point_l01, &point);
            base->pull_back = pull_back;
            if (pull_back > 0.0f) base->pull_back = 0.0f;
            else if (pull_back < -1.5f) base->pull_back = -1.5f;
        } else *(s32 *)&base->pull_back = 0;
    }
    {
    struct Hero *tail = &hero;
    if (tail->no_hold) tail->pull_back = -1.5f;
    approach_eased(&tail->unk_16B8, tail->unk_16B4, tail->pull_back, 0.006f, 0.006f, 0.10000001f);
    copy_matrix_rows3(tail->aim_matrix, &matrix);
    {
        vu0_q a = *(vu0_q *)&matrix;
        vu0_q b = D_L01_001E2A50[0];
        *(vu0_q *)&tail->aim_matrix[3] = a;
        *(vu0_q *)&tail->aim_angles = b;
    }
    if ((*(void (**)(u8 *))&item_moby->update)) ((*(void (**)(u8 *))&item_moby->update))(item_moby);
    }
}
/* localdecomp:end func_L01_005133E8 */

/* localdecomp:start func_L01_00513800 */

extern s16 hero_health_level_table[];
extern struct PlayerBolts player_bolts;

extern s32 challenge_mode_active(void);

/* Walks the hero's XP level table. Writes the XP threshold of the last level reached and of the
   next one, and adds each reached level's health to max_health. */
void hero_xp_levels(s32 *reached_xp_out, s32 *next_xp_out, s32 *max_health) {
    s32 threshold = 0;
    s32 i;

    for (i = 0; i < 191; i++) {
        if ((hero_health_level_table - 1)[i * 2] < 0) {
            break;
        }
        threshold += (hero_health_level_table - 1)[i * 2];
        if ((player_bolts.unk_34 >> 5) < threshold) {
            break;
        }
        *max_health += hero_health_level_table[i * 2];
        *reached_xp_out = threshold;
        if (challenge_mode_active() == 0 && i >= 90) {
            break;
        }
    }
    *next_xp_out = threshold;
}
/* localdecomp:end func_L01_00513800 */

/* localdecomp:start func_L01_005138F8 */
typedef struct {
    u8 pad0[0x360];
    s32 ground_frames;             /* 0x360: 0 in the air */
    u8 pad364[0x1228 - 0x364];
    s32 item_in_hand;                 /* 0x1228 */
    u8 pad122C[0x2850 - 0x122C];
    s32 health;                    /* 0x2850 */
} HeroLevelFields;
extern s32 frame_counter_005138F8;
extern s32 weapon_level_up_cooldown;
__asm__(".extern D_L01_001DC088, 4");
extern s32 weapon_upgrade_flags[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as `ride_camera_update` does */
__asm__(".extern D_L01_001DFB40_005138F8, 4");
extern s32 hero_health_level_xp[];
extern u8 health_bonus_flags[];
extern u8 story_flags[];
extern u16 help_slots[];
extern s32 equipped_gun[] __attribute__((section(".sdata")));
extern s32 item_xp[];
extern GatlingVec4 hero_pickup_point;
extern s32 weapon_max_level(s32 item);
extern void weapon_level_up(s32 item, s32 show);
extern void weapon_level_message(s32 item);
extern void weapon_upgrade_start(s32 item, s32 next_row);
extern void message_show(s32 msg, s32 frames, s32 line);
extern void help_queue_add(s32 msg, s32 help);
extern void health_level_up(void);
extern void weapon_upgrade_fx_spawn(void);
extern void func_L01_0047B470(s32 a0);
extern void hud_health_show(s32 frames);
extern void level_sound_play(s32 a0, s32 a1, s32 a2);
extern void timer_tick(s32 *timer);
extern void rand_direction(f32 *v, f32 a, f32 b);
extern s32 rand_below(s32 n);
extern void particle_spawn_drift(GatlingVec4 *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at `health_bonus_flags`, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(struct WeaponRow *e) {
    return e->is_weapon != 0;
}

/* The two gun tests of the not-in-hand path are rac2's unlocked(e, i) and owned(i) inlines
   (hero_update_collection_progress, rac2 src/levels/shared/L00_002D3798-g8.c) with early returns;
   special(i), rac2's switch over a few items, has no item here. Their `== 1` tests (bne against the
   loop's hoisted 1) live until reload: with the 1 of `weapon_upgrade_flags`[1] = 1 they give that constant
   retail's $s7, ahead of the 240 ($fp) and of the `weapon_table_l01` base (lui/addiu/mtlo/madd at each
   use). After reload each `return special(i)` arm is the same move $v0,$zero as the shared
   `return 0`, and jump2's cross-jumping removes the arm with its test. As rac2's
   `n >= 2 || (n == 1 && special(i))` the test is gone before allocation; with the `== 1` arm just
   before `return 0`, jump.c's x = a / x = b transforms keep it in the final code. */
static __inline__ s32 special_5138F8(s32 i) {
    return 0;
}
static __inline__ s32 unlocked_5138F8(struct WeaponRow *e, s32 i) {
    if (is_weapon_5138F8(e)) {
        u8 level = e->level;

        if (level < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (level == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
static __inline__ s32 owned_5138F8(s32 i) {
    if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[i]].is_weapon != 0) {
        s32 n = weapon_max_level(i);

        if (n < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (n == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
/* Compares the hero's health maximum with the experience, and levels the hero up when it has
   grown. */
void xp_level_check(void) {
    s32 max_health;
    s32 i;
    s32 item;
    s32 level_cap;
    s32 k;
    u8 ok;
    GatlingVec4 velocity;
    s32 frame = *(s32 *)&frame_counter;
    s32 *lv;

    if ((frame & 0xF) == 1 && frame != 1) {
        return;
    }
    lv = hero_health_level_xp;
    max_health = 10;
    hero_xp_levels(lv, lv - 1, &max_health);
    for (i = 0; i < 10; i++) {
        if (health_bonus_flags[i] != 0) {
            max_health++;
        }
    }
    if (((struct PlayerBolts *)&player_bolts)->max_health != max_health) {
        if (frame_counter_005138F8 >= 11 && ((struct PlayerBolts *)&player_bolts)->max_health < max_health) {
            if (help_slots[0] == 0) {
                help_queue_add(0x7AF, 0);
            }
            health_level_up();
            hud_health_show(300);
            level_sound_play(6, 0, 0);
            if (max_health == 200) {
                message_show(0x12B2, -1, 0);
            } else {
                message_show(0x6C8, -1, 0);
            }
        }
        ((struct PlayerBolts *)&player_bolts)->max_health = max_health;
        if (story_flags[0xBB] == 0 && max_health >= 200) {
            message_show(0x12B2, -1, 0);
            story_flags[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (hero.health <= (s32)((f32)((struct PlayerBolts *)&player_bolts)->max_health * 0.1f)) {
        if (story_flags[0xD3] != 0) {
            s32 missing;

            if (story_flags[0xD3] >= (missing = ((struct PlayerBolts *)&player_bolts)->max_health - hero.health)) {
                hero.health = ((struct PlayerBolts *)&player_bolts)->max_health;
                story_flags[0xD3] = story_flags[0xD3] - missing;
            } else {
                hero.health = hero.health + story_flags[0xD3];
                story_flags[0xD3] = 0;
            }
            func_L01_0047B470(0);
            for (k = 39; k >= 0; k--) {
                rand_direction(velocity.f, 0.020000001f, 0.040000003f);
                particle_spawn_drift(&hero_pickup_point, velocity.f, 0x50804040, 60,
                                  (u8)rand_below(0xFF), 1, 64, 0, 0.5f);
                particle_spawn_drift(&hero_pickup_point, velocity.f, 0x407F7F7F, 60,
                                  (u8)rand_below(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 15) < 25) {
        item_weapon_rows[9] = 0xA4;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 40) < 20) {
        item_weapon_rows[9] = 0xA5;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 60) < 20) {
        item_weapon_rows[9] = 0xC6;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 80) < 25) {
        item_weapon_rows[9] = 0xC7;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 105) < 35) {
        item_weapon_rows[9] = 0xC8;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts)->max_health - 140) < 40) {
        item_weapon_rows[9] = 0xC9;
    } else if (((struct PlayerBolts *)&player_bolts)->max_health >= 180) {
        item_weapon_rows[9] = 0xCA;
    }

    timer_tick(&weapon_level_up_cooldown);
    for (item = 0; item < 156; item++) {
        level_cap = weapon_max_level(item);
        if (challenge_mode_active() == 0) {
            if (level_cap >= 5) {
                level_cap = 4;
            }
        }
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].is_weapon != 0 && ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].level == level_cap) {
            continue;
        }
        if (challenge_mode_active() != 0 && ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].level == 7) {
            continue;
        }
        if (weapon_max_level(item) <= 0) {
            continue;
        }
        if (weapon_level_up_cooldown != 0) {
            continue;
        }
        if ((item_xp[item] >> 5) < ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].xp_next) {
            continue;
        }
        if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((HeroLevelFields *)&(*(struct Hero *)&hero))->item_in_hand == item) {
            if (hero.ground_frames == 0) {
                continue;
            }
            if (equipped_gun[((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                weapon_upgrade_flags[1] = 1;
                weapon_upgrade_start(item, ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].next_row);
                weapon_level_up_cooldown = 50;
                weapon_upgrade_flags[1] = 0;
            } else {
                weapon_level_up(item, 0);
                weapon_level_message(item);
                weapon_level_up_cooldown = 50;
                weapon_upgrade_fx_spawn();
            }
            continue;
        }
        if (challenge_mode_active() != 0) {
            if (((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]], item);
            if (!ok && ((struct WeaponRow *)weapon_table_l01)[item_weapon_rows[item]].level >= 4) {
                continue;
            }
            ok = owned_5138F8(item);
            if (!ok) {
                continue;
            }
        }
        weapon_level_up(item, 0);
        weapon_level_message(item);
        weapon_level_up_cooldown = 50;
    }
}
/* localdecomp:end func_L01_005138F8 */

/* localdecomp:start func_L01_00513EF0 */
typedef struct {
    u8 pad0[0x86];
    s16 mode;
} GameCameraMode;
extern struct DisplayIs50hz display_is_50hz;
extern GameCameraMode *D_L01_001E2A90[];

/* The camera setting if the hero camera may run now, else 0. */
s32 hero_camera_allowed(void) {
    struct Hero *ratchet;
    s32 state;

    if (display_is_50hz.view_setting == 0) {
        if (hero.look_cam_mode == 0) {
            return 0;
        }
    }
    if (hero.look_lockout != 0) {
        return 0;
    }
    /* game modes 2 and 6 */
    if (game_mode_current == 2 || game_mode_current == 6) {
        return 0;
    }
    /* a scripted camera */
    if (D_L01_001E2A90[0] != 0 && D_L01_001E2A90[0]->mode == 5) {
        return 0;
    }
    ratchet = (struct Hero *)&hero;
    if (ratchet->body_kind == 5 || ratchet->state_type == 0x14 || ratchet->health == 0) {
        return 0;
    }
    if (ratchet->unk_28C4 == 0) {
        state = ratchet->state;
        if (state == 0x74 || state == 0x31 || state == 0x1C || state == 0x91 || state == 0xB0 ||
            state == 0x76) {
            return 0;
        }
    }
    return display_is_50hz.view_setting;
}
/* localdecomp:end func_L01_00513EF0 */
