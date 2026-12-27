#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L04_004FCAF0 */
#include "vu0.h"

extern struct Hero hero;
extern s32 game_mode_current;
extern struct DamageQueueEntries damage_queue_entries[];
extern u8 player_bolts[];
extern s16 armor_worn __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void hero_change_state_marcadia(s32, s32);
extern struct Moby *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);

/* Handles a hit on the hero. Returns 0 when nothing should hurt him. With apply nonzero, reacts
   with a state change and knockback; otherwise deals the damage and starts the invulnerability
   timer. */
s32 hero_hit_check(s32 react) {
    struct DamageQueueEntries *contact;
    vu0_v4 knockback;
    struct Moby *source;
    s32 armor;
    s32 exact_direction;
    f32 rate;

    if (hero.state_type == 20 || hero.state_type == 7) {
        return 0;
    }
    if (hero.state == 0x74) {
        return 0;
    }
    if (hero.state == 0x31) {
        return 0;
    }
    if (hero.invulnerable_frames != 0) {
        return 0;
    }
    if (game_mode_current != 0) {
        return 0;
    }
    hero.attacker = 0;
    if (hero.body_moby->hit == 0xFF) {
        return 0;
    }
    contact = &damage_queue_entries[hero.body_moby->hit];
    if (contact->owner != hero.body_moby) {
        return 0;
    }
    if (!(contact->flags & 9)) {
        return 0;
    }
    if (hero.giant_clank != 0) {
        return 0;
    }
    if (contact->amount != 0.0f && challenge_mode_active() != 0 && hero.body_kind != 5) {
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.body_kind == 0 && !(contact->flags & 0x20000000)) {
        contact->amount = shield_charger_absorb(contact->amount);
        if (contact->amount == 0.0f) {
            return 0;
        }
    }
    if ((contact->flags & 0x20000000) && hero.body_kind == 0) {
        armor = armor_worn;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        contact->amount /= hero_armor_damage_factor(armor);
    }
    hero.attacker = contact->target;
    if (react) {
        hero_sounds_stop();
        exact_direction = 0;
        if (contact->flags30 & 1) {
            knockback = contact->direction;
            if (contact->direction.w == 5627.9248046875f) {
                exact_direction = 1;
            }
        } else if (contact->target) {
            vec_sub_ba(&knockback, &hero.pos, (u8 *)contact->target + 0x10);
        } else {
            hero_point_local(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero.body_kind) {
        case 0:
            source = hero.attacker;
            if (source != 0 && (source->oclass == 0x4EB || source->oclass == 0x558 || source->oclass == 0x1C5F)) {
                hero_change_state_marcadia(0x82, 1);
                return 1;
            }
            if ((hero.state == 1 || hero.state == 0x1D || hero.look_cam_mode == 2) && !(contact->flags & 8)) {
                source = damage_queue_get(hero.body_moby, 1, 0);
                if (source) {
                    hero_damage(((struct MobyHit *)source)->damage);
                }
                if (hero.health == 0) {
                    hero_change_state_marcadia(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero.invulnerable_frames = 0x40;
                if (hero.unk_21C == 0) {
                    hero.unk_21C = 15;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero.state_type == 18) {
                hero_change_state_marcadia(0x77, 1);
            } else if (hero.state_type == 17) {
                hero_change_state_marcadia(0x78, 1);
            } else if (contact->flags & 8) {
                hero_change_state_marcadia(0x91, 1);
            } else {
                hero_change_state_marcadia(0x16, 1);
            }
            if (hero.state == 0x91) {
                qzero(&knockback);
            } else {
                rate = 0.066000007f;
                if (hero.walk_slow_flag) {
                    rate = 0.0f;
                }
                hero_adjust_knockback(&knockback, exact_direction, rate, 0.034000002f);
                if (exact_direction && contact->kind == 4) {
                    hero_scale_up_component(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_marcadia(0x42, 1);
            hero_adjust_knockback(&knockback, exact_direction, 0.060000002f, 0.060000002f);
            break;
        case 3:
            hero_change_state_marcadia(0x55, 1);
            hero_adjust_knockback(&knockback, exact_direction, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&hero.intended_vel, &hero.intended_vel, &knockback);
        vec_add_ba(&hero.vel, &hero.vel, &knockback);
    } else if (hero.invulnerable_frames == 0) {
        source = damage_queue_get(hero.body_moby, 1, 0);
        if (source) {
            hero_damage(((struct MobyHit *)source)->damage);
        } else {
            hero_damage(1);
        }
        hero.invulnerable_frames = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L04_004FCAF0 */
