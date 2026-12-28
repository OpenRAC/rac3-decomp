#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_ui.h"
#include "structs/pad.h"
#include "structs/weapon.h"
#include "structs/ui_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_00315638 */
extern u8 plasma_coil_weapon_row_us[];
extern u8 item_flags_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern PlasmaBeamControl D_L01_001E17D0_00315638 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001E17D0_00315638, 32");
extern vu0_v4 D_L01_001E2A40_00315638;
extern vu0_v4 camera_forward_us;
extern u8 *ball_touched_mobys_us[];
extern struct PlasmaCoilArcOscillators plasma_coil_arc_oscillators_us[4];
extern s32 plasma_sparkle_size_max;
__asm__(".extern D_L01_001DC7D8, 4");
extern f32 D_L01_001DC7DC_00315638;
__asm__(".extern D_L01_001DC7DC_00315638, 4");
extern f32 plasma_coil_discharge_rate_us;
__asm__(".extern D_L01_001DC7E0, 4");
extern f32 plasma_coil_idle_charge_us;
__asm__(".extern D_L01_001DC7E4, 4");
extern f32 plasma_coil_warmup_rate_us;
__asm__(".extern D_L01_001DC7E8, 4");
extern f32 plasma_coil_fire_charge_us;
__asm__(".extern D_L01_001DC7EC, 4");
extern s32 plasma_coil_charge_state_us;
__asm__(".extern D_L01_001DC7F0, 4");
extern struct Moby *plasma_coil_last_shot_us;
__asm__(".extern D_L01_001DC7F4, 4");
extern s32 D_L01_001DC7F8_00315638;
__asm__(".extern D_L01_001DC7F8_00315638, 4");
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void joint_layer_hook(void *, s32, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern s32 entity_slot_data(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern void coil_balls_reset(void);
extern void func_L01_004FC518_00315638(s32, s32);
extern s32 timer_tick_us(void *);
extern s32 crosshair_colour_us(f32, f32);
extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void aim_at_target(u8 *, void *, void *, f32);
extern u8 *gun_target_from_hero(void *, s32, f32, f32, f32, f32, f32);
extern s32 ammo_get(s32);
extern f32 vec_distance_us(void *, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void gravity_direction_us(void *, void *, s32);
extern void vec_scale_us(f32 *, f32 *, f32);
extern void vec_set_length_us(f32 *, f32 *, f32);
extern s32 timer_tick_seconds(void *);
extern s32 coil_balls_at_limit(void);
extern s32 ammo_use(s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void *coil_ball_spawn_us(void *, s32, void *, void *);
extern void draw_callback_add(void (*)(u8 *), struct Moby *);
extern void plasma_coil_gun_draw_us(u8 *);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);


/* rac3's charged beam weapon update: rac2's PAL charged_l00_beam_weapon_update_pal
 * (rac2 src/pal/levels/shared/L00_003A44FC-eye.c) with rac3's hero target pick, the target
 * marker and the moby scan for the beam's aim. */
void plasma_coil_update_us(struct Moby *obj) {
    vu0_v4 velocity, origin, aim, tmp, pos;
    u8 query[16];
    struct WeaponRow *weapon;
    f32 speed;
    struct CoilBall2Vars *state;
    u8 *target;

    weapon = &weapon_table_l01_us[plasma_coil_weapon_row_us[0]];
    speed = weapon->shot_speed * NTSC_FRAME_TIME;
    state = obj->pvar;
    if (weapon->level >= 2) {
        item_flags_us[0x10] |= 0x20;
    }
    switch (obj->state) {
    case 0: {
        s32 i, handle;
        if (obj->cur_seq != 0 || (obj->anim_flags & 2) != 0) {
            moby_anim_blend_us(obj, 1, 0, 0);
        }
        joint_layer_hook(obj, 0, &state->layer);
        state->unk_0C = -1;
        state->timer = 0.36666667f;
        state->unk_10 = 0;
        state->angle = 0;
        obj->state = 1;
        D_L01_001E17D0_00315638.time = -1.0f;
        plasma_coil_charge_state_us = 0;
        plasma_sparkle_size_max = 0;
        handle = AcquireEntitySlot(obj, 0, query);
        state->handle = handle;
        state->buf = entity_slot_data(obj->oclass, handle);
        for (i = 0; i < 4; i++) {
            struct PlasmaCoilArcOscillators *entry = &plasma_coil_arc_oscillators_us[i];
            entry->unk_00 = 0.0f; entry->unk_04 = 0.0f; entry->unk_08 = 0.0f;
            entry->unk_0C = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_10 = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_14 = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_18 = rand_range_us(0.25f, 0.75f);
            entry->unk_1C = rand_range_us(0.25f, 0.75f);
            entry->unk_20 = rand_range_us(0.25f, 0.75f);
            entry->unk_24 = 0.0f; entry->unk_28 = 0.0f; entry->unk_2C = 0.0f;
            entry->unk_30 = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_34 = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_38 = rand_range_signed_us(0.05f, 0.3f);
            entry->unk_3C = rand_range_us(0.25f, 0.75f);
            entry->unk_40 = rand_range_us(0.25f, 0.75f);
            entry->unk_44 = rand_range_us(0.25f, 0.75f);
            qzero(&plasma_coil_arc_oscillators_us[i].output0);
            qzero(&plasma_coil_arc_oscillators_us[i].output1);
        }
        coil_balls_reset();
        return;
    }
    case 1: {
        s32 ready;
        D_L01_001E17D0_00315638.time = -1.0f;
        if (hero_us.lockon_target != 0) {
            hero_us.aimed_target = hero_us.lockon_target;
        }
        if (plasma_sparkle_size_max == 0) {
            plasma_sparkle_size_max = 1;
        }
        if (hero_us.state == 1) {
            func_L01_004FC518_00315638(0x1D, 1);
        }
        ready = 1;
        if (hero_us.state == 0x1D || hero_us.look_cam_mode != 0) {
            if (timer_tick_us(&hero_us.aim_fire_delay) == 0) {
                ready = 0;
            }
            reticle_marker_add(0, obj, crosshair_colour_us(1.0f, 150.0f), 0, 0x21, -1, 4,
                              0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            hero_us.crosshair_phase = 0;
            hero_us.crosshair_alpha = 0;
            hero_us.aim_fire_delay = 0x28;
        }
        moby_point_position_us(obj, 0, &origin);
        if (hero_us.aimed_target != 0) {
            aim_at_target(hero_us.aimed_target, &origin, &velocity, speed);
            target = hero_us.aimed_target;
        } else {
            target = gun_target_from_hero(&hero_us.aim_matrix[3], 0, DEG_TO_RAD(10.0f), DEG_TO_RAD(10.0f), 20.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        }
        if (state->timer == 0.0f && target != 0 && ammo_get(-1) != 0) {
            struct DamageRecord *sub;
            u8 *at = target + 0x10;
            f32 d;
            aim = *(vu0_v4 *)at;
            sub = moby_damage_record_us(target);
            if (sub != 0) {
                gravity_direction_us(at, &tmp, 1);
                vec_scale_us(&tmp.x, &tmp.x, sub->aim_height);
                vec_add_ab(&aim, &tmp, at);
            }
            d = vec_distance_us(&D_L01_001E2A40_00315638, &aim);
            {
                f32 part = d / 150.0f;
                reticle_marker_add(0, obj, (s32)0xFF0FFF0F, &aim, 0x26, -1, 4,
                                  fabs_asm(0.9f - part * 0.65f), 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            }
        }
        if (timer_tick_seconds(state) != 0 && hero_us.no_firing == 0 && (hero_pad_us->held & hero_us.item_slots[0].fire_button) != 0
            && ready != 0 && coil_balls_at_limit() == 0 && hero_us.item_slots[0].ticks > 22) {
            if (ammo_use(-1, 1) != 0) {
                D_L01_001E17D0_00315638.mode = 1;
                moby_play_sound_us(2, 0, obj);
                switch (plasma_coil_charge_state_us) {
                case 0:
                    plasma_coil_charge_state_us = 1;
                    state->unk_10 = plasma_coil_idle_charge_us;
                    state->timer = 0.5f;
                    break;
                case 2:
                    plasma_coil_charge_state_us = 1;
                    state->timer = 0.5f;
                    break;
                }
            } else if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) != 0 || D_L01_001E17D0_00315638.mode == 1) {
                moby_play_sound_us(7, 0, obj);
                D_L01_001E17D0_00315638.mode = 0;
            }
        }
        switch (plasma_coil_charge_state_us) {
        case 0: {
            f32 charge = state->unk_10;
            f32 minimum = plasma_coil_idle_charge_us;
            if (charge < minimum) {
                f32 next = charge + plasma_coil_warmup_rate_us;
                state->unk_10 = next;
                if (next > minimum) {
                    state->unk_10 = minimum;
                }
            }
            break;
        }
        case 1: {
            f32 charge = state->unk_10 + D_L01_001DC7DC_00315638;
            f32 limit = plasma_coil_fire_charge_us;
            state->unk_10 = charge;
            if (charge > limit) {
                s32 i, n;
                moby_point_position_us(obj, 0, &aim);
                if (hero_us.gun_points_up == 1) {
                    vec_set_length_us(&velocity.x, &obj->matrix[1].x, -speed);
                } else if (hero_us.look_cam_mode == 1) {
                    vec_set_length_us(&velocity.x, &camera_forward_us.x, speed);
                } else {
                    vec_set_length_us(&velocity.x, &hero_us.aim_matrix[3].x, speed);
                }
                n = ball_damage_us(&aim, 0, obj, 0, 1.0f);
                for (i = 0; i < n; i++) {
                    struct Moby *m = ball_touched_mobys_us[i];
                    struct DamageRecord *sub = moby_damage_record_us(m);
                    if (m == hero_us.body_moby) {
                        continue;
                    }
                    if ((m->mode_flags & 0x1000) == 0) {
                        continue;
                    }
                    if (m->oclass == 0xC87 || m->oclass == 0xECC) {
                        continue;
                    }
                    pos = *(vu0_v4 *)&m->position;
                    if (sub != 0) {
                        moby_gravity_up(m, &tmp, 1);
                        vec_scale_us(&tmp.x, &tmp.x, sub->aim_height);
                        vec_add_ab(&pos, &tmp, &pos);
                    }
                    vec_sub_ab(&velocity, &pos, &aim);
                    vec_set_length_us(&velocity.x, &velocity.x, speed);
                    break;
                }
                if (target != 0) {
                    struct DamageRecord *sub;
                    u8 *at = target + 0x10;
                    tmp = *(vu0_v4 *)at;
                    sub = moby_damage_record_us(target);
                    if (sub != 0) {
                        gravity_direction_us(at, &pos, 1);
                        vec_scale_us(&pos.x, &pos.x, sub->aim_height);
                        vec_add_ba(&tmp, &pos, at);
                    }
                    vec_sub_ab(&velocity, &tmp, &aim);
                    vec_set_length_us(&velocity.x, &velocity.x, speed);
                }
                plasma_coil_last_shot_us = coil_ball_spawn_us(obj, state->handle, &aim, &velocity);
                if (plasma_coil_last_shot_us != 0) {
                    plasma_coil_last_shot_us->parent = obj;
                }
                D_L01_001DC7F8_00315638 = 0x32;
                plasma_coil_charge_state_us = 2;
            }
            break;
        }
        case 2: {
            f32 charge = state->unk_10 - plasma_coil_discharge_rate_us;
            f32 minimum = plasma_coil_idle_charge_us;
            state->unk_10 = charge;
            if (charge <= minimum) {
                state->unk_10 = minimum;
                plasma_coil_charge_state_us = 0;
            }
        }
        }
        if (obj->in_view != 0) {
            draw_callback_add(plasma_coil_gun_draw_us, obj);
        }
        state->angle = angle_sub_us(state->angle, state->unk_10 * DEG_TO_RAD(18.0f));
        state->layer.layer.transform.y = fast_sin_us(state->angle * 0.5f);
        state->layer.layer.transform.w = fast_cos_us(state->angle * 0.5f);
    }
    }
}
/* localdecomp:end func_L01_00315638 */
