#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L03_0039DBE8 */
typedef struct LungerUpdateMoby LungerUpdateMoby;
typedef struct LungerUpdateVars LungerUpdateVars;
struct LungerUpdateVars {
    u8 pad0[0x70]; u8 a70[0xC0]; f32 f130; f32 f134;
    u8 pad138[0x144 - 0x138]; s16 s144;
    u8 pad146[0x188 - 0x146]; s32 i188;
    u8 pad18C[0x250 - 0x18C]; void *p250;
    u8 pad254[0x260 - 0x254]; f32 f260;
    u8 pad264[0x268 - 0x264]; s16 s268; s16 s26A;
    u8 pad26C[0x270 - 0x26C]; u8 a270[0x80];
    u8 a2F0[0x150]; u8 a440[0x10];
    LungerUpdateMoby *p450; u8 pad454[0x458 - 0x454]; s16 s458; u8 b45A; u8 pad45B; f32 f45C;
};
struct LungerUpdateMoby {
    u8 pad0[0x10]; f32 x; f32 y;
    u8 pad18[0x20 - 0x18]; u8 st; u8 pad21[2]; u8 b23;
    u8 pad24[0x60 - 0x24]; u8 b60;
    u8 pad61[0x68 - 0x61]; LungerUpdateVars *p;
};
extern void lunger_enemy_init(void *);
extern void lunger_enemy_tick(void *);
void lunger_enemy_set_state(void *, s32);
void lunger_enemy_approach(void *, f32);
s32 lunger_enemy_lunge_damage(void *);
s32 moby_state_entered(void *);
s32 func_003883C8(void *);
void walker_step_in_place(void *);
s32 enemy_knockback_update(void *, void *);
s32 enemy_l03_group_token_take(void *, void *);
f32 dist2_xy(void *, void *);
f32 func_00388A28(f32, f32);
s32 walker_step_in_place_yaw(void *, f32);
void func_L03_0032D348_0039DBE8(void *);
s32 enemy_group_attack_order_next(void *);
s32 challenge_enemy_may_attack(void *);
s32 anim_frame_reached_us(void *, f32);
void update_moby_transform_history(void *, s32);
s32 walker_step_facing_point(void *, void *);
void clear_moby_transform_history(void *);
s32 func_0037E1D8(s32);
void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern void class_sound_play(s32,s32,void *,s32);

/* Runs an enemy moby state machine (states 1-14): idles, turns toward the target, walks, attacks
 * with timers and sounds, and picks the next state from range checks, then applies hit reactions
 * via `joint_layer_target_scale_by_flag_us`. */
void lunger_enemy_update(LungerUpdateMoby *s) {
    LungerUpdateVars *p;
    s32 v;
    s32 w;
    s32 n;
    s32 m;
    lunger_enemy_init(s);
    lunger_enemy_tick(s);
    p = s->p;
    switch (s->st) {
    case 1:
        break;
    case 2:
        if (moby_state_entered(s)) {
            p->f45C = 1.0f / p->s268;
        }
        s->b23 = (1.0f - p->f45C * p->s268) * 128.0f;
        if (func_003883C8(&p->s268)) {
            s->b23 = 0x80;
            lunger_enemy_set_state(s, 3);
        }
        if (p->p450 != 0) {
            p->p450->b23 = s->b23;
        }
        break;
    case 3:
        walker_step_in_place(s);
        lunger_enemy_set_state(s, 5);
    case 4:
        if ((enemy_knockback_update(s, p->a70) & 2) == 0) {
            break;
        }
        goto L884;
    case 5:
        walker_step_in_place(s);
        if (p->s144 == 1) {
            if (enemy_l03_group_token_take(p->p250, s)) {
                if (dist2_xy(&s->x, &p->f130) < 36.0f) {
                    goto L650;
                }
                goto L660;
            }
            goto L6C8;
        }
        break;
    case 6:
        walker_step_in_place_yaw(s, func_00388A28(p->f130 - s->x, p->f134 - s->y));
        if (s->b60 & 2) {
            lunger_enemy_set_state(s, 7);
        }
        break;
    case 7:
        lunger_enemy_approach(s, 2.0f);
        if (p->s144 == 1) {
            if (enemy_l03_group_token_take(p->p250, s)) {
                if (!(dist2_xy(&s->x, &p->f130) < 6.25f)) {
                    break;
                }
            }
        }
        lunger_enemy_set_state(s, 8);
        break;
    case 8:
        if (!(s->b60 & 2)) {
            break;
        }
        if (p->s144 != 1) {
            goto L884;
        }
        if (enemy_l03_group_token_take(p->p250, s)) {
            if (!(dist2_xy(&s->x, &p->f130) < 36.0f)) {
                goto L660;
            }
            p->s458 = 0;
L650:
            lunger_enemy_set_state(s, 9);
            break;
L660:
            lunger_enemy_set_state(s, 6);
            break;
        }
        goto L6C8;
    case 9:
        lunger_enemy_approach(s, 3.5f);
        if (p->s144 != 1) {
            p->i188 &= ~0x10;
            func_L03_0032D348_0039DBE8(s);
            goto L884;
        }
        if (enemy_l03_group_token_take(p->p250, s) == 0) {
            func_L03_0032D348_0039DBE8(s);
L6C8:
            lunger_enemy_set_state(s, 14);
            break;
        }
        if (func_003883C8(&p->s458)) {
            if (p->s26A == -1) {
                p->s26A = enemy_group_attack_order_next(s);
            }
            if (challenge_enemy_may_attack(s)) {
                p->i188 &= ~0x10;
                lunger_enemy_set_state(s, 10);
            }
        }
        break;
    case 10:
        walker_step_in_place_yaw(s, func_00388A28(p->f130 - s->x, p->f134 - s->y));
        if (anim_frame_reached_us(s, 17.0f)) {
            class_sound_play(6, 0, s, 0x197B);
        }
        if (s->b60 & 2) {
            lunger_enemy_set_state(s, 11);
        }
        break;
    case 11:
        update_moby_transform_history(p->a2F0, 0);
        v = walker_step_facing_point(s, p->a440);
        p->f260 = func_00388A28(s->x - p->f130, s->y - p->f134);
        if (!(v & 0x80)) {
            if (lunger_enemy_lunge_damage(s) == 0) {
                break;
            }
        }
        p->i188 &= ~0x10;
        clear_moby_transform_history(p->a2F0);
        lunger_enemy_set_state(s, 12);
        break;
    case 12:
        walker_step_in_place(s);
        p->f260 = func_00388A28(s->x - p->f130, s->y - p->f134);
        if (s->b60 & 2) {
            p->s458 = func_0037E1D8(30) + 60;
            func_L03_0032D348_0039DBE8(s);
            if (p->b45A) {
                lunger_enemy_set_state(s, 13);
                break;
            }
L884:
            lunger_enemy_set_state(s, 5);
        }
        break;
    case 13:
        lunger_enemy_approach(s, 3.5f);
        if (s->b60 & 2) {
            p->i188 &= ~0x10;
            lunger_enemy_set_state(s, 5);
        }
        break;
    case 14:
        lunger_enemy_approach(s, 5.0f);
        if (p->s144 != 1) {
            p->i188 &= ~0x10;
            lunger_enemy_set_state(s, 5);
            break;
        }
        if (enemy_l03_group_token_take(p->p250, s)) {
            p->i188 &= ~0x10;
            lunger_enemy_set_state(s, 6);
        }
        break;
    }
    joint_layer_target_scale_by_flag_us(s, p->a270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039DBE8 */
