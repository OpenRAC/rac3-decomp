#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00511B50 (src/levels/shared/L01_00511038.c). */
#include "common.h"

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
} HeroItemMobySlot;
typedef struct {
    u8 pad0[0xBF8];
    HeroItemMoby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemMobySlot e[1];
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
} PlayingScene;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroMatrix;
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

extern s32 game_mode_current_us;

typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vector_00511038;
extern D_001A4BE0_t hero_us;
#include "vu0.h"
extern D_001A4BE0_t hero_us;
extern void func_L01_00510F08(f32);
#include "vu0.h"
extern void fe_func_0038CF68(void *, void *, f32);
extern f32 fe_func_0038CE68(void *, void *);
extern void fe_func_0038CE20(void *, void *, f32);
extern D_001A4BE0_t hero_us;
extern f32 func_003887A0(HeroFacingVector *);
extern void fe_func_0038D328(HeroMatrix *, u8 *);
extern void fe_func_0038D5B0(HeroMatrix *, HeroMatrix *);
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern void fe_func_0038D000(Vec4_50D4D8 *, f32 *, Vec4_50D4D8 *);
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern void func_00388880(f32 *, f32 *, f32);
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern D_001A4BE0_t hero_us;
extern f32 func_L01_005114B0(f32 *a0);
extern f32 func_003887A0(HeroFacingVector *);
extern void fe_func_0038D028(HeroFacingVector *, HeroFacingVector *, HeroMatrix *);
extern D_001A4BE0_t hero_us;
extern f32 func_00388A28(f32, f32);
extern s32 held_item_us[];
extern u8 item_weapon_rows_us[];
extern WeaponRowAmmo weapon_table_l01_us_l01[];
extern s32 item_ammo_us[];
extern u8 item_weapon_rows_us[];
extern s32 item_ammo_us[];
extern WeaponRowAmmo weapon_table_l01_us_l01[];
extern s32 item_ammo_us[];
extern WeaponRowAmmo weapon_table_l01_us_l01[];
extern u8 item_weapon_rows_us[];
extern s32 held_item_us[];
extern D_001A4BE0_t hero_us;
extern void func_L01_005003D0(s32, s32);
extern int hero_state_us[];
extern D_001A4BE0_t hero_us;
extern void func_L01_005003D0(s32, s32);


/* localdecomp:start func_L01_0050DB78 */
#include "vu0.h"

typedef struct {
    u32 b0 : 1;
    u32 b1 : 1;
} CarryPinFlags;

static __inline__ u8 *hero_00511B50(void)
{
    return (u8 *)&hero_us;
}

