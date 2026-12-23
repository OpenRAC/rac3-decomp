#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004BB918 */
#include "vu0.h"
typedef union {
    u8 b[0x2A00];
    s16 h[0x1500];
    s32 i[0xA80];
    f32 f[0xA80];
    u8 *ptr[0xA80];
} VidcomicHitHeroWords;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 *attacker;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 amount;
    u32 flags30;
    u8 pad34[4];
    u8 *moby;
    u8 pad3C[4];
} VidcomicHitRecord;
extern VidcomicHitHeroWords hero;
extern s32 game_mode_current;
__asm__(".extern D_L30_001D6694, 16");
extern VidcomicHitRecord damage_queue_entries[];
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
extern void *damage_queue_get(void *, u32, s32);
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
    VidcomicHitRecord *record;
    u8 *other;
    s32 flagged_push;
    s32 armor;
    s32 snd;

    if (hero.i[0x25CC / 4] == 0x14 || hero.i[0x25CC / 4] == 7) {
        return 0;
    }
    if (hero.i[0x25C4 / 4] == 0x74) {
        return 0;
    }
    if (hero.i[0x25C4 / 4] == 0x31 || hero.h[0x1DC / 2] != 0 || game_mode_current != 0) {
        return 0;
    }
    hero.ptr[0x2808 / 4] = 0;
    if (hero.ptr[0x25C0 / 4][0xA8] == 0xFF) {
        return 0;
    }
    record = &damage_queue_entries[hero.ptr[0x25C0 / 4][0xA8]];
    if (record->moby != hero.ptr[0x25C0 / 4]) {
        return 0;
    }
    if (!(record->flags & 9)) {
        return 0;
    }
    if (hero.i[0x234 / 4] != 0) {
        return 0;
    }
    if (record->amount != 0.0f && challenge_mode_active() != 0 && hero.b[0x25E4] != 5) {
        player_bolts[0x5A] = 0;
        player_bolts[0x5B] = 0;
    }
    if (shield_charger_points_get() != 0.0f && hero.b[0x25E4] == 0 && !(record->flags & 0x20000000)) {
        record->amount = shield_charger_absorb(record->amount);
        if (record->amount == 0.0f) {
            return 0;
        }
    }
    if ((record->flags & 0x20000000) && hero.b[0x25E4] == 0) {
        armor = armor_worn[0];
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        record->amount = record->amount / hero_armor_damage_factor(armor);
    }
    hero.ptr[0x2808 / 4] = record->attacker;
    if (hero.i[0x25CC / 4] == 0xF) {
        hero.ptr[0x664 / 4] = (u8 *)record;
        hero.h[0x62E / 2] = 1;
        return 0;
    }
    if (hero.b[0x25E4] == 5 && hero.i[0x25CC / 4] == 6 && !(record->flags & 0x30000) &&
        hero.i[0x1B8 / 4] < 0x11) {
        return 0;
    }
    if (react != 0) {
        hero_sounds_stop();
        flagged_push = 0;
        if (record->flags30 & 1) {
            knockback = record->pos;
            if (record->pos.w == 5627.925f) {
                flagged_push = 1;
            }
        } else if (record->attacker != 0) {
            vec_sub_ba(&knockback, &hero_position, record->attacker + 0x10);
        } else {
            hero_point_local((s32)&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (hero.b[0x25E4]) {
        case 0:
            other = hero.ptr[0x2808 / 4];
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 ||
                           *(s16 *)(other + 0xAA) == 0x1C5F)) {
                hero_change_state_vidcomic(0x82, 1);
                return 1;
            }
            if ((hero.i[0x25C4 / 4] == 1 || hero.i[0x25C4 / 4] == 0x1D ||
                 hero.i[0x16B0 / 4] == 2) && !(record->flags & 8)) {
                other = damage_queue_get(hero.ptr[0x25C0 / 4], 1, 0);
                if (other != 0) {
                    hero_damage(*(f32 *)(other + 0x2C));
                }
                if (hero.i[0x2850 / 4] == 0) {
                    hero_change_state_vidcomic(0x16, 1);
                } else {
                    rumble_start_id(0x12, 0);
                }
                hero.h[0x1DC / 2] = 0x40;
                if (hero.h[0x21C / 2] == 0) {
                    hero.h[0x21C / 2] = 0xF;
                }
                hero_play_sound(0x14, 0);
                return 0;
            }
            if (hero.i[0x25CC / 4] == 0x12) {
                hero_change_state_vidcomic(0x77, 1);
            } else if (hero.i[0x25CC / 4] == 0x11) {
                hero_change_state_vidcomic(0x78, 1);
            } else if (record->flags & 8) {
                hero_change_state_vidcomic(0x91, 1);
            } else {
                hero_change_state_vidcomic(0x16, 1);
            }
            if (hero.i[0x25C4 / 4] == 0x91) {
                qzero(&knockback);
            } else {
                hero_adjust_knockback((s32)&knockback, flagged_push, hero.b[0x1479] ? 0.0f : 0.06600001f, 0.034f);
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
                other = damage_queue_get(hero.ptr[0x25C0 / 4], 0x100001, 0);
                if (other != 0) {
                    hero_damage(*(f32 *)(other + 0x2C));
                } else {
                    hero_damage(1);
                }
                hero.h[0x1DC / 2] = 100;
                if (hero.i[0x2850 / 4] > 0) {
                    hero_change_state_vidcomic(0xAC, 1);
                } else {
                    hero_change_state_vidcomic(0x9F, 0);
                    hero_anim_set(0x28, 0x46, 6.0f);
                }
            } else {
                hero.h[0x1DC / 2] = 100;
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
        if (hero.h[0x1DC / 2] != 0) {
            return 1;
        }
        other = damage_queue_get(hero.ptr[0x25C0 / 4], 1, 0);
        if (other != 0) {
            hero_damage(*(f32 *)(other + 0x2C));
        } else {
            hero_damage(1);
        }
        hero.h[0x1DC / 2] = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L30_004BB918 */
