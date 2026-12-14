#include "common.h"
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
} M_50C8E8;
typedef struct {
    M_50C8E8 *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} E_50C8E8;
typedef struct {
    u8 pad0[0xBF8];
    M_50C8E8 *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    E_50C8E8 e[1];
    u8 pad1250[0x12FC - 0x1250];
    M_50C8E8 *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    M_50C8E8 *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} G_50C8E8;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    M_50C8E8 *arr[1];
} H_50C8E8;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} M_0050D430;
typedef struct {
    f32 v[4];
} V_0050D430;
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
} Cam50D5B0;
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
} S_50D8F8;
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
} G_0050F828;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} Node_005124D8;
typedef struct {
    u8 pad0[0x1340];
    Node_005124D8 *p1340;
    Node_005124D8 *p1344;
    Node_005124D8 *p1348;
    u8 pad134C[0x1390 - 0x134C];
    Node_005124D8 *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} Glob_005124D8;

typedef struct Manip_00512A30 {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} Manip_00512A30;

/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern D_001A4BE0_t D_001A4BE0;
extern s32 D_L01_001D6694;
extern s32 func_L01_0050FF18(void);
extern s32 D_L01_001D673C;
extern int D_001A71A4[];

extern S_50D8F8 D_L01_002C5640[];
extern u8 D_L01_001DFBC0_0050F920;
__asm__(".extern D_L01_001DFBC0_0050F920, 16");
extern G_0050F828 D_00142660;
/* localdecomp:start func_L01_0050F920 */
typedef struct {
    u8 pad0[0x8];
    s32 max_health;                /* 0x08: 0x142668, 10 on a new game */
} P_5138F8;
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
} W_5138F8;
typedef struct {
    u8 pad0[0x360];
    s32 ground_frames;             /* 0x360: 0 in the air */
    u8 pad364[0x1228 - 0x364];
    s32 held_item;                 /* 0x1228 */
    u8 pad122C[0x2850 - 0x122C];
    s32 health;                    /* 0x2850 */
} H_5138F8;
extern u8 D_001425C0[];
extern s32 D_L01_001DFBC0_s;   /* the same word as D_L01_001DFBC0_0050F920, as an s32 */
extern s32 D_L01_001DC0C8;
__asm__(".extern D_L01_001DC0C8, 4");
extern s32 D_L01_001DFDB4[] __attribute__((section(".sdata")));   /* [1]: set around weapon_upgrade_start, as func_L01_003CF438 does */
__asm__(".extern D_L01_001DFBC0_s, 4");
extern s32 D_001A7498[];
extern u8 D_001426B0[];
extern u8 D_001426E0[];
extern u16 D_001A7E18[];
extern s32 D_001D4C40[] __attribute__((section(".sdata")));
extern s32 D_00142DE0[];
extern Vec4 D_001A4CC0;
extern s32 func_L01_004166F8(s32 item);
extern void func_L01_00416640(s32 item, s32 show);
extern void func_L01_00416CC8(s32 item);
extern void func_L01_004C5910(s32 item, s32 next_row);
extern void func_L01_0044ECE0(s32 msg, s32 frames, s32 line);
extern void func_L01_00419718(s32 msg, s32 help);
extern void func_L01_00317FB8(void);
extern void func_L01_00390208(void);
extern void func_L01_00477C20(s32 a0);
extern void func_L01_00477B38(s32 frames);
extern void func_L01_004A7368(s32 a0, s32 a1, s32 a2);
extern void func_L01_0040BA90(s32 *timer);
extern void func_L01_00440B30(f32 *v, f32 a, f32 b);
extern s32 func_L01_00440848(s32 n);
extern void func_L01_00468DC0(Vec4 *pos, f32 *velocity, s32 colour, s32 life, u8 roll, s32 t1, s32 t2,
                              s32 t3, f32 size);

/* xp_level_check: each frame but one in sixteen, the hero's max health (10, plus the flags
   at D_001426B0, plus the levels his XP reaches), the Nano-pak's refill below a tenth of it,
   and each gun's level-up by XP: in hand and on the ground through weapon_upgrade_start, else
   at once with weapon_level_message. Sixty frames between (level_up_cooldown). */
static __inline__ s32 is_weapon_5138F8(W_5138F8 *e) {
    return e->is_weapon != 0;
}

/* The two gun tests of the not-in-hand path are rac2's unlocked(e, i) and owned(i) inlines
   (hero_update_collection_progress, rac2 src/levels/shared/L00_002D3798-g8.c) with early returns;
   special(i), rac2's switch over a few items, has no item here. Their `== 1` tests (bne against the
   loop's hoisted 1) live until reload: with the 1 of D_L01_001DFDB4[1] = 1 they give that constant
   retail's $s7, ahead of the 240 ($fp) and of the D_L01_002C5640 base (lui/addiu/mtlo/madd at each
   use). After reload each `return special(i)` arm is the same move $v0,$zero as the shared
   `return 0`, and jump2's cross-jumping removes the arm with its test. As rac2's
   `n >= 2 || (n == 1 && special(i))` the test is gone before allocation; with the `== 1` arm just
   before `return 0`, jump.c's x = a / x = b transforms keep it in the final code. */