void hero_platform_carry_us(void)
{
    extern u8 *func_003BF7E8();
    extern f32 func_00388770(void *);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_003893C8(f32, f32);
    extern f32 func_00389380(f32, f32);
    extern f32 func_003BEBF8(f32 *, f32, f32);
    extern void func_00388880(f32 *, f32 *, f32);
    extern s32 moby_carry_pose(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_set(void *, void *, void *, void *, void *, void *);
    extern s32 moby_pin_apply(void *, void *, void *, void *, void *, void *);
    Vec4 t0, t10, t20, t30, t40, t50, t60, t70, t80, t90, tA0;
    f32 b0, b4;
    u8 *obj;
    s32 mode = 0;
    s32 check = 0;
    f32 dist = 0.0f;
    f32 old98 = *(f32 *)(hero_00511B50() + 0x98);

    if (*(s32 *)(hero_00511B50() + 0x25CC) == 0 || *(s32 *)(hero_00511B50() + 0x25CC) == 12) {
        check = *(s32 *)(hero_00511B50() + 0x25C4) != 0x68;
    }
    if (*(s32 *)(hero_00511B50() + 0x25CC) == 4) {
        if (hero_00511B50()[0x46C] != 0) {
            check = 1;
        }
    }
    if (*(s16 *)(hero_00511B50() + 0x36E) == 0) {
        if (*(s32 *)(hero_00511B50() + 0x35C) != 0) {
            mode = 1;
            if (*(s32 *)(hero_00511B50() + 0x3C0) != *(s32 *)(hero_00511B50() + 0x35C)) {
                ((CarryPinFlags *)(hero_00511B50() + 0x3C4))->b0 = 0;
            }
            *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x35C);
        } else {
            *(s32 *)(hero_00511B50() + 0x3C0) = 0;
            *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
            *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
        }
    } else if (*(s32 *)(hero_00511B50() + 0x25C4) == 0x1B && *(s32 *)(hero_00511B50() + 0x538) != 0) {
        *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x538);
        mode = 1;
    } else if (*(s32 *)(hero_00511B50() + 0x25CC) == 3 && *(s32 *)(hero_00511B50() + 0x538) != 0) {
        *(s32 *)(hero_00511B50() + 0x3C0) = *(s32 *)(hero_00511B50() + 0x538);
        mode = 1;
    } else if (*(s32 *)(hero_00511B50() + 0x3C0) != 0) {
        dist = (f32)*(s16 *)(hero_00511B50() + 0x36E);
        mode = 1;
        if (*(s32 *)(hero_00511B50() + 0x25CC) == 4) {
            if (*(s32 *)(hero_00511B50() + 0x1B8) >= *(s16 *)(hero_00511B50() + 0x47C) - 1) {
                if (dist < 2.0f) {
                    dist = 2.0f;
                }
            }
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C0) = 0;
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
    }

    if (mode == 0) {
        return;
    }
    obj = func_003BF7E8(*(s32 *)(hero_00511B50() + 0x3C0));
    if (obj == 0) {
        return;
    }

    if ((check && func_00388770(hero_00511B50() + 0x160) == 0.0f && *(s16 *)(hero_00511B50() + 0x36E) == 0 && *(s16 *)(hero_00511B50() + 0x216) == 0)
        || *(s32 *)(hero_00511B50() + 0x25CC) == 3) {
        if ((hero_00511B50()[0x3C4] ^ 1) & 1) {
            if (*(s32 *)(hero_00511B50() + 0x25CC) == 3) {
                f32 pi;

                t20.q = *(u128_t *)(hero_00511B50() + 0x500);
                pi = 3.1415925f;
                t20.f[0] += func_00388960(func_00389380(*(f32 *)(hero_00511B50() + 0x524), pi)) * *(f32 *)(hero_00511B50() + 0x284);
                t20.f[1] += func_00388978(func_00389380(*(f32 *)(hero_00511B50() + 0x524), pi)) * *(f32 *)(hero_00511B50() + 0x284);
                if (hero_00511B50()[0x25E4] == 0) {
                    t20.f[2] -= -1.43f;
                } else {
                    t20.f[2] -= -2.5f;
                }
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x500, hero_00511B50() + 0x90, &t30, &t40);
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t20, hero_00511B50() + 0x90, &t20, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x500, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t20, hero_00511B50() + 0x90, hero_00511B50() + 0x390, &t40);
            } else if (*(s32 *)(obj + 0x3C) & 4) {
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, hero_00511B50() + 0x370, &t20);
            } else {
                moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t30, &t40);
                moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), &t30, &t40, hero_00511B50() + 0x370, &t20);
            }
            *(s32 *)(hero_00511B50() + 0x3C4) |= 1;
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
    }

    if (check && *(f32 *)(hero_00511B50() + 0x1A4) == 0.0f && *(s16 *)(hero_00511B50() + 0x36E) == 0) {
        if (!(*(s32 *)(hero_00511B50() + 0x3C4) & 2)) {
            moby_pin_set(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t20, hero_00511B50() + 0x380);
            *(s32 *)(hero_00511B50() + 0x3C4) |= 2;
        }
    } else {
        *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
    }

    if (*(s32 *)(hero_00511B50() + 0x3C4) & 3) {
        mode = 2;
    }
    qzero(&t20);
    qzero(&t30);
    if (dist != 0.0f) {
        s32 fl;
        f32 len = func_003887A0((void *)(hero_00511B50() + 0x3B0));

        fl = *(s32 *)(obj + 0x3C);
        b0 = *(f32 *)(hero_00511B50() + 0x3B8);
        b4 = len;
        if (!(fl & 2)) {
            f32 k = 2.0f;

            if (fl & 0x10) {
                k = 20.0f;
            }
            if (hero_00511B50()[0x25E4] == 5) {
                if (k < 23.0f) {
                    k = 23.0f;
                }
            }
            k *= 0.000277777785f;
            func_003BEBF8(&b0, 0.0f, dist * 0.0069444445f);
            func_003BEBF8(&b4, 0.0f, k * dist);
            if (hero_00511B50()[0x25E4] == 5 && *(s32 *)(hero_00511B50() + 0x25CC) == 4) {
                if (b0 < 0.0f) {
                    b0 = 0.0f;
                }
            }
            func_00388880(t20.f, (f32 *)((u8 *)&hero_us + 0x3B0), b4);
            t20.f[2] = b0;
        } else if (*(s32 *)(hero_00511B50() + 0x3C0) != 0) {
            moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
            if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
                *(u128_t *)(hero_00511B50() + 0x90) = t10.q;
            }
            vec_sub_ab(&t20, &t0, (u8 *)&hero_us + 0x80);
            *(u128_t *)(hero_00511B50() + 0x3B0) = t20.q;
        } else {
            t20.q = *(u128_t *)(hero_00511B50() + 0x3B0);
        }
        t30.q = t20.q;
    } else if (mode == 1) {
        moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t0, &t10);
        if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
            *(u128_t *)(hero_00511B50() + 0x90) = t10.q;
        }
        vec_sub_ab(&t20, &t0, (u8 *)&hero_us + 0x80);
        *(u128_t *)(hero_00511B50() + 0x3B0) = t20.q;
    } else if (mode == 2) {
        moby_carry_pose(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x80, hero_00511B50() + 0x90, &t40, &t50);
        moby_pin_apply(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x370, hero_00511B50() + 0x380, &t60, &t70);
        moby_pin_apply(*(void **)(hero_00511B50() + 0x25C0), *(void **)(hero_00511B50() + 0x3C0), hero_00511B50() + 0x390, hero_00511B50() + 0x380, &t80, &t90);
        if (*(s16 *)(hero_00511B50() + 0x226) == 0) {
            s32 s = *(s32 *)(hero_00511B50() + 0x25C4);

            if ((s == 1 || s == 0x1D) && hero_00511B50()[0x25E5] != 0) {
                *(f32 *)(hero_00511B50() + 0x98) = t50.f[2];
            } else if (*(s32 *)(hero_00511B50() + 0x3C4) & 2) {
                *(f32 *)(hero_00511B50() + 0x98) = t70.f[2];
            } else {
                *(f32 *)(hero_00511B50() + 0x98) = t50.f[2];
            }
        }
        if (*(s32 *)(hero_00511B50() + 0x3C4) & 1) {
            if (*(s32 *)(hero_00511B50() + 0x25CC) == 3) {
                tA0.f[0] = func_00388960(*(f32 *)(hero_00511B50() + 0x524)) * 0.45f;
                tA0.f[1] = func_00388978(*(f32 *)(hero_00511B50() + 0x524)) * 0.45f;
                tA0.f[2] = 0.0f;
                vec_add_ab(&tA0, &tA0, &t80);
                if (hero_00511B50()[0x25E4] == 0) {
                    tA0.f[2] += -1.43f;
                } else {
                    tA0.f[2] += -2.5f;
                }
                vec_sub_ab(&t20, &t40, (u8 *)&hero_us + 0x80);
                *(u128_t *)((u8 *)&hero_us + 0x500) = tA0.q;
                *(f32 *)((u8 *)&hero_us + 0x524) = func_00388A28(t60.f[0] - t80.f[0], t60.f[1] - t80.f[1]);
            } else {
                f32 len;

                vec_sub_ab(&t20, &t60, (u8 *)&hero_us + 0x80);
                len = func_00388770(&t20);
                if (len < 0.0001f) {
                    *(u128_t *)(hero_00511B50() + 0x80) = t60.q;
                    qzero(&t20);
                } else if (2.0f < len) {
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~2;
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
                    qzero(&t20);
                }
                vec_add_ba((u8 *)&hero_us + 0x500, (u8 *)&hero_us + 0x500, &t20);
                vec_sub_ab(&tA0, &t20, (u8 *)&hero_us + 0x150);
                if (0.1f < func_00388770(&tA0)) {
                    *(s32 *)(hero_00511B50() + 0x3C4) &= ~1;
                }
            }
        } else {
            vec_sub_ba(&t20, &t40, (u8 *)&hero_us + 0x80);
            t30.q = t20.q;
        }
        *(u128_t *)((u8 *)&hero_us + 0x3B0) = t20.q;
    }
    vec_add_ba((u8 *)&hero_us + 0x100, (u8 *)&hero_us + 0x100, &t20);
    *(f32 *)(hero_00511B50() + 0x10C) = func_003893C8(*(f32 *)(hero_00511B50() + 0x98), old98);
}
/* localdecomp:end func_L01_0050DB78 */
