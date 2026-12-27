#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/globals_gameplay.h"
/*
 * NTSC-U version of `xp_level_check` in src/levels/shared/hero/hero_pad_button_for.c: 60 Hz values
 * 360, 60, 1/60, 1/30 for PAL's 300, 50, 0.02, 0.04.
 */


/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern struct Hero hero_us;

extern struct WeaponRow weapon_table_l01_us[];
extern u8 D_L01_001DFBC0_0050F920;
__asm__(".extern D_L01_001DFBC0_0050F920, 16");
extern struct PlayerBolts player_bolts_us;
/* localdecomp:start func_L01_0050F920 */
typedef struct {
    u8 pad0[0x360];
    s32 ground_frames;             /* 0x360: 0 in the air */
    u8 pad364[0x1228 - 0x364];
    s32 held_item;                 /* 0x1228 */
    u8 pad122C[0x2850 - 0x122C];
    s32 health;                    /* 0x2850 */
} HeroLevelFields;
extern u8 item_weapon_rows_us[];
extern s32 D_L01_001DFBC0_s;   /* the same word as D_L01_001DFBC0_0050F920, as an s32 */
extern s32 weapon_level_up_cooldown_us;
__asm__(".extern D_L01_001DC0C8, 4");
extern s32 weapon_upgrade_flags_us[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as `ride_camera_update_us` does */
__asm__(".extern D_L01_001DFBC0_s, 4");
extern s32 hero_health_level_xp_us[];
extern u8 health_bonus_flags_us[];
extern u8 story_flags_us[];
extern u16 help_slots_us[];
extern s32 equipped_gun_us[] __attribute__((section(".sdata")));
extern s32 item_xp_us[];
extern struct HeroPickupPoint hero_pickup_point_us;
extern s32 weapon_max_level(s32 item);
extern void weapon_level_up(s32 item, s32 show);
extern void weapon_level_message(s32 item);
extern void weapon_upgrade_start(s32 item, s32 next_row);
extern void message_show(s32 msg, s32 frames, s32 line);
extern void help_queue_add(s32 msg, s32 help);
extern void health_level_up(void);
extern void weapon_upgrade_fx_spawn(void);
extern void func_L01_00477C20(s32 a0);
extern void func_L01_00477B38(s32 frames);
extern void func_L01_004A7368(s32 a0, s32 a1, s32 a2);
extern void func_L01_0040BA90(s32 *timer);
extern void func_L01_00440B30(f32 *v, f32 a, f32 b);
extern s32 func_L01_00440848(s32 n);
extern void particle_spawn_drift(struct HeroPickupPoint *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at `health_bonus_flags_us`, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(struct WeaponRow *e) {
    return e->is_weapon != 0;
}

/* The two gun tests of the not-in-hand path are rac2's unlocked(e, i) and owned(i) inlines
   (hero_update_collection_progress, rac2 src/levels/shared/L00_002D3798-g8.c) with early returns;
   special(i), rac2's switch over a few items, has no item here. Their `== 1` tests (bne against the
   loop's hoisted 1) live until reload: with the 1 of `weapon_upgrade_flags_us`[1] = 1 they give that constant
   retail's $s7, ahead of the 240 ($fp) and of the `weapon_table_l01_us` base (lui/addiu/mtlo/madd at each
   use). After reload each `return special(i)` arm is the same move $v0,$zero as the shared
   `return 0`, and jump2's cross-jumping removes the arm with its test. As rac2's
   `n >= 2 || (n == 1 && special(i))` the test is gone before allocation; with the `== 1` arm just
   before `return 0`, jump.c's x = a / x = b transforms keep it in the final code. */
static __inline__ s32 special_5138F8(s32 i) {
    return 0;
}
static __inline__ s32 unlocked_5138F8(struct WeaponRow *e, s32 i) {
    if (is_weapon_5138F8(e)) {
        u8 level = e->level;

        if (level < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (level == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
static __inline__ s32 owned_5138F8(s32 i) {
    if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[i]].is_weapon != 0) {
        s32 n = weapon_max_level(i);

        if (n < 2) {
            /* FAKEMATCH: dead arm (special_5138F8 is always 0); its refs give the loop's hoisted 1 retail's register */
            if (n == 1) {
                return special_5138F8(i);
            }
        } else {
            return 1;
        }
    }
    return 0;
}
/* Compares the hero's health maximum with the experience, and levels the hero up when it has
   grown. */
void xp_level_check_us(void) {
    s32 max_health;
    s32 i;
    s32 item;
    s32 level_cap;
    s32 k;
    u8 ok;
    struct HeroPickupPoint velocity;
    s32 frame = *(s32 *)&D_L01_001DFBC0_0050F920;
    s32 *lv;

    if ((frame & 0xF) == 1 && frame != 1) {
        return;
    }
    lv = hero_health_level_xp_us;
    max_health = 10;
    hero_xp_levels(lv, lv - 1, &max_health);
    for (i = 0; i < 10; i++) {
        if (health_bonus_flags_us[i] != 0) {
            max_health++;
        }
    }
    if (((struct PlayerBolts *)&player_bolts_us)->max_health != max_health) {
        if (D_L01_001DFBC0_s >= 11 && ((struct PlayerBolts *)&player_bolts_us)->max_health < max_health) {
            if (help_slots_us[0] == 0) {
                help_queue_add(0x7AF, 0);
            }
            health_level_up();
            func_L01_00477B38(360);
            func_L01_004A7368(6, 0, 0);
            if (max_health == 200) {
                message_show(0x12B2, -1, 0);
            } else {
                message_show(0x6C8, -1, 0);
            }
        }
        ((struct PlayerBolts *)&player_bolts_us)->max_health = max_health;
        if (story_flags_us[0xBB] == 0 && max_health >= 200) {
            message_show(0x12B2, -1, 0);
            story_flags_us[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (hero_us.health <= (s32)((f32)((struct PlayerBolts *)&player_bolts_us)->max_health * 0.1f)) {
        if (story_flags_us[0xD3] != 0) {
            s32 missing;

            if (story_flags_us[0xD3] >= (missing = ((struct PlayerBolts *)&player_bolts_us)->max_health - hero_us.health)) {
                hero_us.health = ((struct PlayerBolts *)&player_bolts_us)->max_health;
                story_flags_us[0xD3] = story_flags_us[0xD3] - missing;
            } else {
                hero_us.health = hero_us.health + story_flags_us[0xD3];
                story_flags_us[0xD3] = 0;
            }
            func_L01_00477C20(0);
            for (k = 39; k >= 0; k--) {
                func_L01_00440B30(velocity.velocity, 0.016666668f, 0.033333335f);
                particle_spawn_drift(&hero_pickup_point_us, velocity.velocity, 0x50804040, 60,
                                  func_L01_00440848(0xFF), 1, 64, 0, 0.5f);
                particle_spawn_drift(&hero_pickup_point_us, velocity.velocity, 0x407F7F7F, 60,
                                  func_L01_00440848(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 15) < 25) {
        item_weapon_rows_us[9] = 0xA4;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 40) < 20) {
        item_weapon_rows_us[9] = 0xA5;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 60) < 20) {
        item_weapon_rows_us[9] = 0xC6;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 80) < 25) {
        item_weapon_rows_us[9] = 0xC7;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 105) < 35) {
        item_weapon_rows_us[9] = 0xC8;
    } else if ((u32)(((struct PlayerBolts *)&player_bolts_us)->max_health - 140) < 40) {
        item_weapon_rows_us[9] = 0xC9;
    } else if (((struct PlayerBolts *)&player_bolts_us)->max_health >= 180) {
        item_weapon_rows_us[9] = 0xCA;
    }

    func_L01_0040BA90(&weapon_level_up_cooldown_us);
    for (item = 0; item < 156; item++) {
        level_cap = weapon_max_level(item);
        if (challenge_mode_active() == 0) {
            if (level_cap >= 5) {
                level_cap = 4;
            }
        }
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].is_weapon != 0 && ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level == level_cap) {
            continue;
        }
        if (challenge_mode_active() != 0 && ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level == 7) {
            continue;
        }
        if (weapon_max_level(item) <= 0) {
            continue;
        }
        if (weapon_level_up_cooldown_us != 0) {
            continue;
        }
        if ((item_xp_us[item] >> 5) < ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].xp_next) {
            continue;
        }
        if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((HeroLevelFields *)&(*(struct Hero *)&hero_us))->held_item == item) {
            if (hero_us.ground_frames == 0) {
                continue;
            }
            if (equipped_gun_us[((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                weapon_upgrade_flags_us[1] = 1;
                weapon_upgrade_start(item, ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].next_row);
                weapon_level_up_cooldown_us = 60;
                weapon_upgrade_flags_us[1] = 0;
            } else {
                weapon_level_up(item, 0);
                weapon_level_message(item);
                weapon_level_up_cooldown_us = 60;
                weapon_upgrade_fx_spawn();
            }
            continue;
        }
        if (challenge_mode_active() != 0) {
            if (((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]], item);
            if (!ok && ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level >= 4) {
                continue;
            }
            ok = owned_5138F8(item);
            if (!ok) {
                continue;
            }
        }
        weapon_level_up(item, 0);
        weapon_level_message(item);
        weapon_level_up_cooldown_us = 60;
    }
}
/* localdecomp:end func_L01_0050F920 */
