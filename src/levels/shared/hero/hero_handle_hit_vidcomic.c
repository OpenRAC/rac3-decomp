#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L30_004BB918 */
#include "vu0.h"
extern struct Hero hero;
extern s32 game_mode_current;
__asm__(".extern D_L30_001D6694, 16");
extern struct DamageQueueEntries damage_queue_entries[];
extern u8 player_bolts[];
extern s16 armor_worn[];
extern vu0_v4 hero_position;
extern vu0_v4 hero_intended_velocity[];
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(s32, s32, f32, f32, f32);
extern s32 hero_change_state_vidcomic(s32, s32);
extern struct Moby *damage_queue_get(void *, u32, s32);
extern void hero_damage(int);
extern s32 rumble_start_id(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_adjust_knockback(s32, s32, f32, f32);
extern void hero_scale_up_component(s32, s32, f32);
extern void hero_anim_set(s32, s32, f32);

/* Handles a hit queued on the hero's body: lets shields and armor reduce it, then, when react is
   set, changes state and knocks him back by body kind, otherwise only starts the invulnerability
   timer. Returns 1 when the hit is taken, 0 when there is none or it is ignored. */
s32 hero_handle_hit_vidcomic(s32 react) {
    vu0_v4 knockback;
    struct DamageQueueEntries *record;
    struct Moby *other;
    s32 flagged_push;
    s32 armor;
    s32 snd;

    if (hero.state_type == 0x14 || hero.state_type == 7) {
        return 0;
    }
    if (hero.state == 0x74) {
        return 0;
    }
    if (hero.state == 0x31 || hero.invulnerable_frames != 0 || game_mode_current != 0) {
        return 0;
    }
    hero.attacker = 0;
    if (hero.body_moby->hit == 0xFF) {
        return 0;
    }
    record = &damage_queue_entries[hero.body_moby->hit];
    if (record->owner != hero.body_moby) {
        return 0;
    }
    if (!(record->flags & 9)) {
        return 0;
    }
    if (hero.giant_clank != 0) {
        return 0;
    }
    if (record->amount != 0.0f && challenge_mode_active() != 0 && hero.body_kind != 5) {
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.body_kind == 0 && !(record->flags & 0x20000000)) {
        record->amount = shield_charger_absorb(record->amount);
        if (record->amount == 0.0f) {
            return 0;
        }
    }
    if ((record->flags & 0x20000000) && hero.body_kind == 0) {
        armor = armor_worn[0];
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        record->amount = record->amount / hero_armor_damage_factor(armor);
    }
    hero.attacker = record->target;
    if (hero.state_type == 0xF) {
        hero.pending_hit = record;
        hero.grind_hit = 1;
        return 0;
    }
    if (hero.body_kind == 5 && hero.state_type == 6 && !(record->flags & 0x30000) &&
        hero.state_timer < 0x11) {
        return 0;
    }
    if (react != 0) {
        hero_sounds_stop();
        flagged_push = 0;
        if (record->flags30 & 1) {
            knockback = record->direction;
            if (record->direction.w == 5627.925f) {
                flagged_push = 1;
            }
        } else if (record->target != 0) {
            vec_sub_ba(&knockback, &hero_position, (u8 *)record->target + 0x10);
        } else {
            hero_point_local((s32)&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero.body_kind) {
        case 0:
            other = hero.attacker;
            if (other != 0 && (other->oclass == 0x4EB || other->oclass == 0x558 ||
                           other->oclass == 0x1C5F)) {
                hero_change_state_vidcomic(0x82, 1);
                return 1;
            }
            if ((hero.state == 1 || hero.state == 0x1D ||
                 hero.look_cam_mode == 2) && !(record->flags & 8)) {
                other = damage_queue_get(hero.body_moby, 1, 0);
                if (other != 0) {
                    hero_damage(((struct MobyHit *)other)->damage);
                }
                if (hero.health == 0) {
                    hero_change_state_vidcomic(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero.invulnerable_frames = 0x40;
                if (hero.unk_21C == 0) {
                    hero.unk_21C = 0xF;
                }
                hero_play_sound(0x14, 0);
                return 0;
            }
            if (hero.state_type == 0x12) {
                hero_change_state_vidcomic(0x77, 1);
            } else if (hero.state_type == 0x11) {
                hero_change_state_vidcomic(0x78, 1);
            } else if (record->flags & 8) {
                hero_change_state_vidcomic(0x91, 1);
            } else {
                hero_change_state_vidcomic(0x16, 1);
            }
            if (hero.state == 0x91) {
                qzero(&knockback);
            } else {
                hero_adjust_knockback((s32)&knockback, flagged_push, hero.walk_slow_flag ? 0.0f : 0.06600001f, 0.034f);
                if (flagged_push && record->kind == 4) {
                    hero_scale_up_component((s32)&knockback, (s32)&knockback, 2.0f);
                }
            }
            break;
        case 1:
            hero_change_state_vidcomic(0x42, 1);
            hero_adjust_knockback((s32)&knockback, flagged_push, 0.060000002f, 0.060000002f);
            break;
        case 5:
            if (record->flags & 0x100000) {
                other = damage_queue_get(hero.body_moby, 0x100001, 0);
                if (other != 0) {
                    hero_damage(((struct MobyHit *)other)->damage);
                } else {
                    hero_damage(1);
                }
                hero.invulnerable_frames = 100;
                if (hero.health > 0) {
                    hero_change_state_vidcomic(0xAC, 1);
                } else {
                    hero_change_state_vidcomic(0x9F, 0);
                    hero_anim_set(0x28, 0x46, 6.0f);
                }
            } else {
                hero.invulnerable_frames = 100;
                hero_change_state_vidcomic(0x9E, 1);
                hero_adjust_knockback((s32)&knockback, flagged_push, 0.040000003f, 0.020000001f);
            }
            rumble_start_id(0x12, 0);
            break;
        case 3:
            hero_change_state_vidcomic(0x55, 1);
            hero_adjust_knockback((s32)&knockback, flagged_push, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ab(&hero_intended_velocity[0], &hero_intended_velocity[0], &knockback);
        vec_add_ab(&hero_intended_velocity[2], &hero_intended_velocity[2], &knockback);
    } else {
        if (hero.invulnerable_frames != 0) {
            return 1;
        }
        other = damage_queue_get(hero.body_moby, 1, 0);
        if (other != 0) {
            hero_damage(((struct MobyHit *)other)->damage);
        } else {
            hero_damage(1);
        }
        hero.invulnerable_frames = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L30_004BB918 */
