#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_004E1D60 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 hurt_repeat_timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 inferno_timer;
    u8 pad238[0x3F6];
    s16 grind_hit_pending;
    u8 pad630[0x34];
    u8 *grind_hit;
    u8 pad668[0xE11];
    u8 on_material_2;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *body_moby;
    s32 move_state;
    s32 pad25C8;
    s32 state_type;
    u8 pad25D0[0x14];
    u8 body_kind;
    u8 pad25E5[0x223];
    u8 *attacker;
    u8 pad280C[0x44];
    s32 health;
} HeroDamageState;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *attacker;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 damage;
    u32 flags30;
    s32 pad34;
    u8 *victim;
    s32 pad3C;
} HeroQueuedDamage;

extern HeroDamageState hero;
extern vu0_v4 hero_intended_velocity[];
extern s32 game_mode_thran;
extern HeroQueuedDamage damage_queue_entries[];
extern u8 player_bolts[];
extern s16 armor_worn __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void hero_change_state_thran(s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);

/* Handles a pending hit on the hero. With react nonzero it changes his state to suit the hit and
   his body and adds knockback to his velocity; with react zero it only takes the damage. Returns
   0 when he ignores the hit, only records it (state type 15) or shrugs it off with a rumble,
   otherwise 1. */
s32 hero_handle_hit_thran(s32 react) {
    HeroQueuedDamage *hit_record;
    vu0_v4 knockback;
    u8 *other;
    s32 armor;
    s32 from_direction;
    f32 speed;

    if (hero.state_type == 20 || hero.state_type == 7) {
        return 0;
    }
    if (hero.move_state == 0x74) {
        return 0;
    }
    if (hero.move_state == 0x31) {
        return 0;
    }
    if (hero.hurt_repeat_timer != 0) {
        return 0;
    }
    if (game_mode_thran != 0) {
        return 0;
    }
    hero.attacker = 0;
    if (hero.body_moby[0xA8] == 0xFF) {
        return 0;
    }
    hit_record = &damage_queue_entries[hero.body_moby[0xA8]];
    if (hit_record->victim != hero.body_moby) {
        return 0;
    }
    if (!(hit_record->flags & 9)) {
        return 0;
    }
    if (hero.inferno_timer != 0) {
        return 0;
    }
    if (hit_record->damage != 0.0f && challenge_mode_active() != 0 && hero.body_kind != 5) {
        /* Taking a hit in challenge mode resets the bolt multiplier and its kill count (body
           kind 5 excepted). */
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.body_kind == 0 && !(hit_record->flags & 0x20000000)) {
        hit_record->damage = shield_charger_absorb(hit_record->damage);
        if (hit_record->damage == 0.0f) {
            return 0;
        }
    }
    if ((hit_record->flags & 0x20000000) && hero.body_kind == 0) {
        armor = armor_worn;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        /* Divides by the armor's damage factor, probably to cancel the scaling hero_damage
           applies. */
        hit_record->damage /= hero_armor_damage_factor(armor);
    }
    hero.attacker = hit_record->attacker;
    if (hero.state_type == 15) {
        hero.grind_hit = (u8 *)hit_record;
        hero.grind_hit_pending = 1;
        return 0;
    }
    if (react) {
        hero_sounds_stop();
        from_direction = 0;
        if (hit_record->flags30 & 1) {
            knockback = hit_record->direction;
            if (hit_record->direction.w == 5627.9248046875f) {
                from_direction = 1;
            }
        } else if (hit_record->attacker) {
            vec_sub_ba(&knockback, &hero.pos, hit_record->attacker + 0x10);
        } else {
            hero_point_local(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero.body_kind) {
        case 0:
            other = hero.attacker;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                hero_change_state_thran(0x82, 1);
                return 1;
            }
            if ((hero.move_state == 1 || hero.move_state == 0x1D || hero.camera == 2) && !(hit_record->flags & 8)) {
                other = damage_queue_get(hero.body_moby, 1, 0);
                if (other) {
                    hero_damage(*(f32 *)(other + 0x2C));
                }
                if (hero.health == 0) {
                    hero_change_state_thran(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero.hurt_repeat_timer = 0x40;
                if (hero.timer2 == 0) {
                    hero.timer2 = 15;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hit_record->flags & 8) {
                hero_change_state_thran(0x91, 1);
            } else {
                hero_change_state_thran(0x16, 1);
            }
            if (hero.move_state == 0x91) {
                qzero(&knockback);
            } else {
                speed = 0.066000007f;
                if (hero.on_material_2) {
                    speed = 0.0f;
                }
                hero_adjust_knockback(&knockback, from_direction, speed, 0.034000002f);
                if (from_direction && hit_record->kind == 4) {
                    hero_scale_up_component(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_thran(0x42, 1);
            hero_adjust_knockback(&knockback, from_direction, 0.060000002f, 0.060000002f);
            break;
        case 3:
            hero_change_state_thran(0x55, 1);
            hero_adjust_knockback(&knockback, from_direction, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&hero.vel, &hero.vel, &knockback);
        vec_add_ba(&hero.vel2, &hero.vel2, &knockback);
    } else if (hero.hurt_repeat_timer == 0) {
        other = damage_queue_get(hero.body_moby, 1, 0);
        if (other) {
            hero_damage(*(f32 *)(other + 0x2C));
        } else {
            hero_damage(1);
        }
        hero.hurt_repeat_timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L19_004E1D60 */