static __inline__ s32 special_5138F8(s32 i) {
    return 0;
}
static __inline__ s32 unlocked_5138F8(W_5138F8 *e, s32 i) {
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
    if (((W_5138F8 *)D_L01_002C5640)[D_001425C0[i]].is_weapon != 0) {
        s32 n = func_L01_004166F8(i);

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
void func_L01_0050F920(void) {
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
    lv = D_001A7498;
    max_health = 10;
    func_L01_0050F828(lv, lv - 1, &max_health);
    for (i = 0; i < 10; i++) {
        if (D_001426B0[i] != 0) {
            max_health++;
        }
    }
    if (((P_5138F8 *)&D_00142660)->max_health != max_health) {
        if (D_L01_001DFBC0_s >= 11 && ((P_5138F8 *)&D_00142660)->max_health < max_health) {
            if (D_001A7E18[0] == 0) {
                func_L01_00419718(0x7AF, 0);
            }
            func_L01_00317FB8();
            func_L01_00477B38(360);
            func_L01_004A7368(6, 0, 0);
            if (max_health == 200) {
                func_L01_0044ECE0(0x12B2, -1, 0);
            } else {
                func_L01_0044ECE0(0x6C8, -1, 0);
            }
        }
        ((P_5138F8 *)&D_00142660)->max_health = max_health;
        if (D_001426E0[0xBB] == 0 && max_health >= 200) {
            func_L01_0044ECE0(0x12B2, -1, 0);
            D_001426E0[0xBB] = 1;
        }
    }

    /* the Nano-pak: below a tenth of max health, it refills him from its reserve */
    if (((H_5138F8 *)&D_001A4BE0)->health <= (s32)((f32)((P_5138F8 *)&D_00142660)->max_health * 0.1f)) {
        if (D_001426E0[0xD3] != 0) {
            s32 missing;

            if (D_001426E0[0xD3] >= (missing = ((P_5138F8 *)&D_00142660)->max_health - ((H_5138F8 *)&D_001A4BE0)->health)) {
                ((H_5138F8 *)&D_001A4BE0)->health = ((P_5138F8 *)&D_00142660)->max_health;
                D_001426E0[0xD3] = D_001426E0[0xD3] - missing;
            } else {
                ((H_5138F8 *)&D_001A4BE0)->health = ((H_5138F8 *)&D_001A4BE0)->health + D_001426E0[0xD3];
                D_001426E0[0xD3] = 0;
            }
            func_L01_00477C20(0);
            for (k = 39; k >= 0; k--) {
                func_L01_00440B30(velocity.f, 0.016666668f, 0.033333335f);
                func_L01_00468DC0(&D_001A4CC0, velocity.f, 0x50804040, 60,
                                  (u8)func_L01_00440848(0xFF), 1, 64, 0, 0.5f);
                func_L01_00468DC0(&D_001A4CC0, velocity.f, 0x407F7F7F, 60,
                                  (u8)func_L01_00440848(0xFF), 1, 64, 0, 0.25f);
            }
        }
    }

    /* the wrench's row (item 9) follows max health */
    if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 15) < 25) {
        D_001425C0[9] = 0xA4;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 40) < 20) {
        D_001425C0[9] = 0xA5;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 60) < 20) {
        D_001425C0[9] = 0xC6;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 80) < 25) {
        D_001425C0[9] = 0xC7;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 105) < 35) {
        D_001425C0[9] = 0xC8;
    } else if ((u32)(((P_5138F8 *)&D_00142660)->max_health - 140) < 40) {
        D_001425C0[9] = 0xC9;
    } else if (((P_5138F8 *)&D_00142660)->max_health >= 180) {
        D_001425C0[9] = 0xCA;
    }

    func_L01_0040BA90(&D_L01_001DC0C8);
    for (item = 0; item < 156; item++) {
        level_cap = func_L01_004166F8(item);
        if (func_L01_00417EA0() == 0) {
            if (level_cap >= 5) {
                level_cap = 4;
            }
        }
        if (((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].is_weapon != 0 && ((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].level == level_cap) {
            continue;
        }
        if (func_L01_00417EA0() != 0 && ((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].level == 7) {
            continue;
        }
        if (func_L01_004166F8(item) <= 0) {
            continue;
        }
        if (D_L01_001DC0C8 != 0) {
            continue;
        }
        if ((D_00142DE0[item] >> 5) < ((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].xp_next) {
            continue;
        }
        if (((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].xp_next <= 0) {
            continue;
        }
        if (item == 9) {
            continue;
        }
        if (((H_5138F8 *)&D_001A4BE0)->held_item == item) {
            if (((H_5138F8 *)&D_001A4BE0)->ground_frames == 0) {
                continue;
            }
            if (D_001D4C40[((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].slot] != item) {
                continue;
            }
            if (item != 0x7F && item != 9) {
                D_L01_001DFDB4[1] = 1;
                func_L01_004C5910(item, ((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].next_row);
                D_L01_001DC0C8 = 60;
                D_L01_001DFDB4[1] = 0;
            } else {
                func_L01_00416640(item, 0);
                func_L01_00416CC8(item);
                D_L01_001DC0C8 = 60;
                func_L01_00390208();
            }
            continue;
        }
        if (func_L01_00417EA0() != 0) {
            if (((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].is_weapon == 0) {
                continue;
            }
            ok = unlocked_5138F8(&((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]], item);
            if (!ok && ((W_5138F8 *)D_L01_002C5640)[D_001425C0[item]].level >= 4) {
                continue;
            }
            ok = owned_5138F8(item);
            if (!ok) {
                continue;
            }
        }
        func_L01_00416640(item, 0);
        func_L01_00416CC8(item);
        D_L01_001DC0C8 = 60;
    }
}
/* localdecomp:end func_L01_0050F920 */
