#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"

/* localdecomp:start func_L01_00443EA0 */
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];

/* Copies the settings of one class's interface data (bytes, several words and a list) from class
   `src_class` to class `dst_class`; does nothing if they are the same. */
void moby_class_copy_anims(s32 dst_class, s32 src_class) {
    u8 *src;
    u8 *dst;
    s32 i;

    if (dst_class == src_class) {
        return;
    }
    src = moby_class_table[moby_class_slots_l01[src_class]];
    dst = moby_class_table[moby_class_slots_l01[dst_class]];
    dst[0xC] = src[0xC];
    dst[0xA] = src[0xA];
    dst[0xD] = src[0xD];
    *(s32 *)(dst + 0x18) = *(s32 *)(src + 0x18);
    *(s32 *)(dst + 0x1C) = *(s32 *)(src + 0x1C);
    *(s32 *)(dst + 0x28) = *(s32 *)(src + 0x28);
    i = 0;
    if (src[0xC] != 0) {
        s32 *dst_words;
        s32 *src_words;

        dst_words = (s32 *)(dst + 0x48);
        src_words = (s32 *)(src + 0x48);
        do {
            *dst_words = *src_words;
            i++;
            src_words++;
            dst_words++;
        } while (i < src[0xC]);
    }
}
/* localdecomp:end func_L01_00443EA0 */

/* localdecomp:start func_L01_00443F50 */
/* Returns 0 for the items that ammo crates never supply, else 1. */
s32 ammo_crate_gun_allowed(s32 item) {
    s32 allowed = 0;
    if (item != 22 && item != 167 && item != 192 && item != 193 && item != 194 && item != 195 && item != 196 && item != 111 && item != 87) {
        allowed = item != 151;
    }
    return allowed;
}
/* localdecomp:end func_L01_00443F50 */

/* localdecomp:start func_L01_00443FB0 */
typedef struct WeaponAmmoRow {
    u8 pad[0x8A];
    u16 count;
    u8 tail[0x64];
} WeaponAmmoRow;
extern u8 item_weapon_rows[];
extern s32 item_ammo[];
extern u8 item_owned[];
extern u8 weapon_table_l01[];
/* Picks what an ammo crate gives: a random owned, crate-allowed gun that uses ammo, preferring
   those not full. Writes the item to `out_item` and returns 1, or 2 one time in five; returns 0
   if no gun qualifies. */
s32 ammo_crate_pick(s32 crate, s32 *out_item) {
    extern s32 ammo_crate_gun_allowed(s32 a0);
    extern s32 rand_below(s32 limit);
    s32 i;
    s32 candidates;
    s32 not_full;
    s32 result = 1;
    candidates = not_full = 0;
    for (i = 0; i < 156; i++) {
        if (item_owned[i] && ((WeaponAmmoRow *)(weapon_table_l01 + item_weapon_rows[i] * 240))->count && ammo_crate_gun_allowed(i)) {
            if (item_ammo[i] < ((WeaponAmmoRow *)(weapon_table_l01 + item_weapon_rows[i] * 240))->count) not_full++;
            candidates++;
        }
    }
    if (!candidates) return 0;
    if (not_full) {
        s32 pick = rand_below(not_full);
        for (i = 0; i < 156; i++) {
            if (item_owned[i] && ((WeaponAmmoRow *)(weapon_table_l01 + item_weapon_rows[i] * 240))->count &&
                item_ammo[i] < ((WeaponAmmoRow *)(weapon_table_l01 + item_weapon_rows[i] * 240))->count && ammo_crate_gun_allowed(i)) {
                if (pick == 0) {
                    *out_item = i;
                    goto selected;
                }
                pick--;
            }
        }
    } else {
        s32 pick = rand_below(candidates);
        s32 j;
        for (j = 0; j < 156; j++) {
            if (item_owned[j] && ((WeaponAmmoRow *)(weapon_table_l01 + item_weapon_rows[j] * 240))->count && ammo_crate_gun_allowed(j)) {
                if (pick == 0) {
                    *out_item = j;
                    goto selected;
                }
                pick--;
            }
        }
    }
selected:
    if (!rand_below(5)) result = 2;
    return result;
}
/* localdecomp:end func_L01_00443FB0 */

/* localdecomp:start func_L01_00444200 */
extern s32 challenge_mode_active(void);
extern void hud_bolts_show(s32 a);
extern u8 player_bolts[];

/* Counts a challenge-mode kill toward the next bolt multiplier step, raising the multiplier
   (with its HUD display) once enough have been made. The multiplier stops at 20. */
void challenge_mult_kill(void)
{
    u8 *record;

    if (challenge_mode_active() != 0) {
        record = player_bolts;
        if (record[0x5A] + 1 < 0x14) {
            record[0x5B] = record[0x5B] + 1;
            if (((record[0x5B] & 0xFF) << 1) >= record[0x5A] + 1) {
                hud_bolts_show(0x96);
                record[0x5B] = 0;
                record[0x5A] = record[0x5A] + 1;
            }
        }
    }
}
/* localdecomp:end func_L01_00444200 */

