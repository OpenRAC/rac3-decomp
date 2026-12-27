#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L01_00443EA0 */
extern u8 moby_class_slots_l01[];
extern u8 *moby_class_table[];

/* Copies the settings of one class's interface data (bytes, several words and a list) from class
   `src_class` to class `dst_class`; does nothing if they are the same. */
void moby_class_copy_anims(s32 dst_class, s32 src_class) {
    struct MobyClassCopyRecord *src;
    struct MobyClassCopyRecord *dst;
    s32 i;

    if (dst_class == src_class) {
        return;
    }
    src = moby_class_table[moby_class_slots_l01[src_class]];
    dst = moby_class_table[moby_class_slots_l01[dst_class]];
    dst->unk_0C = src->unk_0C;
    dst->unk_0A = src->unk_0A;
    dst->unk_0D = src->unk_0D;
    dst->unk_18 = src->unk_18;
    dst->unk_1C = src->unk_1C;
    dst->unk_28 = src->unk_28;
    i = 0;
    if (src->unk_0C != 0) {
        s32 *dst_words;
        s32 *src_words;

        dst_words = (s32 *)(dst->unk_48);
        src_words = (s32 *)(src->unk_48);
        do {
            *dst_words = *src_words;
            i++;
            src_words++;
            dst_words++;
        } while (i < src->unk_0C);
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
extern struct PlayerBolts player_bolts[];

/* Counts a challenge-mode kill toward the next bolt multiplier step, raising the multiplier
   (with its HUD display) once enough have been made. The multiplier stops at 20. */
void challenge_mult_kill(void)
{
    struct PlayerBolt *record;

    if (challenge_mode_active() != 0) {
        record = player_bolts;
        if (record->unk_5A + 1 < 0x14) {
            record->unk_5B = record->unk_5B + 1;
            if (((record->unk_5B & 0xFF) << 1) >= record->unk_5A + 1) {
                hud_bolts_show(0x96);
                record->unk_5B = 0;
                record->unk_5A = record->unk_5A + 1;
            }
        }
    }
}
/* localdecomp:end func_L01_00444200 */

/* localdecomp:start func_L01_00444288 */
typedef struct {
    /* 0x00 */ s16 classes[4];
    /* 0x08 */ u8 pad[16];
} KillTallyClassGroup;
extern KillTallyClassGroup kill_tally_class_groups[];
extern u16 kill_tally_by_group[][2];
/* Adds one to a per-group tally for the moby's class: finds which of 64 four-class groups it
   belongs to and increments that group's counter 0 or 1 (by `mode`), up to 9999. */
void moby_class_tally_add(struct Moby *moby,s32 mode) {
    s32 group=-1;
    s32 i,j;
    s32 class_id=moby->oclass;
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

extern struct Hero hero;
extern u8 challenge_bolt_mult[];
extern struct StoryFlags story_flags;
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
extern struct CheckpointLiveRecord checkpoint_live_record;
extern struct CheckpointSavedRecord checkpoint_saved_record;
extern f32 challenge_mode_bolt_scale_by_level[];

extern s32 moby_is_class_500_to_540(KillRewardMoby *);
extern struct DamageRecord *moby_damage_record(KillRewardMoby *);
extern void hud_health_show(s32);
extern s32 rand_int(s32, s32);
extern f32 vec_distance(void *, void *);
extern void bolts_drop(KillRewardMoby *, s32, s32, s32, f32, s32, s32);
extern s32 text_get(s32);
extern void overlay_screen_set_texts(s32, s32, s32, s32);
extern void overlay_screen_set_size(s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);

/* from rac2-decomp's func_002A6C58 */
void moby_killed(KillRewardMoby *moby, s32 hit_flags, s32 killer) {
    struct PlayerBolts *bank_p;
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
    struct DamageRecord *damage;

    if (moby->uid < 0) {
        return;
    }
    if (moby->flags & 0x80) {
        return;
    }
    moby->hits++;
    xp_mult = 1;
    if (moby->cls != 0 && moby->cls[0x46] == 5) {
        xp_mult = (challenge_bolt_mult[0] + 1) << hero.bolt_mult_exp;
        moby_class_tally_add(moby, 0);
        challenge_mult_kill();
    } else if (moby_is_class_500_to_540(moby) != 0) {
        xp_mult = (challenge_bolt_mult[0] + 1) << hero.bolt_mult_exp;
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
        if (hero.body_kind != 1 && hero.body_kind != 2) {
            banked_bolts = (player_bolts->banked_xp + 0x31) / 0x32;
            if (challenge_current_index != -1 && tracked < 0 && moby_is_class_500_to_540(moby) == 0) {
                bolts = challenge_kill_bolts();
            } else {
                s32 b = moby_kill_counts[(moby->uid >> 1) + (level_current << 10)];
                if ((moby->uid & 1) ? (b >> 4) & 8 : b & 8) {
                    bolts = moby_bolt_pct(kill_bolt_pct_table_flagged, moby->b6, moby->uid);
                } else {
                    bolts = moby_bolt_pct(kill_bolt_pct_table, moby->b6, moby->uid);
                }
            }
            bolts <<= hero.bolt_mult_exp;
            if (challenge_mode_active() != 0) {
                f32 fb = bolts;
                s32 v;
                if (level_current != 7 || story_flags.unk_7B == 0) {
                    v = fb * challenge_mode_bolt_scale_by_level[level_current];
                } else {
                    v = fb * challenge_mode_bolt_scale_alt;
                }
                bolts = v;
            }
            damage = moby_damage_record(moby);
            if (damage != 0 && damage->weapon != 0xFF &&
                (challenge_mode_active() != 0 || ((AmmoCrateGunAllowedView *)weapon_table_l01)[item_weapon_rows[damage->weapon]].unk_01 != 4)) {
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
                    item_xp[damage->weapon] += bolts + banked_bolts;
                }
            }
            bank_p = (struct PlayerBolts *)player_bolts;
            bank_p->banked_xp -= banked_bolts;
            if (challenge_mode_active() != 0 || bank_p->max_health < 100) {
                bank_p->unk_34 += bolts + banked_bolts;
            }
            hud_health_show(0x258);
        }
    }
    banked_xp = 0;
    if (f1000 == 0) {
        banked_xp = (player_bolts->unk_3C + 0x31) / 0x32;
        player_bolts->unk_3C -= banked_xp;
    }
    if (challenge_current_index != -1) {
        xp = rand_int(challenge_kill_xp_min, challenge_kill_xp_max);
        if (tracked >= 0) {
            xp *= 10.0f;
        }
    } else {
        s32 b = moby_kill_counts[(moby->uid >> 1) + (level_current << 10)];
        if ((moby->uid & 1) ? (b >> 4) & 8 : b & 8) {
            xp = moby_bolt_pct(kill_xp_pct_table_flagged, moby->b4, moby->uid);
        } else {
            xp = moby_bolt_pct(kill_xp_pct_table, moby->b4, moby->uid);
        }
    }
    if (moby->uid >= 0 && !(moby->flags & 0x80)) {
        s32 kind;
        if (challenge_current_index != -1 && moby_is_class_500_to_540(moby) == 0) {
            challenge_kill_counts[challenge_current_index]++;
        }
        if (moby->uid & 1) {
            u8 *p = &moby_kill_counts[(moby->uid >> 1) + (level_current << 10)];
            if (((*p >> 4) & 7) != 7) {
                *p += 0x10;
            }
        } else {
            u8 *p = &moby_kill_counts[(moby->uid >> 1) + (level_current << 10)];
            if ((*p & 7) != 7) {
                *p += 1;
            }
        }
        checkpoint_live_record.arr[moby->uid] = moby->kind + 2;
        kind = moby->kind;
        if (kind == 0xFF || (!(level_progress_flags_copy[(u8)kind] & 0x80) && (progress_flags[(u8)kind + level_current * 16] & 0x80))) {
            checkpoint_saved_record.arr[moby->uid] = kind + 2;
        }
    }
    xp *= hero_mult;
    xp += banked_xp;
    flags = 1;
    if (f100) {
        flags = 5;
    }
    if (hero.pickup_instant != 0 || (hit_flags & 0x200)) {
        flags |= 2;
    }
    if (hero.state == 0x10 && vec_distance(&hero.pos.x, moby->pos) < 4.0f) {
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
    if (story_flags.unk_E4 == 0 && challenge_mode_active() != 0) {
        s32 a = text_get(0x8DE);
        overlay_screen_set_texts(a, 0, text_get(0x827), 1);
        overlay_screen_set_size(0x40, 0);
        game_mode_push(4, 1, 10, 0, 0);
        story_flags.unk_E4 = 1;
    }
}
/* localdecomp:end func_L01_004443E8 */
