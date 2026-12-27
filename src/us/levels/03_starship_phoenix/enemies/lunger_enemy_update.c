#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039DBE8 */
typedef struct LungerUpdateVars LungerUpdateVars;
struct LungerUpdateVars {
    /* 0x000 */ u8 pad0[0x70];
    /* 0x070 */ u8 unk_70[0xC0];
    /* 0x130 */ f32 unk_130;
    /* 0x134 */ f32 unk_134;
    /* 0x138 */ u8 pad138[0x144 - 0x138];
    /* 0x144 */ s16 unk_144;
    /* 0x146 */ u8 pad146[0x188 - 0x146];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ u8 pad18C[0x250 - 0x18C];
    /* 0x250 */ void *controller;
    /* 0x254 */ u8 pad254[0x260 - 0x254];
    /* 0x260 */ f32 unk_260;
    /* 0x264 */ u8 pad264[0x268 - 0x264];
    /* 0x268 */ s16 unk_268;
    /* 0x26A */ s16 unk_26A;
    /* 0x26C */ u8 pad26C[0x270 - 0x26C];
    /* 0x270 */ u8 unk_270[0x80];
    /* 0x2F0 */ u8 unk_2F0[0x150];
    /* 0x440 */ u8 unk_440[0x10];
    /* 0x450 */ struct Moby *unk_450;
    /* 0x454 */ u8 pad454[0x458 - 0x454];
    /* 0x458 */ s16 unk_458;
    /* 0x45A */ u8 unk_45A;
    /* 0x45B */ u8 pad45B;
    /* 0x45C */ f32 unk_45C;
};
extern void lunger_enemy_init_us(void *);
extern void lunger_enemy_tick_us(void *);
void lunger_enemy_set_state_us(void *, s32);
void lunger_enemy_approach(void *, f32);
s32 lunger_enemy_lunge_damage(void *);
s32 moby_state_entered(void *);
s32 timer_tick_short_us(void *);
void walker_step_in_place(void *);
s32 enemy_knockback_update(void *, void *);
s32 enemy_l03_group_token_take(void *, void *);
f32 dist2_xy(void *, void *);
f32 fast_atan2_us(f32, f32);
s32 walker_step_in_place_yaw(void *, f32);
void func_L03_0032D348_0039DBE8(void *);
s32 enemy_group_attack_order_next(void *);
s32 challenge_enemy_may_attack(void *);
s32 anim_frame_reached_us(void *, f32);
void update_moby_transform_history(void *, s32);
s32 walker_step_facing_point(void *, void *);
void clear_moby_transform_history(void *);
s32 rand_below_us(s32);
void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern void class_sound_play(s32,s32,void *,s32);

/* Runs an enemy moby state machine (states 1-14): idles, turns toward the target, walks, attacks
 * with timers and sounds, and picks the next state from range checks, then applies hit reactions
 * via `joint_layer_target_scale_by_flag_us`. */
