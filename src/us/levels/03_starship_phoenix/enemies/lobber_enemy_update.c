#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

#include "structs/enemy.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x30];
    /* 0x030 */ struct DamageRecord damage_record;
    /* 0x070 */ struct HitReaction reaction;
    /* 0x130 */ struct TargetInfo target_info;
    /* 0x150 */ struct WalkerRecord walker;
    /* 0x240 */ u8 unk_240[0x10];
    /* 0x250 */ void *controller;
    /* 0x254 */ u8 pad254[0x268 - 0x254];
    /* 0x268 */ s16 fade_frames;
    /* 0x26A */ s16 queue_place;
    /* 0x26C */ u8 pad26C[4];
    /* 0x270 */ u8 layer[0x80];
    /* 0x2F0 */ u8 landing_spot[0x10];
    /* 0x300 */ u8 *weapon;
    /* 0x304 */ u8 pad304[0x30C - 0x304];
    /* 0x30C */ f32 fade_step;
    /* 0x310 */ u8 unk_310[0x10];
} LobberVars;
#include "vu0.h"
extern void func_L03_0032D348_0039EDE8(void *);
f32 fast_atan2_us(f32, f32);
#include "vu0.h"
#include "structs/moby.h"
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);

/* localdecomp:start func_L03_0039EDE8 */
extern void lobber_enemy_init_us(void *);
extern void lobber_enemy_tick_us();
extern void lobber_enemy_set_state_us(void *, s32);
extern void lobber_enemy_approach(void *, f32);
extern void lobber_enemy_aim_landing_us(void *, void *, void *, s32);
extern void lobber_enemy_draw_marker_us(void *);
extern void lobbed_bomb_spawn_us(void *, void *, f32, f32, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_step_in_place(void *);
extern s32 enemy_knockback_update(void *, void *);
extern s32 walker_step_in_place_yaw(void *, f32);
extern s32 enemy_l03_group_token_take(void *, void *);
extern f32 dist2_xy(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 challenge_enemy_may_attack(void *);
extern s16 enemy_group_attack_order_next(void *);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern s32 timer_tick_short_us(void *);
extern f32 fast_atan2_us(f32, f32);

/* Update for an enemy that lobs bombs. Fades in, closes on the target, waits for its turn, marks
   the landing spot, throws and waits for the outcome before moving again. */
void lobber_enemy_update_us(struct Moby *s) {
    LobberVars *p;
    char buf[16];
    f32 f20;
    f32 d;
    u8 *v;
    s32 r;
    s32 t;

    lobber_enemy_init_us(s);
    lobber_enemy_tick_us(s);
    p = s->pvar;
    switch (s->state) {
    case 2:
        if (moby_state_entered(s)) {
            p->fade_step = 1.0f / (f32)p->fade_frames;
        }
        s->opacity = (s32)((1.0f - p->fade_step * (f32)p->fade_frames) * 128.0f);
        if (timer_tick_short_us(&p->fade_frames)) {
            s->opacity = 0x80;
            lobber_enemy_set_state_us(s, 3);
        }
        if (p->weapon != 0) {
            p->weapon[0x23] = s->opacity;
        }
        break;
    case 3:
        walker_step_in_place(s);
        lobber_enemy_set_state_us(s, 5);
    case 4:
        if (enemy_knockback_update(s, &p->reaction.pulse.timer) & 2) {
            lobber_enemy_set_state_us(s, 5);
        }
        break;
    case 5:
        walker_step_in_place(s);
        if (enemy_l03_group_token_take(p->controller, s)) {
            if (dist2_xy(&s->position.x, &p->target_info.position.x) < 64.0f) {
                lobber_enemy_set_state_us(s, 9);
            } else {
                lobber_enemy_set_state_us(s, 6);
            }
        } else {
            lobber_enemy_set_state_us(s, 0xE);
        }
        break;
    case 6:
        p->walker.flags &= ~0x10;
        d = fast_atan2_us(p->target_info.position.x - s->position.x, p->target_info.position.y - s->position.y);
        walker_step_in_place_yaw(s, d);
        if (s->anim_flags & 2) {
            lobber_enemy_set_state_us(s, 7);
        }
        break;
    case 7:
        lobber_enemy_approach(s, 3.0f);
        if (p->target_info.valid != 1 || !enemy_l03_group_token_take(p->controller, s) || dist2_xy(&s->position.x, &p->target_info.position.x) < 16.0f) {
            lobber_enemy_set_state_us(s, 8);
        }
        break;
    case 8:
        if (s->anim_flags & 2) {
            if (p->target_info.valid != 1) {
                lobber_enemy_set_state_us(s, 5);
            } else if (enemy_l03_group_token_take(p->controller, s)) {
                if (dist2_xy(&s->position.x, &p->target_info.position.x) < 64.0f) {
                    lobber_enemy_set_state_us(s, 9);
                } else {
                    lobber_enemy_set_state_us(s, 6);
                }
            } else {
                lobber_enemy_set_state_us(s, 0xE);
            }
        }
        break;
    case 9:
        lobber_enemy_approach(s, 5.0f);
        if (p->target_info.valid != 1) {
            p->walker.flags &= ~0x10;
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state_us(s, 5);
        } else if (!enemy_l03_group_token_take(p->controller, s)) {
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state_us(s, 0xE);
        } else if (dist2_xy(&s->position.x, &p->target_info.position.x) < 64.0f) {
            if (p->queue_place == -1) {
                p->queue_place = enemy_group_attack_order_next(s);
            }
            if (challenge_enemy_may_attack(s)) {
                lobber_enemy_set_state_us(s, 0xA);
            }
        } else {
            p->walker.flags &= ~0x10;
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state_us(s, 5);
        }
        break;
    case 10: {
        u8 *v8 = p->landing_spot;
        lobber_enemy_approach(s, 5.0f);
        r = moby_state_entered(s);
        lobber_enemy_aim_landing_us(s, v8, 0, r & 0xFF);
        draw_callback2_add(lobber_enemy_draw_marker_us, s);
        if (timer_tick_short_us(p->unk_310)) {
            lobber_enemy_set_state_us(s, 0xB);
        }
        break;
    }
    case 11:
        lobber_enemy_approach(s, 5.0f);
        if (anim_frame_reached_us(s, 15.0f) && p->weapon != 0) {
            u8 *v9 = p->landing_spot;
            s32 t9;
            lobber_enemy_aim_landing_us(s, v9, buf, 0);
            f20 = p->damage_record.damage;
            t9 = challenge_enemy_damage_flags(s);
            r = challenge_enemy_damage_type(s, 2);
            lobbed_bomb_spawn_us(buf, v9, 0.10000000894069672f, f20, s, t9, r);
        } else {
            if (moby_anim_frame_number(s) < 15.0f) {
                lobber_enemy_aim_landing_us(s, p->landing_spot, 0, 0);
                draw_callback2_add(lobber_enemy_draw_marker_us, s);
            }
        }
        if (s->anim_flags & 2) {
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state_us(s, 0xC);
        }
        break;
    case 12:
        lobber_enemy_approach(s, 5.0f);
        switch (s->class_byte) {
        case 0:
            break;
        case 1:
            lobber_enemy_set_state_us(s, 0xD);
            break;
        case 2:
        case -1:
            lobber_enemy_set_state_us(s, 5);
            break;
        }
        break;
    case 13:
        if (s->anim_flags & 2) {
            lobber_enemy_set_state_us(s, 5);
        }
        break;
    case 14:
        lobber_enemy_approach(s, 8.0f);
        if (p->target_info.valid != 1) {
            p->walker.flags &= ~0x10;
            lobber_enemy_set_state_us(s, 5);
        } else if (enemy_l03_group_token_take(p->controller, s)) {
            p->walker.flags &= ~0x10;
            lobber_enemy_set_state_us(s, 6);
        }
        break;
    case 1:
        break;
    }
    joint_layer_target_scale_by_flag_us(s, p->layer, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039EDE8 */