/* localdecomp:start func_L01_00444288 */
typedef struct { s16 classes[4]; u8 pad[16]; } KillTallyClassGroup;
extern KillTallyClassGroup kill_tally_class_groups[];
extern u16 kill_tally_by_group[][2];
/* Adds one to a per-group tally for the moby's class: finds which of 64 four-class groups it
   belongs to and increments that group's counter 0 or 1 (by `mode`), up to 9999. */
void moby_class_tally_add(u8 *moby,s32 mode) {
    s32 group=-1;
    s32 i,j;
    s32 class_id=*(s16 *)(moby+0xaa);
    for(i=0;i<64;i++) {
        for(j=0;j<4;j++) {
            if(class_id==kill_tally_class_groups[i].classes[j]) {
                group=i;
                break;
            }
        }
        if(group!=-1) break;
    }
    if(group!=-1) {
        u16 *tally;
        if(mode==0) tally=&kill_tally_by_group[group][0];
        else if(mode==1) tally=&kill_tally_by_group[group][mode];
        else return;
        if(*tally<9999) ++*tally;
    }
}
/* localdecomp:end func_L01_00444288 */

/* localdecomp:start func_L01_00444350 */
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 challenge_current_index;
extern s32 challenge_kill_counts[];
extern s16 challenge_kills_per_bolt_step[];
extern s16 challenge_base_kill_bolts[];

/* Returns the bolts for a kill in the running challenge: a base value per challenge, reduced by
   a tenth for every so many kills already made, down to a tenth. */
s32 challenge_kill_bolts(void) {
    s32 challenge = challenge_current_index;
    s32 step = challenge_kill_counts[challenge] / challenge_kills_per_bolt_step[challenge];

    if (step >= 10) {
        step = 9;
    }
    return (1.0f - step * 0.1f) * challenge_base_kill_bolts[challenge];
}
/* localdecomp:end func_L01_00444350 */

/* localdecomp:start func_L01_004443E8 */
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

extern KillRewardHero hero;
extern u8 challenge_bolt_mult[];
extern KillRewardStoryFlags story_flags;
extern u8 moby_kill_counts[];
extern u8 progress_flags[];
extern s32 item_xp[];
extern s32 level_current;
extern u8 kill_xp_pct_table[] __attribute__((section(".sdata")));
extern u8 kill_xp_pct_table_flagged[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table[] __attribute__((section(".sdata")));
extern u8 kill_bolt_pct_table_flagged[] __attribute__((section(".sdata")));
extern s16 challenge_kill_xp_min;
extern s16 challenge_kill_xp_max;
extern f32 challenge_mode_bolt_scale_alt;
__asm__(".extern D_L01_001D7BE0, 4");
extern s32 free_moby_count;
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
extern KillRewardMoby *weapon_xp_tracked_mobys[2];
extern s32 weapon_xp_damage_tallies[][0x9C];
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} KillUidMarkTable;
extern KillUidMarkTable checkpoint_live_record;
extern KillUidMarkTable checkpoint_saved_record;
extern f32 challenge_mode_bolt_scale_by_level[];

