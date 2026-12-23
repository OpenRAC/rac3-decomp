#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vu0.h"


typedef struct {
    u8 pad_0[0x80];
    Vec4f pos;
    u8 pad_90[0x60];
    Vec4f intended_vel;
    u8 pad_100[0x10];
    Vec4f vel;
    u8 pad_120[0xBC];
    s16 timer_1fc;
    u8 pad_1DE[0x3E];
    s16 x21C;
    u8 pad_21E[0x16];
    s32 giant_clank;
    u8 pad_238[0x3F6];
    s16 x62E;
    u8 pad_630[0x34];
    struct MobyHit *x664;
    u8 pad_668[0xE11];
    u8 walk_slow_flag;
    u8 pad_147A[0x236];
    s32 camera_mode;
    u8 pad_16B4[0x3D0];
    s32 x1A84;
    u8 pad_1A88[0xB38];
    struct Moby *body_moby;
    s32 state;
    u8 pad_25C8[0x4];
    s32 state_type;
    u8 pad_25D0[0x14];
    u8 body_kind;
    u8 pad_25E5[0x223];
    struct Moby *x2808;
    u8 pad_280C[0x44];
    s32 health;
} HeroHitViewHolostar;
extern HeroHitViewHolostar hero;

extern s32 game_mode_current_splitters;
extern struct MobyHit moby_hit_records[];
extern u8 player_bolts[];
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern s32 hero_change_state_holostar_clank(s32, s32);
extern void *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);
extern void charge_shot_cancel(s32);
extern void vec_scale(void *, void *, f32);

/* localdecomp:start func_L23_004CFA98 */
/* Processes a hit on the hero moby: scales and applies the damage, picks a hurt state for the
   body being controlled and adds knockback. With `arg` zero it only takes the damage. Returns 1
   when the hit was handled, 0 when there was none or it was handled another way. */
s32 hero_handle_hit(s32 arg) {
    vu0_v4 knockback;
    struct MobyHit *hit;
    struct Moby *attacker;
    struct MobyHit *queued_hit;
    s32 n;
    s32 full_momentum;
    s32 oclass;
    f32 reduced_damage;

    if (hero.state_type == 0x14 || hero.state_type == 7) {
        return 0;
    }
    if (hero.state == 0x74) {
        return 0;
    }
    if (hero.state == 0x31) {
        return 0;
    }
    if (hero.timer_1fc != 0) {
        return 0;
    }
    if (game_mode_current_splitters != 0) {
        return 0;
    }
    hero.x2808 = 0;
    if (hero.body_moby->hit == 0xFF) {
        return 0;
    }
    hit = &moby_hit_records[hero.body_moby->hit];
    if (hit->victim != hero.body_moby) {
        return 0;
    }
    if (hero.body_kind == 2) {
        if (!(hit->flags & 2)) {
            return 0;
        }
    } else if (!(hit->flags & 9)) {
        return 0;
    }
    if (hero.giant_clank != 0) {
        return 0;
    }
    if (hit->damage != 0.0f && challenge_mode_active() != 0 && hero.body_kind != 5) {
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.body_kind == 0 && !(hit->flags & 0x20000000)) {
        reduced_damage = shield_charger_absorb(hit->damage);
        hit->damage = reduced_damage;
        if (reduced_damage == 0.0f) {
            return 0;
        }
    }
    if ((hit->flags & 0x20000000) && hero.body_kind == 0) {
        {
            s32 k = *(s16 *)(player_bolts + 0x40);
            if (k >= 5) {
                k = 4;
            }
            if (k < 0) {
                k = 0;
            }
            hit->damage = hit->damage / hero_armor_damage_factor(k);
        }
    }
    hero.x2808 = hit->attacker;
    if (hero.state_type == 0xF) {
        hero.x664 = hit;
        hero.x62E = 1;
        return 0;
    }
    if (hero.body_kind == 2) {
        s32 hp = hero.x1A84 - (s32)hit->damage;
        hero.x1A84 = hp;
        if (hp < 0) {
            hero.x1A84 = 0;
        }
    }
    if (arg != 0) {
    hero_sounds_stop();
    full_momentum = 0;
    if (hit->pushed & 1) {
        knockback = *(vu0_v4 *)&hit->momentum;
        if (hit->momentum.w == 5627.9248f) {
            full_momentum = 1;
        }
    } else if (hit->attacker != 0) {
        vec_sub_ba(&knockback, &hero.pos, &hit->attacker->position);
    } else {
        hero_point_local(&knockback, 0, -1.0f, 0.0f, 0.0f);
    }
    switch (hero.body_kind) {
    case 0:
        attacker = hero.x2808;
        if (attacker != 0) {
            oclass = attacker->oclass;
            if (oclass == 0x4EB || oclass == 0x558 || oclass == 0x1C5F) {
                hero_change_state_holostar_clank(0x82, 1);
                return 1;
            }
        }
        if ((hero.state == 1 || hero.state == 0x1D ||
             hero.camera_mode == 2) && !(hit->flags & 8)) {
            queued_hit = damage_queue_get(hero.body_moby, 1, 0);
            if (queued_hit != 0) {
                hero_damage((s32)queued_hit->damage);
            }
            if (hero.health == 0) {
                hero_change_state_holostar_clank(0x16, 1);
            } else {
                rumble_start_id(0x12, 0);
            }
            hero.timer_1fc = 0x40;
            if (hero.x21C == 0) {
                hero.x21C = 0xF;
            }
            hero_play_sound(0x14, 0);
            return 0;
        }
        if (hero.state_type == 0x12) {
            hero_change_state_holostar_clank(0x77, 1);
        } else if (hero.state_type == 0x11) {
            hero_change_state_holostar_clank(0x78, 1);
        } else if (hit->flags & 8) {
            hero_change_state_holostar_clank(0x91, 1);
        } else {
            hero_change_state_holostar_clank(0x16, 1);
        }
        if (hero.state == 0x91) {
            qzero(&knockback);
            break;
        }
        hero_adjust_knockback(&knockback, full_momentum, hero.walk_slow_flag ? 0.0f : 0.0660000071f, 0.034f);
        if (full_momentum != 0 && hit->unk_28 == 4) {
            hero_scale_up_component(&knockback, &knockback, 2.0f);
        }
        break;
    case 1:
        hero_change_state_holostar_clank(0x42, 1);
        hero_adjust_knockback(&knockback, full_momentum, 0.0600000024f, 0.0600000024f);
        break;
    case 2:
        if ((hit->flags & 4) || hero.x1A84 <= 0) {
            hero_change_state_holostar_clank(0x5D, 1);
            charge_shot_cancel((s32)hero.body_moby);
            vec_scale(&knockback, &knockback, 0.114000008f);
        } else {
            qzero(&knockback);
        }
        break;
    case 3:
        hero_change_state_holostar_clank(0x55, 1);
        hero_adjust_knockback(&knockback, full_momentum, 0.100000009f, 0.0480000041f);
        break;
    }
    vec_add_ba(&hero.intended_vel, &hero.intended_vel, &knockback);
    vec_add_ba(&hero.vel, &hero.vel, &knockback);
    } else if (hero.timer_1fc == 0) {
        queued_hit = damage_queue_get(hero.body_moby, 1, 0);
        if (queued_hit != 0) {
            hero_damage((s32)queued_hit->damage);
        } else {
            hero_damage(1);
        }
        hero.timer_1fc = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L23_004CFA98 */
