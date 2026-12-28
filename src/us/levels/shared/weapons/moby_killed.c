#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "version.h"
#include "structs/enemy.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/globals_enemies.h"
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
extern s32 challenge_mode_active(void);
extern struct PlayerBolts player_bolts_us[];
extern s32 challenge_current_index_us;
extern s32 challenge_kill_counts_us[];

/* localdecomp:start func_L01_004412D0 */

extern struct Hero hero_us;
extern u8 challenge_bolt_mult_us[];
extern struct StoryFlags story_flags_us;
extern u8 moby_kill_counts_us[];
extern u8 progress_flags_us[];
extern s32 item_xp_us[];
extern s32 level_current_us;
extern u8 kill_xp_pct_table_us[] __attribute__((section(".sdata")));
extern u8 kill_xp_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_us[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_flagged_us[] __attribute__((section(".sdata")));
extern s16 challenge_kill_xp_min_us;
extern s16 challenge_kill_xp_max_us;
extern f32 challenge_mode_bolt_scale_alt_us;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 free_moby_count_us;
extern u8 D_L01_001DFF00_004412D0[] __attribute__((section(".sdata")));
extern KillRewardMoby *D_L01_001E0280_004412D0[2];
extern s32 weapon_xp_damage_tallies_us[][0x9C];
extern struct CheckpointLiveRecord checkpoint_live_record_us;
extern struct CheckpointSavedRecord checkpoint_saved_record_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];