void lunger_enemy_update_us(struct Moby *s) {
    LungerUpdateVars *p;
    s32 v;
    s32 w;
    s32 n;
    s32 m;
    lunger_enemy_init_us(s);
    lunger_enemy_tick_us(s);
    p = s->pvar;
    switch (s->state) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(s)) {
            p->unk_45C = 1.0f / p->unk_268;
        }
        s->opacity = (1.0f - p->unk_45C * p->unk_268) * 128.0f;
        if (timer_tick_short_us(&p->unk_268)) {
            s->opacity = 0x80;
            lunger_enemy_set_state_us(s, 3);
        }
        if (p->unk_450 != 0) {
            p->unk_450->opacity = s->opacity;
        }
        break;
    case 3:
        walker_step_in_place(s);
        lunger_enemy_set_state_us(s, 5);
    case 4:
        if ((enemy_knockback_update(s, p->unk_70) & 2) == 0) {
            break;
        }
        goto L884;
    case 5:
        walker_step_in_place(s);
        if (p->unk_144 == 1) {
            if (enemy_l03_group_token_take(p->controller, s)) {
                if (dist2_xy(&s->position.x, &p->unk_130) < 36.0f) {
                    goto L650;
                }
                goto L660;
            }
            goto L6C8;
        }
        break;
    case 6:
        walker_step_in_place_yaw(s, fast_atan2_us(p->unk_130 - s->position.x, p->unk_134 - s->position.y));
        if (s->anim_flags & 2) {
            lunger_enemy_set_state_us(s, 7);
        }
        break;
    case 7:
        lunger_enemy_approach(s, 2.0f);
        if (p->unk_144 == 1) {
            if (enemy_l03_group_token_take(p->controller, s)) {
                if (!(dist2_xy(&s->position.x, &p->unk_130) < 6.25f)) {
                    break;
                }
            }
        }
        lunger_enemy_set_state_us(s, 8);
        break;
    case 8:
        if (!(s->anim_flags & 2)) {
            break;
        }
        if (p->unk_144 != 1) {
            goto L884;
        }
        if (enemy_l03_group_token_take(p->controller, s)) {
            if (!(dist2_xy(&s->position.x, &p->unk_130) < 36.0f)) {
                goto L660;
            }
            p->unk_458 = 0;
L650:
            lunger_enemy_set_state_us(s, 9);
            break;
L660:
            lunger_enemy_set_state_us(s, 6);
            break;
        }
        goto L6C8;
    case 9:
        lunger_enemy_approach(s, 3.5f);
        if (p->unk_144 != 1) {
            p->unk_188 &= ~0x10;
            func_L03_0032D348_0039DBE8(s);
            goto L884;
        }
        if (enemy_l03_group_token_take(p->controller, s) == 0) {
            func_L03_0032D348_0039DBE8(s);
L6C8:
            lunger_enemy_set_state_us(s, 14);
            break;
        }
        if (timer_tick_short_us(&p->unk_458)) {
            if (p->unk_26A == -1) {
                p->unk_26A = enemy_group_attack_order_next(s);
            }
            if (challenge_enemy_may_attack(s)) {
                p->unk_188 &= ~0x10;
                lunger_enemy_set_state_us(s, 10);
            }
        }
        break;
    case 10:
        walker_step_in_place_yaw(s, fast_atan2_us(p->unk_130 - s->position.x, p->unk_134 - s->position.y));
        if (anim_frame_reached_us(s, 17.0f)) {
            class_sound_play(6, 0, s, 0x197B);
        }
        if (s->anim_flags & 2) {
            lunger_enemy_set_state_us(s, 11);
        }
        break;
    case 11:
        update_moby_transform_history(p->unk_2F0, 0);
        v = walker_step_facing_point(s, p->unk_440);
        p->unk_260 = fast_atan2_us(s->position.x - p->unk_130, s->position.y - p->unk_134);
        if (!(v & 0x80)) {
            if (lunger_enemy_lunge_damage(s) == 0) {
                break;
            }
        }
        p->unk_188 &= ~0x10;
        clear_moby_transform_history(p->unk_2F0);
        lunger_enemy_set_state_us(s, 12);
        break;
    case 12:
        walker_step_in_place(s);
        p->unk_260 = fast_atan2_us(s->position.x - p->unk_130, s->position.y - p->unk_134);
        if (s->anim_flags & 2) {
            p->unk_458 = rand_below_us(30) + 60;
            func_L03_0032D348_0039DBE8(s);
            if (p->unk_45A) {
                lunger_enemy_set_state_us(s, 13);
                break;
            }
L884:
            lunger_enemy_set_state_us(s, 5);
        }
        break;
    case 13:
        lunger_enemy_approach(s, 3.5f);
        if (s->anim_flags & 2) {
            p->unk_188 &= ~0x10;
            lunger_enemy_set_state_us(s, 5);
        }
        break;
    case 14:
        lunger_enemy_approach(s, 5.0f);
        if (p->unk_144 != 1) {
            p->unk_188 &= ~0x10;
            lunger_enemy_set_state_us(s, 5);
            break;
        }
        if (enemy_l03_group_token_take(p->controller, s)) {
            p->unk_188 &= ~0x10;
            lunger_enemy_set_state_us(s, 6);
        }
        break;
    }
    joint_layer_target_scale_by_flag_us(s, p->unk_270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039DBE8 */
