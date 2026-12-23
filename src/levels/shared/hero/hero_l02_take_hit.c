#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004C2ED8 */
/* from rac2-decomp's func_L03_002B8708 */
/* log:
 * v1: rewrite from retail (j-form VU0, no in-body externs): 294 diff (default as: .lit4 constants)
 * v2: --as ps2as, switch (form), sb 0x5A/0x5B order: 55 diff
 * v4: one shared return 1 at the end (if (apply) ... else if (!timer)): VU tail lines up
 * v5: two vec_add_ba (hero.F0 += move, hero.110 += move; CSE'd lqc2 + spill as retail)
 * v6: `other` local for the 0x4EB/0x558/0x1C5F test (rac2's form): 20 diff, early returns only
 * v7: state tests in one if, 0x74 and 0x31 separate: 2 diff; plain small `game_mode_current`: MATCH
 *     with divs row [1], --flags=-mvu0-use-vf0-vf2 --as ps2as (levels 02 and 09)
 */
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
    u8 pad238[0x1241];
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
} HeroDamageState;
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
} HeroQueuedDamage;

extern HeroDamageState hero;
extern vu0_v4 hero_intended_velocity[];
extern s32 game_mode_current;
extern HeroQueuedDamage damage_queue_entries[];
extern u8 player_bolts[];
extern s16 armor_worn __attribute__((section(".data")));
extern s32 challenge_mode_active(void);
extern f32 shield_charger_points_get(void);
extern f32 shield_charger_absorb(f32);
extern f32 hero_armor_damage_factor(s32);
extern void hero_sounds_stop(void);
extern void hero_point_local(void *, s32, f32, f32, f32);
extern void hero_change_state_florana(s32, s32);
extern u8 *damage_queue_get(void *, s32, s32);
extern void hero_damage(s32);
extern void rumble_start_id(s32, s32);
extern void hero_play_sound(s32, s32);
extern void hero_adjust_knockback(void *, s32, f32, f32);
extern void hero_scale_up_component(void *, void *, f32);

/* Handles a hit queued on the hero: returns 0 if he cannot be hurt now or nothing hits. Scales
   the damage by shield or armor; with apply set, picks the reaction state and adds the knockback
   to his velocity, else only takes the health. */
s32 hero_l02_take_hit(s32 apply) {
    HeroQueuedDamage *contact;
    vu0_v4 knockback;
    u8 *other;
    s32 armor;
    s32 marked_push;
    f32 lift;

    if (hero.state == 20 || hero.state == 7) {
        return 0;
    }
    if (hero.mode == 0x74) {
        return 0;
    }
    if (hero.mode == 0x31) {
        return 0;
    }
    if (hero.timer != 0) {
        return 0;
    }
    if (game_mode_current != 0) {
        return 0;
    }
    hero.interacted = 0;
    if (hero.target[0xA8] == 0xFF) {
        return 0;
    }
    contact = &damage_queue_entries[hero.target[0xA8]];
    if (contact->owner != hero.target) {
        return 0;
    }
    if (!(contact->flags & 9)) {
        return 0;
    }
    if (hero.blocked != 0) {
        return 0;
    }
    if (contact->amount != 0.0f && challenge_mode_active() != 0 && hero.form != 5) {
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.form == 0 && !(contact->flags & 0x20000000)) {
        contact->amount = shield_charger_absorb(contact->amount);
        if (contact->amount == 0.0f) {
            return 0;
        }
    }
    if ((contact->flags & 0x20000000) && hero.form == 0) {
        armor = armor_worn;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        contact->amount /= hero_armor_damage_factor(armor);
    }
    hero.interacted = contact->target;
    if (apply) {
        hero_sounds_stop();
        marked_push = 0;
        if (contact->flags30 & 1) {
            knockback = contact->direction;
            if (contact->direction.w == 5627.9248046875f) {
                marked_push = 1;
            }
        } else if (contact->target) {
            vec_sub_ba(&knockback, &hero.pos, contact->target + 0x10);
        } else {
            hero_point_local(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero.form) {
        case 0:
            other = hero.interacted;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                hero_change_state_florana(0x82, 1);
                return 1;
            }
            if ((hero.mode == 1 || hero.mode == 0x1D || hero.camera == 2) && !(contact->flags & 8)) {
                other = damage_queue_get(hero.target, 1, 0);
                if (other) {
                    hero_damage(*(f32 *)(other + 0x2C));
                }
                if (hero.active == 0) {
                    hero_change_state_florana(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero.timer = 0x40;
                if (hero.timer2 == 0) {
                    hero.timer2 = 15;
                }
                hero_play_sound(20, 0);
                return 0;
            }
            if (hero.state == 18) {
                hero_change_state_florana(0x77, 1);
            } else if (hero.state == 17) {
                hero_change_state_florana(0x78, 1);
            } else if (contact->flags & 8) {
                hero_change_state_florana(0x91, 1);
            } else {
                hero_change_state_florana(0x16, 1);
            }
            if (hero.mode == 0x91) {
                qzero(&knockback);
            } else {
                lift = 0.066000007f;
                if (hero.grounded) {
                    lift = 0.0f;
                }
                hero_adjust_knockback(&knockback, marked_push, lift, 0.034000002f);
                if (marked_push && contact->kind == 4) {
                    hero_scale_up_component(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 3:
            hero_change_state_florana(0x55, 1);
            hero_adjust_knockback(&knockback, marked_push, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&hero.vel, &hero.vel, &knockback);
        vec_add_ba(&hero.vel2, &hero.vel2, &knockback);
    } else if (hero.timer == 0) {
        other = damage_queue_get(hero.target, 1, 0);
        if (other) {
            hero_damage(*(f32 *)(other + 0x2C));
        } else {
            hero_damage(1);
        }
        hero.timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L02_004C2ED8 */