extern s32 moby_is_class_500_to_540(KillRewardMoby *);
extern KillDamageRecord *moby_damage_record(KillRewardMoby *);
extern void hud_health_show(s32);
extern s32 rand_int(s32, s32);
extern f32 vec_distance(void *, void *);
extern void bolts_drop(KillRewardMoby *, s32, s32, s32, f32, s32, s32);
extern s32 text_get(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void func_L01_00415C98(s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void moby_killed(KillRewardMoby *moby, s32 hit_flags, s32 killer) {
    KillRewardTotals *bank_p;
    s32 xp_mult;
    u16 b6;
    s32 f400;
    s32 f100;
    s32 f1000;
    s32 tracked;
    s32 bolts;
    s32 banked_bolts;
    s32 banked_xp;
    s32 flags;
    f32 xp;
    f32 hero_mult;
    s32 i;
    KillDamageRecord *damage;

    if (moby->id < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    xp_mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        xp_mult = (challenge_bolt_mult[0] + 1) << hero.xp_shift;
        moby_class_tally_add((u8 *)moby, 0);
        challenge_mult_kill();
    } else if (moby_is_class_500_to_540(moby) != 0) {
        xp_mult = (challenge_bolt_mult[0] + 1) << hero.xp_shift;
    }
    b6 = moby->b6;
    f100 = hit_flags & 0x100;
    hero_mult = xp_mult;
    tracked = 1;
    f1000 = hit_flags & 0x1000;
    f400 = hit_flags & 0x400;
    while (tracked >= 0 && moby != weapon_xp_tracked_mobys[tracked]) {
        tracked--;
    }
    if (b6 != 0 || challenge_current_index != -1) {
        if (hero.mode != 1 && hero.mode != 2) {
            banked_bolts = (((KillRewardTotals *)player_bolts)->w38 + 0x31) / 0x32;
            if (challenge_current_index != -1 && tracked < 0 && moby_is_class_500_to_540(moby) == 0) {
                bolts = challenge_kill_bolts();
            } else {
                s32 b = moby_kill_counts[(moby->id >> 1) + (level_current << 10)];
                if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_flagged, moby->b6, moby->id);
                } else {
                    bolts = moby_bolt_pct(kill_bolt_pct_table, moby->b6, moby->id);
                }
            }
            bolts <<= hero.xp_shift;
            if (challenge_mode_active() != 0) {
                f32 fb = bolts;
                s32 v;
                if (level_current != 7 || story_flags.b7B == 0) {
                    v = fb * challenge_mode_bolt_scale_by_level[level_current];
                } else {
                    v = fb * challenge_mode_bolt_scale_alt;
                }
                bolts = v;
            }
            damage = moby_damage_record(moby);
            if (damage != 0 && damage->b17 != 0xFF &&
                (challenge_mode_active() != 0 || ((Rec_004443E8 *)weapon_table_l01)[item_weapon_rows[damage->b17]].b1 != 4)) {
                if (tracked >= 0) {
                    s32 total_damage = 0;
                    for (i = 0; i < 0x9C; i++) {
                        total_damage += weapon_xp_damage_tallies[tracked][i];
                    }
                    if (total_damage != 0) {
                        f32 per_damage = (f32)(bolts + banked_bolts) * (1.0f / (f32)total_damage);
                        s32 j;
                        for (j = 0; j < 0x9C; j++) {
                            f32 v = per_damage * (f32)weapon_xp_damage_tallies[tracked][j];
                            if (v > 2147483648.0f) {
                                v = 2147483648.0f;
                            }
                            item_xp[j] += (s32)v;
                        }
                    }
                    weapon_xp_tracked_mobys[tracked] = 0;
                } else {
                    item_xp[damage->b17] += bolts + banked_bolts;
                }
            }
            bank_p = (KillRewardTotals *)player_bolts;
            bank_p->w38 -= banked_bolts;
            if (challenge_mode_active() != 0 || bank_p->w8 < 100) {
                bank_p->w34 += bolts + banked_bolts;
            }
            hud_health_show(0x258);
        }
    }
    banked_xp = 0;
    if (f1000 == 0) {
        banked_xp = (((KillRewardTotals *)player_bolts)->w3C + 0x31) / 0x32;
        ((KillRewardTotals *)player_bolts)->w3C -= banked_xp;
    }
    if (challenge_current_index != -1) {
        xp = rand_int(challenge_kill_xp_min, challenge_kill_xp_max);
        if (tracked >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = moby_kill_counts[(moby->id >> 1) + (level_current << 10)];
        if ((moby->id & 1) ? (b >> 4) & 8 : b & 8) {
            xp = moby_bolt_pct(kill_xp_pct_table_flagged, moby->b4, moby->id);
        } else {
            xp = moby_bolt_pct(kill_xp_pct_table, moby->b4, moby->id);
        }
    }
    if (moby->id >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (challenge_current_index != -1 && moby_is_class_500_to_540(moby) == 0) {
            challenge_kill_counts[challenge_current_index]++;
        }
        if (moby->id & 1) {
            u8 *p = &moby_kill_counts[(moby->id >> 1) + (level_current << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &moby_kill_counts[(moby->id >> 1) + (level_current << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        checkpoint_live_record.x464[moby->id] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(level_progress_flags_copy[(u8)kind] & 0x80) && (progress_flags[(u8)kind + level_current * 16] & 0x80))) {
            checkpoint_saved_record.x464[moby->id] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += banked_xp;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (hero.b25F3 != 0 || (hit_flags & 0x200)) {
        flags |= 2;
    }
    if (hero.state == 0x10 && vec_distance(hero.pos, moby->pos) < 4.0f) {
        flags |= 2;
    }
    if (f400) {
        flags |= 0x10;
    }
    flags |= 8;
    if (free_moby_count < 100) {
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
        bolts_drop(moby, (s32)xp - spread, (s32)xp + spread, flags, 0.0f, -1, killer);
    }
    if (story_flags.bE4 == 0 && challenge_mode_active() != 0) {
        s32 a = text_get(0x8DE);
        overlay_screen_set_texts(a, 0, text_get(0x827), 1);
        func_L01_00415C98(0x40, 0);
        game_mode_push(4, 1, 10, 0, 0);
        story_flags.bE4 = 1;
    }
}
/* localdecomp:end func_L01_004443E8 */
