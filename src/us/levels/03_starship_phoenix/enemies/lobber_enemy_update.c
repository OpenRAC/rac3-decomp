#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A05D0 (src/levels/03_starship_phoenix/L03_0039FEF0.c) */
#include "vu0.h"
typedef struct {
    u8 pad0[0x44]; u8 b44;
    u8 pad45[0x70 - 0x45]; u8 a70[0xC0];
    f32 f130; f32 f134;
    u8 pad138[0x144 - 0x138]; s16 s144;
    u8 pad146[0x188 - 0x146]; s32 i188;
    u8 pad18C[0x250 - 0x18C]; void *p250;
    u8 pad254[0x268 - 0x254]; s16 s268; s16 s26A; u8 pad26C[4]; u8 a270[0x80];
    u8 a2F0[0x10]; u8 *p300;
    u8 pad304[0x30C - 0x304]; f32 f30C; u8 a310[0x10];
} LobberVars;
typedef struct {
    u8 pad0[0x10]; f32 x; f32 y; u8 pad18[0x8]; u8 st;
    u8 pad21[2]; u8 b23;
    u8 pad24[0x60 - 0x24]; u8 b60;
    u8 pad61[0x68 - 0x61]; LobberVars *p;
    u8 pad6C[0xBC - 0x6C]; u8 bBC;
} LobberMoby;
#include "vu0.h"
extern void func_L03_0032D348_0039EDE8(void *);
f32 func_00388A28(f32, f32);
#include "vu0.h"
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);

/* localdecomp:start func_L03_0039EDE8 */
extern void lobber_enemy_init(void *);
extern void lobber_enemy_tick();
extern void lobber_enemy_set_state(void *, s32);
extern void lobber_enemy_approach(void *, f32);
extern void lobber_enemy_aim_landing(void *, void *, void *, s32);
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
extern void func_L03_0032D348_0039EDE8(void *);
extern s32 challenge_enemy_damage_flags(void *);
extern s32 challenge_enemy_damage_type(void *, s32);
extern void draw_callback2_add(void *, void *);
extern void joint_layer_target_scale_by_flag_us(void *, void *, s32, s32, f32);
extern s32 func_003883C8(void *);
extern f32 func_00388A28(f32, f32);

void lobber_enemy_update(LobberMoby *s) {
    LobberVars *p;
    char buf[16];
    f32 f20;
    f32 d;
    u8 *v;
    s32 r;
    s32 t;

    lobber_enemy_init(s);
    lobber_enemy_tick(s);
    p = s->p;
    switch (s->st) {
    case 2:
        if (moby_state_entered(s)) {
            p->f30C = 1.0f / (f32)p->s268;
        }
        s->b23 = (s32)((1.0f - p->f30C * (f32)p->s268) * 128.0f);
        if (func_003883C8(&p->s268)) {
            s->b23 = 0x80;
            lobber_enemy_set_state(s, 3);
        }
        if (p->p300 != 0) {
            p->p300[0x23] = s->b23;
        }
        break;
    case 3:
        walker_step_in_place(s);
        lobber_enemy_set_state(s, 5);
    case 4:
        if (enemy_knockback_update(s, p->a70) & 2) {
            lobber_enemy_set_state(s, 5);
        }
        break;
    case 5:
        walker_step_in_place(s);
        if (enemy_l03_group_token_take(p->p250, s)) {
            if (dist2_xy(&s->x, &p->f130) < 64.0f) {
                lobber_enemy_set_state(s, 9);
            } else {
                lobber_enemy_set_state(s, 6);
            }
        } else {
            lobber_enemy_set_state(s, 0xE);
        }
        break;
    case 6:
        p->i188 &= ~0x10;
        d = func_00388A28(p->f130 - s->x, p->f134 - s->y);
        walker_step_in_place_yaw(s, d);
        if (s->b60 & 2) {
            lobber_enemy_set_state(s, 7);
        }
        break;
    case 7:
        lobber_enemy_approach(s, 3.0f);
        if (p->s144 != 1 || !enemy_l03_group_token_take(p->p250, s) || dist2_xy(&s->x, &p->f130) < 16.0f) {
            lobber_enemy_set_state(s, 8);
        }
        break;
    case 8:
        if (s->b60 & 2) {
            if (p->s144 != 1) {
                lobber_enemy_set_state(s, 5);
            } else if (enemy_l03_group_token_take(p->p250, s)) {
                if (dist2_xy(&s->x, &p->f130) < 64.0f) {
                    lobber_enemy_set_state(s, 9);
                } else {
                    lobber_enemy_set_state(s, 6);
                }
            } else {
                lobber_enemy_set_state(s, 0xE);
            }
        }
        break;
    case 9:
        lobber_enemy_approach(s, 5.0f);
        if (p->s144 != 1) {
            p->i188 &= ~0x10;
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state(s, 5);
        } else if (!enemy_l03_group_token_take(p->p250, s)) {
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state(s, 0xE);
        } else if (dist2_xy(&s->x, &p->f130) < 64.0f) {
            if (p->s26A == -1) {
                p->s26A = enemy_group_attack_order_next(s);
            }
            if (challenge_enemy_may_attack(s)) {
                lobber_enemy_set_state(s, 0xA);
            }
        } else {
            p->i188 &= ~0x10;
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state(s, 5);
        }
        break;
    case 10: {
        u8 *v8 = p->a2F0;
        lobber_enemy_approach(s, 5.0f);
        r = moby_state_entered(s);
        lobber_enemy_aim_landing(s, v8, 0, r & 0xFF);
        draw_callback2_add(lobber_enemy_draw_marker_us, s);
        if (func_003883C8(p->a310)) {
            lobber_enemy_set_state(s, 0xB);
        }
        break;
    }
    case 11:
        lobber_enemy_approach(s, 5.0f);
        if (anim_frame_reached_us(s, 15.0f) && p->p300 != 0) {
            u8 *v9 = p->a2F0;
            s32 t9;
            lobber_enemy_aim_landing(s, v9, buf, 0);
            f20 = p->b44;
            t9 = challenge_enemy_damage_flags(s);
            r = challenge_enemy_damage_type(s, 2);
            lobbed_bomb_spawn_us(buf, v9, 0.10000000894069672f, f20, s, t9, r);
        } else {
            if (moby_anim_frame_number(s) < 15.0f) {
                lobber_enemy_aim_landing(s, p->a2F0, 0, 0);
                draw_callback2_add(lobber_enemy_draw_marker_us, s);
            }
        }
        if (s->b60 & 2) {
            func_L03_0032D348_0039EDE8(s);
            lobber_enemy_set_state(s, 0xC);
        }
        break;
    case 12:
        lobber_enemy_approach(s, 5.0f);
        switch (s->bBC) {
        case 0:
            break;
        case 1:
            lobber_enemy_set_state(s, 0xD);
            break;
        case 2:
        case -1:
            lobber_enemy_set_state(s, 5);
            break;
        }
        break;
    case 13:
        if (s->b60 & 2) {
            lobber_enemy_set_state(s, 5);
        }
        break;
    case 14:
        lobber_enemy_approach(s, 8.0f);
        if (p->s144 != 1) {
            p->i188 &= ~0x10;
            lobber_enemy_set_state(s, 5);
        } else if (enemy_l03_group_token_take(p->p250, s)) {
            p->i188 &= ~0x10;
            lobber_enemy_set_state(s, 6);
        }
        break;
    case 1:
        break;
    }
    joint_layer_target_scale_by_flag_us(s, p->a270, 1, 1, 1.5f);
}
/* localdecomp:end func_L03_0039EDE8 */
