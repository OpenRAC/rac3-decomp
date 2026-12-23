#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004443E8 (src/levels/shared/L01_00443EA0.c). */
#include "common.h"
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];
extern s32 challenge_mode_active(void);
extern u8 player_bolts_us[];
extern s32 challenge_current_index_us;
extern s32 challenge_kill_counts_us[];

/* localdecomp:start func_L01_004412D0 */
typedef struct {
    u8 pad0[0x10];
    f32 pos[3];
    u8 pad1C[0x24 - 0x1C];
    u8 *cls;
    u8 pad28[0x7F - 0x28];
    u8 hits;
    u8 pad80[0xB0 - 0x80];
    u8 kind;
    u8 flags;
    s16 id;
    s16 b4;
    u16 b6;
} KillRewardMoby;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad90[0x25C4 - 0x90];
    s32 state;
    u8 pad25C8[0x25E4 - 0x25C8];
    u8 mode;
    u8 pad25E5[0x25F3 - 0x25E5];
    u8 b25F3;
    u8 pad25F4[0x28C8 - 0x25F4];
    u8 xp_shift;
} KillRewardHero;
typedef struct {
    u8 pad0[8];
    s32 w8;
    u8 pad0C[0x34 - 0xC];
    s32 w34;
    s32 w38;
    s32 w3C;
} KillRewardTotals;
typedef struct {
    u8 pad0[0x7B];
    u8 b7B;
    u8 pad7C[0xE4 - 0x7C];
    u8 bE4;
} KillRewardStoryFlags;
typedef struct {
    u8 pad0[0x17];
    u8 b17;
} KillDamageRecord;
typedef struct {
    u8 pad0[1];
    u8 b1;
    u8 pad2[0xF0 - 2];
} Rec_004443E8;

extern KillRewardHero hero_us;
extern u8 challenge_bolt_mult_us[];
extern KillRewardStoryFlags story_flags_us;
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
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} KillUidMarkTable;
extern KillUidMarkTable checkpoint_live_record_us;
extern KillUidMarkTable checkpoint_saved_record_us;
extern f32 challenge_mode_bolt_scale_by_level_us[];

extern s32 func_003BF5E0(KillRewardMoby *);
extern KillDamageRecord *func_0037E0B8(KillRewardMoby *);
extern void func_003DF7C0(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_003887C8(void *, void *);
extern void bolts_drop_us(KillRewardMoby *, s32, s32, s32, f32, s32, s32);
extern s32 func_0037DF98(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void func_L01_00413648(s32, s32);
extern s32 func_0039BEC0_004412D0(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void moby_killed_us(KillRewardMoby *moby, s32 hit, s32 killer) {
    KillRewardTotals *bank_p;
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
    KillDamageRecord *rec;

    if (moby->id < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        mult = (challenge_bolt_mult_us[0] + 1) << hero_us.xp_shift;
        moby_class_tally_add((u8 *)moby, 0);
        challenge_mult_kill_us();
    } else if (func_003BF5E0(moby) != 0) {
        mult = (challenge_bolt_mult_us[0] + 1) << hero_us.xp_shift;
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
        if (hero_us.mode != 1 && hero_us.mode != 2) {
            bank = (((KillRewardTotals *)player_bolts_us)->w38 + 0x31) / 0x32;
            if (challenge_current_index_us != -1 && hero < 0 && func_003BF5E0(moby) == 0) {
                bolts = challenge_kill_bolts();
            } else {
                s32 b = moby_kill_counts_us[(moby->id >> 1) + (level_current_us << 10)];
                if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_flagged_us, moby->b6, moby->id);
                } else {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_us, moby->b6, moby->id);
                }
            }
            bolts <<= hero_us.xp_shift;
            if (challenge_mode_active() != 0) {
                f32 fb = bolts;
                s32 v;
                if (level_current_us != 7 || story_flags_us.b7B == 0) {
                    v = fb * challenge_mode_bolt_scale_by_level_us[level_current_us];
                } else {
                    v = fb * challenge_mode_bolt_scale_alt_us;
                }
                bolts = v;
            }
            rec = func_0037E0B8(moby);
            if (rec != 0 && rec->b17 != 0xFF &&
                (challenge_mode_active() != 0 || ((Rec_004443E8 *)weapon_table_l01_us)[item_weapon_rows_us[rec->b17]].b1 != 4)) {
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
                    item_xp_us[rec->b17] += bolts + bank;
                }
            }
            bank_p = (KillRewardTotals *)player_bolts_us;
            bank_p->w38 -= bank;
            if (challenge_mode_active() != 0 || bank_p->w8 < 100) {
                bank_p->w34 += bolts + bank;
            }
            func_003DF7C0(0x2D0);
        }
    }
    bank_cut = 0;
    if (f1000 == 0) {
        bank_cut = (((KillRewardTotals *)player_bolts_us)->w3C + 0x31) / 0x32;
        ((KillRewardTotals *)player_bolts_us)->w3C -= bank_cut;
    }
    if (challenge_current_index_us != -1) {
        xp = func_0037E208(challenge_kill_xp_min_us, challenge_kill_xp_max_us);
        if (hero >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = moby_kill_counts_us[(moby->id >> 1) + (level_current_us << 10)];
        if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
            xp = moby_bolt_pct(kill_xp_pct_table_flagged_us, moby->b4, moby->id);
        } else {
            xp = moby_bolt_pct(kill_xp_pct_table_us, moby->b4, moby->id);
        }
    }
    if (moby->id >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (challenge_current_index_us != -1 && func_003BF5E0(moby) == 0) {
            challenge_kill_counts_us[challenge_current_index_us]++;
        }
        if (moby->id & 1) {
            u8 *p = &moby_kill_counts_us[(moby->id >> 1) + (level_current_us << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &moby_kill_counts_us[(moby->id >> 1) + (level_current_us << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        checkpoint_live_record_us.x464[moby->id] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(D_L01_001DFF00_004412D0[(u8)kind] & 0x80) && (progress_flags_us[(u8)kind + level_current_us * 16] & 0x80))) {
            checkpoint_saved_record_us.x464[moby->id] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += bank_cut;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (hero_us.b25F3 != 0 || (hit & 0x200)) {
        flags |= 2;
    }
    if (hero_us.state == 0x10 && func_003887C8(hero_us.pos, moby->pos) < 4.0f) {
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
    if (story_flags_us.bE4 == 0 && challenge_mode_active() != 0) {
        s32 a = func_0037DF98(0x8DE);
        overlay_screen_set_texts(a, 0, func_0037DF98(0x827), 1);
        func_L01_00413648(0x40, 0);
        func_0039BEC0_004412D0(4, 1, 10, 0, 0);
        story_flags_us.bE4 = 1;
    }
}
/* localdecomp:end func_L01_004412D0 */