extern s32 moby_is_class_500_to_540_us(KillRewardMoby *);
extern struct DamageRecord *moby_damage_record_us(KillRewardMoby *);
extern void hud_health_show_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void bolts_drop_us(KillRewardMoby *, s32, s32, s32, f32, s32, s32);
extern s32 text_get_us(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void overlay_screen_set_size(s32, s32);
extern s32 func_0039BEC0_004412D0(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void moby_killed_us(KillRewardMoby *moby, s32 hit, s32 killer) {
    struct PlayerBolts *bank_p;
    s32 mult;
    u16 b6;
    s32 f400;
    s32 f100;
    s32 f1000;
    s32 hero;
    s32 bolts;
    s32 bank;
    s32 bank_cut;
    s32 flags;
    f32 xp;
    f32 hero_mult;
    s32 i;
    struct DamageRecord *rec;

    if (moby->uid < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        mult = (challenge_bolt_mult_us[0] + 1) << hero_us.bolt_mult_exp;
        moby_class_tally_add(moby, 0);
        challenge_mult_kill_us();
    } else if (moby_is_class_500_to_540_us(moby) != 0) {
        mult = (challenge_bolt_mult_us[0] + 1) << hero_us.bolt_mult_exp;
    }
    b6 = moby->b6;
    f100 = hit & 0x100;
    hero_mult = mult;
    hero = 1;
    f1000 = hit & 0x1000;
    f400 = hit & 0x400;
    while (hero >= 0 && moby != D_L01_001E0280_004412D0[hero]) {
        hero--;
    }
    if (b6 != 0 || challenge_current_index_us != -1) {
        if (hero_us.body_kind != 1 && hero_us.body_kind != 2) {
            bank = (player_bolts_us->banked_xp + 0x31) / 0x32;
            if (challenge_current_index_us != -1 && hero < 0 && moby_is_class_500_to_540_us(moby) == 0) {
                bolts = challenge_kill_bolts();
            } else {
                s32 b = moby_kill_counts_us[(moby->uid >> 1) + (level_current_us << 10)];
                if ((moby->uid & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, moby->b6, moby->uid);
                } else {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_us, moby->b6, moby->uid);
                }
            }
            bolts <<= hero_us.bolt_mult_exp;
            if (challenge_mode_active() != 0) {
                f32 fb = bolts;
                s32 v;
                if (level_current_us != 7 || story_flags_us.unk_7B == 0) {
                    v = fb * challenge_mode_bolt_scale_by_level_us[level_current_us];
                } else {
                    v = fb * challenge_mode_bolt_scale_alt_us;
                }
                bolts = v;
            }
            rec = moby_damage_record_us(moby);
            if (rec != 0 && rec->weapon != 0xFF &&
                (challenge_mode_active() != 0 || ((AmmoCrateGunAllowedView *)weapon_table_l01_us)[item_weapon_rows_us[rec->weapon]].unk_01 != 4)) {
                if (hero >= 0) {
                    s32 sum = 0;
                    for (i = 0; i < 0x9C; i++) {
                        sum += weapon_xp_damage_tallies_us[hero][i];
                    }
                    if (sum != 0) {
                        f32 share = (f32)(bolts + bank) * (1.0f / (f32)sum);
                        s32 j;
                        for (j = 0; j < 0x9C; j++) {
                            f32 v = share * (f32)weapon_xp_damage_tallies_us[hero][j];
                            if (v > 2147483648.0f) {
                                v = 2147483648.0f;
                            }
                            item_xp_us[j] += (s32)v;
                        }
                    }
                    D_L01_001E0280_004412D0[hero] = 0;
                } else {
                    item_xp_us[rec->weapon] += bolts + bank;
                }
            }
            bank_p = (struct PlayerBolts *)player_bolts_us;
            bank_p->banked_xp -= bank;
            if (challenge_mode_active() != 0 || bank_p->max_health < 100) {
                bank_p->unk_34 += bolts + bank;
            }
            hud_health_show_us(0x2D0);
        }
    }
    bank_cut = 0;
    if (f1000 == 0) {
        bank_cut = (player_bolts_us->unk_3C + 0x31) / 0x32;
        player_bolts_us->unk_3C -= bank_cut;
    }
    if (challenge_current_index_us != -1) {
        xp = rand_int_us(challenge_kill_xp_min_us, challenge_kill_xp_max_us);
        if (hero >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = moby_kill_counts_us[(moby->uid >> 1) + (level_current_us << 10)];
        if ((moby->uid & 1) ? (b >> 4) & 8 : b & 8) {
            xp = moby_bolt_pct(kill_xp_pct_table_flagged_us, moby->b4, moby->uid);
        } else {
            xp = moby_bolt_pct(kill_xp_pct_table_us, moby->b4, moby->uid);
        }
    }
    if (moby->uid >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (challenge_current_index_us != -1 && moby_is_class_500_to_540_us(moby) == 0) {
            challenge_kill_counts_us[challenge_current_index_us]++;
        }
        if (moby->uid & 1) {
            u8 *p = &moby_kill_counts_us[(moby->uid >> 1) + (level_current_us << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &moby_kill_counts_us[(moby->uid >> 1) + (level_current_us << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        checkpoint_live_record_us.arr[moby->uid] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(D_L01_001DFF00_004412D0[(u8)kind] & 0x80) && (progress_flags_us[(u8)kind + level_current_us * 16] & 0x80))) {
            checkpoint_saved_record_us.arr[moby->uid] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += bank_cut;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (hero_us.pickup_instant != 0 || (hit & 0x200)) {
        flags |= 2;
    }
    if (hero_us.state == 0x10 && vec_distance_us(&hero_us.pos.x, moby->pos) < 4.0f) {
        flags |= 2;
    }
    if (f400) {
        flags |= 0x10;
    }
    flags |= 8;
    if (free_moby_count_us < 100) {
        flags |= 2;
    }
    if (xp < 0.0f) {
        xp = 0.0f;
    }
    if (xp > 0.0f) {
        s32 spread = 0;
        if (xp >= 8.0f) {
            spread = xp * 0.25f;
        } else if (xp >= 2.0f) {
            spread = 1;
        }
        bolts_drop_us(moby, (s32)xp - spread, (s32)xp + spread, flags, 0.0f, -1, killer);
    }
    if (story_flags_us.unk_E4 == 0 && challenge_mode_active() != 0) {
        s32 a = text_get_us(0x8DE);
        overlay_screen_set_texts(a, 0, text_get_us(0x827), 1);
        overlay_screen_set_size(ASIA_OR(0x60, 0x40), 0);
        func_0039BEC0_004412D0(4, 1, 10, 0, 0);
        story_flags_us.unk_E4 = 1;
    }
}
/* localdecomp:end func_L01_004412D0 */
