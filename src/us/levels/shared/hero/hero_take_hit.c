#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004ED8A8 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"

/* localdecomp:start func_L01_004E9AD8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 blocked;
    u8 pad238[0x3F6];
    s16 f62E;
    u8 pad630[0x34];
    u8 *f664;
    u8 pad668[0xE11];
    u8 grounded;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *target;
    s32 mode;
    s32 pad25C8;
    s32 state;
    u8 pad25D0[0x14];
    u8 form;
    u8 pad25E5[0x223];
    u8 *interacted;
    u8 pad280C[0x44];
    s32 active;
} HeroHitState;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *target;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    s32 pad34;
    u8 *owner;
    s32 pad3C;
} HeroHitContact;

extern HeroHitState hero_us;
extern s32 game_mode_current_us;
extern HeroHitContact D_L01_001EED00[];
extern u8 player_bolts_us[];
extern s16 armor_worn_us __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
extern f32 func_L01_004C5828_004E9AD8(void);
extern f32 shield_charger_absorb_us(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void hero_change_state_us(s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void hero_damage_us(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);

s32 hero_take_hit_us(s32 apply) {
    HeroHitContact *c;
    vu0_v4 move;
    u8 *other;
    s32 n;
    s32 hit;
    f32 rate;

    if (hero_us.state == 20 || hero_us.state == 7) {
        return 0;
    }
    if (hero_us.mode == 0x74) {
        return 0;
    }
    if (hero_us.mode == 0x31) {
        return 0;
    }
    if (hero_us.timer != 0) {
        return 0;
    }
    if (game_mode_current_us != 0) {
        return 0;
    }
    hero_us.interacted = 0;
    if (hero_us.target[0xA8] == 0xFF) {
        return 0;
    }
    c = &D_L01_001EED00[hero_us.target[0xA8]];
    if (c->owner != hero_us.target) {
        return 0;
    }
    if (!(c->flags & 9)) {
        return 0;
    }
    if (hero_us.blocked != 0) {
        return 0;
    }
    if (c->amount != 0.0f && challenge_mode_active() != 0 && hero_us.form != 5) {
        player_bolts_us[0x5A] = 0;
        player_bolts_us[0x5B] = 0;
    }
    if (func_L01_004C5828_004E9AD8() != 0.0f && hero_us.form == 0 && !(c->flags & 0x20000000)) {
        c->amount = shield_charger_absorb_us(c->amount);
        if (c->amount == 0.0f) {
            return 0;
        }
    }
    if ((c->flags & 0x20000000) && hero_us.form == 0) {
        n = armor_worn_us;
        if (n > 4) {
            n = 4;
        }
        if (n < 0) {
            n = 0;
        }
        c->amount /= hero_armor_damage_factor(n);
    }
    hero_us.interacted = c->target;
    if (hero_us.state == 15) {
        hero_us.f664 = (u8 *)c;
        hero_us.f62E = 1;
        return 0;
    }
    if (apply) {
        hero_sounds_stop();
        hit = 0;
        if (c->flags30 & 1) {
            move = c->direction;
            if (c->direction.w == 5627.9248046875f) {
                hit = 1;
            }
        } else if (c->target) {
            vec_sub_ba(&move, &hero_us.pos, c->target + 0x10);
        } else {
            hero_point_local(&move, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero_us.form) {
        case 0:
            other = hero_us.interacted;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                hero_change_state_us(0x82, 1);
                return 1;
            }
            if ((hero_us.mode == 1 || hero_us.mode == 0x1D || hero_us.camera == 2) && !(c->flags & 8)) {
                other = damage_queue_get(hero_us.target, 1, 0);
                if (other) {
                    hero_damage_us(*(f32 *)(other + 0x2C));
                }
                if (hero_us.active == 0) {
                    hero_change_state_us(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero_us.timer = 0x4D;
                if (hero_us.timer2 == 0) {
                    hero_us.timer2 = 18;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero_us.state == 18) {
                hero_change_state_us(0x77, 1);
            } else if (hero_us.state == 17) {
                hero_change_state_us(0x78, 1);
            } else if (c->flags & 8) {
                hero_change_state_us(0x91, 1);
            } else {
                hero_change_state_us(0x16, 1);
            }
            if (hero_us.mode == 0x91) {
                qzero(&move);
            } else {
                rate = 0.0550000034f;
                if (hero_us.grounded) {
                    rate = 0.0f;
                }
                hero_adjust_knockback(&move, hit, rate, 0.0283333361f);
                if (hit && c->kind == 4) {
                    hero_scale_up_component(&move, &move, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_us(0x42, 1);
            hero_adjust_knockback(&move, hit, 0.0500000045f, 0.0500000045f);
            break;
        case 3:
            hero_change_state_us(0x55, 1);
            hero_adjust_knockback(&move, hit, 0.0833333358f, 0.0400000028f);
            break;
        }
        vec_add_ba(&hero_us.vel, &hero_us.vel, &move);
        vec_add_ba(&hero_us.vel2, &hero_us.vel2, &move);
    } else if (hero_us.timer == 0) {
        other = damage_queue_get(hero_us.target, 1, 0);
        if (other) {
            hero_damage_us(*(f32 *)(other + 0x2C));
        } else {
            hero_damage_us(1);
        }
        hero_us.timer = 0x4D;
    }
    return 1;
}
/* localdecomp:end func_L01_004E9AD8 */
