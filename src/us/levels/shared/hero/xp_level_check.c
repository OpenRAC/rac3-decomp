#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
/* NTSC-U counterpart of func_L01_005138F8: 60 Hz values 360, 60, 1/60, 1/30 for PAL's 300, 50, 0.02, 0.04. */

typedef struct {
    char pad0[0x10];
    u8 count;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    char pad48[0x58 - 0x48];
    s32 unk58;
    s32 unk5C;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} D_001A4BE0_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} HeroItemMoby;
typedef struct {
    HeroItemMoby *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} HeroItemSlot;
typedef struct {
    u8 pad0[0xBF8];
    HeroItemMoby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemSlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    HeroItemMoby *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    HeroItemMoby *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    HeroItemMoby *arr[1];
} PlayingSceneMobys;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroFacingVector;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} WeaponRowAmmo;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} PlayerXpTotal;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} TintedMoby;
typedef struct {
    u8 pad0[0x1340];
    TintedMoby *p1340;
    TintedMoby *p1344;
    TintedMoby *p1348;
    u8 pad134C[0x1390 - 0x134C];
    TintedMoby *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} HeroItemPulseState;

typedef struct JointLayer {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} JointLayer;

/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern D_001A4BE0_t hero_us;
extern s32 game_mode_current_us;
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity_us;
extern int hero_state_us[];

extern WeaponRowAmmo weapon_table_l01_us[];
extern u8 D_L01_001DFBC0_0050F920;
__asm__(".extern D_L01_001DFBC0_0050F920, 16");
extern PlayerXpTotal player_bolts_us;
/* localdecomp:start func_L01_0050F920 */
typedef struct {
    u8 pad0[0x8];
    s32 max_health;                /* 0x08: 0x142668, 10 on a new game */
} PlayerMaxHealth;
typedef struct {
    u8 is_weapon;                  /* 0x00 */
    u8 level;                      /* 0x01: 0-7, V1 ... Omega */
    u8 pad02[0x08 - 0x02];
    s32 slot;                      /* 0x08: 0 hand, 1 feet, 3 back, 4 body */
    u8 pad0C[0x46 - 0x0C];
    s16 next_row;                  /* 0x46 */
    u8 pad48[0x68 - 0x48];
    s32 xp_next;                   /* 0x68: total XP (1/32 points) to leave the level */
    u8 pad6C[0xF0 - 0x6C];
} WeaponLevelRow;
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
extern s32 weapon_upgrade_flags_us[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as `ride_camera_update` does */
__asm__(".extern D_L01_001DFBC0_s, 4");
extern s32 hero_health_level_xp_us[];
extern u8 health_bonus_flags_us[];
extern u8 story_flags_us[];
extern u16 help_slots_us[];
extern s32 equipped_gun_us[] __attribute__((section(".sdata")));
extern s32 item_xp_us[];
extern Vec4 hero_pickup_point_us;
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
extern void particle_spawn_drift(Vec4 *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at `health_bonus_flags_us`, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(WeaponLevelRow *e) {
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
static __inline__ s32 unlocked_5138F8(WeaponLevelRow *e, s32 i) {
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
    if (((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[i]].is_weapon != 0) {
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
void xp_level_check_us(void) {
    s32 max_health;
    s32 i;
    s32 item;
    s32 level_cap;
    s32 k;
    u8 ok;
    Vec4 velocity;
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
    if (((PlayerMaxHealth *)&player_bolts_us)->max_health != max_health) {
        if (D_L01_001DFBC0_s >= 11 && ((PlayerMaxHealth *)&player_bolts_us)->max_health < max_health) {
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
        ((PlayerMaxHealth *)&player_bolts_us)->max_health = max_health;
        if (story_flags_us[0xBB] == 0 && max_health >= 200) {
            message_show(0x12B2, -1, 0);
            story_flags_us[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (((HeroLevelFields *)&hero_us)->health <= (s32)((f32)((PlayerMaxHealth *)&player_bolts_us)->max_health * 0.1f)) {
        if (story_flags_us[0xD3] != 0) {
            s32 missing;

            if (story_flags_us[0xD3] >= (missing = ((PlayerMaxHealth *)&player_bolts_us)->max_health - ((HeroLevelFields *)&hero_us)->health)) {
                ((HeroLevelFields *)&hero_us)->health = ((PlayerMaxHealth *)&player_bolts_us)->max_health;
                story_flags_us[0xD3] = story_flags_us[0xD3] - missing;
            } else {
                ((HeroLevelFields *)&hero_us)->health = ((HeroLevelFields *)&hero_us)->health + story_flags_us[0xD3];
                story_flags_us[0xD3] = 0;
            }
            func_L01_00477C20(0);
            for (k = 39; k >= 0; k--) {
                func_L01_00440B30(velocity.f, 0.016666668f, 0.033333335f);
                particle_spawn_drift(&hero_pickup_point_us, velocity.f, 0x50804040, 60,
                                  (u8)func_L01_00440848(0xFF), 1, 64, 0, 0.5f);
                particle_spawn_drift(&hero_pickup_point_us, velocity.f, 0x407F7F7F, 60,
                                  (u8)func_L01_00440848(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 15) < 25) {
        item_weapon_rows_us[9] = 0xA4;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 40) < 20) {
        item_weapon_rows_us[9] = 0xA5;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 60) < 20) {
        item_weapon_rows_us[9] = 0xC6;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 80) < 25) {
        item_weapon_rows_us[9] = 0xC7;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 105) < 35) {
        item_weapon_rows_us[9] = 0xC8;
    } else if ((u32)(((PlayerMaxHealth *)&player_bolts_us)->max_health - 140) < 40) {
        item_weapon_rows_us[9] = 0xC9;
    } else if (((PlayerMaxHealth *)&player_bolts_us)->max_health >= 180) {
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
        if (((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].is_weapon != 0 && ((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level == level_cap) {
            continue;
        }
        if (challenge_mode_active() != 0 && ((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level == 7) {
            continue;
        }
        if (weapon_max_level(item) <= 0) {
            continue;
        }
        if (weapon_level_up_cooldown_us != 0) {
            continue;
        }
        if ((item_xp_us[item] >> 5) < ((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].xp_next) {
            continue;
        }
        if (((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((HeroLevelFields *)&hero_us)->held_item == item) {
            if (((HeroLevelFields *)&hero_us)->ground_frames == 0) {
                continue;
            }
            if (equipped_gun_us[((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                weapon_upgrade_flags_us[1] = 1;
                weapon_upgrade_start(item, ((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].next_row);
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
            if (((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]], item);
            if (!ok && ((WeaponLevelRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].level >= 4) {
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
