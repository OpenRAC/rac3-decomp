#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L01_004E9AD8 */
#include "vu0.h"

extern struct Hero hero_us;
extern s32 game_mode_current_us;
extern HeroQueuedDamage D_L01_001EED00[];
extern u8 player_bolts_us[];
extern s16 armor_worn_us __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
extern f32 func_L01_004C5828_004E9AD8(void);
extern f32 shield_charger_absorb_us(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local_us(void *, s32, f32, f32, f32);
extern void hero_change_state_us(s32, s32);
extern struct Moby *damage_queue_get(void *, s32, s32);
extern void hero_damage_us(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);

/* Handles a hit on the hero from the damage queue and returns 1 when it takes effect, else 0.
   With apply set it chooses the hurt state for his body kind and adds the knockback to his
   velocities; without it, it takes the damage and starts the invulnerability timer. Shield
   Charger points and armor reduce the damage first. */
s32 hero_take_hit_us(s32 apply) {
    HeroQueuedDamage *c;
    vu0_v4 move;
    struct Moby *other;
    s32 n;
    s32 hit;
    f32 rate;

    if (hero_us.state_type == 20 || hero_us.state_type == 7) {
        return 0;
    }
    if (hero_us.state == 0x74) {
        return 0;
    }
    if (hero_us.state == 0x31) {
        return 0;
    }
    if (hero_us.invulnerable_frames != 0) {
        return 0;
    }
    if (game_mode_current_us != 0) {
        return 0;
    }
    hero_us.attacker = 0;
    if (hero_us.body_moby->hit == 0xFF) {
        return 0;
    }
    c = &D_L01_001EED00[hero_us.body_moby->hit];
    if (c->owner != (u8 *)hero_us.body_moby) {
        return 0;
    }
    if (!(c->flags & 9)) {
        return 0;
    }
    if (hero_us.giant_clank != 0) {
        return 0;
    }
    if (c->amount != 0.0f && challenge_mode_active() != 0 && hero_us.body_kind != 5) {
        player_bolts_us[0x5A] = 0;
        player_bolts_us[0x5B] = 0;
    }
    if (func_L01_004C5828_004E9AD8() != 0.0f && hero_us.body_kind == 0 && !(c->flags & 0x20000000)) {
        c->amount = shield_charger_absorb_us(c->amount);
        if (c->amount == 0.0f) {
            return 0;
        }
    }
    if ((c->flags & 0x20000000) && hero_us.body_kind == 0) {
        n = armor_worn_us;
        if (n > 4) {
            n = 4;
        }
        if (n < 0) {
            n = 0;
        }
        c->amount /= hero_armor_damage_factor(n);
    }
    hero_us.attacker = c->target;
    if (hero_us.state_type == 15) {
        hero_us.pending_hit = c;
        hero_us.grind_hit = 1;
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
            hero_point_local_us(&move, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero_us.body_kind) {
        case 0:
            other = hero_us.attacker;
            if (other != 0 && (other->oclass == 0x4EB || other->oclass == 0x558 || other->oclass == 0x1C5F)) {
                hero_change_state_us(0x82, 1);
                return 1;
            }
            if ((hero_us.state == 1 || hero_us.state == 0x1D || hero_us.look_cam_mode == 2) && !(c->flags & 8)) {
                other = damage_queue_get(hero_us.body_moby, 1, 0);
                if (other) {
                    hero_damage_us(((struct MobyHit *)other)->damage);
                }
                if (hero_us.health == 0) {
                    hero_change_state_us(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero_us.invulnerable_frames = 0x4D;
                if (hero_us.unk_21C == 0) {
                    hero_us.unk_21C = 18;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero_us.state_type == 18) {
                hero_change_state_us(0x77, 1);
            } else if (hero_us.state_type == 17) {
                hero_change_state_us(0x78, 1);
            } else if (c->flags & 8) {
                hero_change_state_us(0x91, 1);
            } else {
                hero_change_state_us(0x16, 1);
            }
            if (hero_us.state == 0x91) {
                qzero(&move);
            } else {
                rate = 0.0550000034f;
                if (hero_us.walk_slow_flag) {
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
        vec_add_ba(&hero_us.intended_vel, &hero_us.intended_vel, &move);
        vec_add_ba(&hero_us.vel, &hero_us.vel, &move);
    } else if (hero_us.invulnerable_frames == 0) {
        other = damage_queue_get(hero_us.body_moby, 1, 0);
        if (other) {
            hero_damage_us(((struct MobyHit *)other)->damage);
        } else {
            hero_damage_us(1);
        }
        hero_us.invulnerable_frames = 0x4D;
    }
    return 1;
}
/* localdecomp:end func_L01_004E9AD8 */
