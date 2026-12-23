#include "common.h"

/* localdecomp:start func_L01_003589B0 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

typedef struct {
    Vec4 v;
    u8 *o;
    s32 pad14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[20];
} S_357DC0;

extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_L01_00446760(S_357DC0 *s, u8 *o, s32 a, f32 f, Vec4 *v);
extern s32 func_003D3CB0(s32 a, s32 b, s32 c, u8 *o, S_357DC0 *s);
extern u8 D_001A4BE0[];

/* Tests the line between two points of the whip with a damage record that pushes along the
   whip's facing and upwards, ignoring the hero, and returns the result of the line test. */
s32 func_L01_003589B0(u8 *moby, s32 from, s32 to, s32 damage_flags, s32 a4, s32 a5, s32 line_mask, f32 f12, f32 f13) {
    Vec4 push;
    S_357DC0 damage;
    u8 *hero;
    u8 *hero_moby;
    s32 result;

    if (*(u16 *)(moby + 52) & 0x100) {
        push.q = *(u128_t *)(moby + 192);
    } else {
        push.f[0] = func_0038D098(*(f32 *)(moby + 248));
        push.f[1] = func_0038D0B0(*(f32 *)(moby + 248));
        push.f[2] = 0.0f;
    }
    func_0038CE20(push.f, push.f, f13);
    push.f[2] = 1.0f;
    push.f[3] = 5627.9248046875f;
    func_L01_00446760(&damage, moby, damage_flags, f12, &push);
    hero = D_001A4BE0;
    damage.b18 = a4;
    damage.b19 = a5;
    damage.h1A = *(u16 *)(moby + 170);
    damage.o = moby;
    /* The hero's collision is removed during the test so the line does not hit him. */
    *(s32 *)(*(u8 **)(hero + 9664) + 152) = 0;
    result = func_003D3CB0(from, to, line_mask, moby, &damage);
    hero_moby = *(u8 **)(hero + 9664);
    *(s32 *)(hero_moby + 152) = *(s32 *)(*(u8 **)(hero_moby + 36) + 16);
    return result;
}
/* localdecomp:end func_L01_003589B0 */

/* localdecomp:start func_L01_00358B00 */
#include "vu0.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x6A];
    f32 f6C;
    u8 pad70[0x80];
} Row_00358B00;
typedef struct {
    u8 pad[0x24];
    u8 *p24;
} T_00358B00;
typedef struct {
    u8 pad[0x18];
    T_00358B00 *p18;
} D_00358B00;

extern u8 D_0014263F[];
extern u8 D_001425C0[];
extern Row_00358B00 D_L01_002C5600_00358B00[];
extern Vec4 D_L01_00284310[];
extern Vec4 D_L01_00284320_00358B00[];
typedef struct {
    u8 p0[0x80];
    Vec4 v80;
    u8 p90[0x128];
    s32 f1B8;
    u8 p1BC[0x2408];
    s32 f25C4;
    u8 p25C8[0x25];
    u8 b25ED;
} H_00358B00;
extern H_00358B00 D_001A4BE0_00358B00;
__asm__(".extern D_001A4BE0_00358B00, 16");
extern u8 *D_L01_001E1A20_00358B00[2];
extern u8 *D_L01_001E1A24_00358B00[2];
extern s32 D_L01_001E1A20;
extern u8 *D_L01_001E1A24;
__asm__(".extern D_L01_001E1A24, 16");
extern u8 *D_L01_001E1A3C_00358B00[1];
extern u8 *D_L01_001E1A40_00358B00[1];
extern u8 D_L01_001E1A60_00358B00[8];
extern Vec4 D_L01_001EAA20[];
extern D_00358B00 D_L01_001EAA00[];
extern u8 D_L01_002B2B00[];
extern u8 *D_L01_00221098[];
extern u8 D_L01_001D66B0[8];
extern s32 D_L01_001DD658;
extern f32 D_L01_001DD650;
extern s32 D_L01_001DD688;
extern s32 D_L01_001DD68C;
__asm__(".extern D_L01_001DD658, 4");
__asm__(".extern D_L01_001DD650, 4");
__asm__(".extern D_L01_001DD688, 4");
__asm__(".extern D_L01_001DD68C, 4");

extern s32 func_0013D3E0(void);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003C2F58(s32, s32, void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00358338(void *, void *, s32, void *, s32, s32);
extern s32 func_L01_003589B0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 f12, f32 f13);
extern void func_L01_003586F8(f32 *);
extern void func_L01_0035AC28(s32, f32 *, Vec4 *, Vec4 *);
extern s32 func_L01_003F2058(void *, void *);
extern void func_L01_003F2278(s32, void *);
extern void func_L01_00404808(void *, void *);
extern void func_L01_0044FD88(void *, void *, s32, s32);
extern void func_L01_004C7D98(void *, void *);
extern u8 *func_L01_004669B0(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_004739D8(void *, void *, s32, f32, s32, s16, s32);
extern void func_L01_00359E10(u8 *);

/* The Plasma Whip's rope step for a frame: places the nine links, hits along them while the hero
   is attacking (sparks, scorch mark, sound and rumble), spawns particles along the links
   according to weapon level, and queues the rope drawing. */
void func_L01_00358B00(u8 *moby) {
    Vec4 v0, v10, v20, v30, v40;
    s32 i = 1, t, ta, tb, col, n;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 level = D_L01_002C5600_00358B00[D_0014263F[0]].b1;
    u8 *particle;
    s32 particle_col;
    u8 **p;
    s32 nin = 19;
    s32 one = 1;
    s32 lim = -1;
    s32 zero = 0;
    s32 below_top_level;
    Vec4 *hit_point;
    f32 *spark_position;
    f32 *e2;
    D_00358B00 *hit_info;
    Vec4 *scorch_position;

    for (; i < 10; i++) {
        s32 skip = 0;
        if (D_L01_001DD658 != 0 && D_001A4BE0_00358B00.f25C4 == nin) {
            skip = zero; if (i <= lim) skip = one;
        }
        if (*(f32 *)(pvars + 0x14) >= D_L01_001DD650 && skip == 0) {
            v0.q = D_L01_00284320_00358B00[i].q;
            func_L01_00358338(D_L01_001E1A24_00358B00[i - 2], D_L01_001E1A24_00358B00[i - 1], 0, &v0, i, D_L01_001E1A20);
        } else {
            func_L01_0044FD88(D_L01_001E1A24_00358B00[i - 2], D_L01_001E1A24_00358B00[i - 1], 0, 0);
        }
    }
    {
    s32 j2, j3;
    if ((D_001A4BE0_00358B00.f25C4 == 19 && D_001A4BE0_00358B00.f1B8 >= 6) ||
        (D_001A4BE0_00358B00.f25C4 == 20 && D_001A4BE0_00358B00.f1B8 >= 18) ||
        *(s32 *)(pvars + 0x20) != 0) {
        hit_point = D_L01_001EAA20;
        hit_info = (D_00358B00 *)((u8 *)hit_point - 0x20);
        scorch_position = (Vec4 *)D_L01_001E1A60_00358B00;
        for (j2 = 1; j2 < 10; j2++) {
            col = 0x10000;
            if ((level == 0 || level == 1)) {
                col = 0x110000;
            } else if (level == 2 || level == 3) {
                col = 0x210000;
            } else if (level >= 4) {
                col = 0x210000;
            }
            func_003C2F58((s32)D_L01_001E1A20_00358B00[j2 - 1], 0, &v0);
            func_003C2F58((s32)D_L01_001E1A20_00358B00[j2], 1, &v10);
            if (D_L01_001E1A24 != 0 && (D_L01_001E1A24[0x34] ^ 1) & 1) {
                if (j2 == 8) {
                    func_003C2F58((s32)D_L01_001E1A3C_00358B00[0], 0, &v20);
                    func_003C2F58((s32)D_L01_001E1A40_00358B00[0], 1, &v30);
                    vec_sub_ab(&v40, &v30, &v20);
                    func_0038CE20(v40.f, &v40, 1.5f);
                    vec_add_ab(&v30, &v40, &v20);
                    func_L01_003589B0(moby, (s32)&v20, (s32)&v30, col, 1, 3, 0, (D_L01_002C5600_00358B00 + D_001425C0[0x7F])->f6C, 0.75f);
                }
                if (func_L01_003589B0(moby, (s32)&v0, (s32)&v10, col, 1, 3, 0, (D_L01_002C5600_00358B00 + D_001425C0[0x7F])->f6C, 0.75f)) {
                    scorch_position->q = hit_point[0].q;
                    v20.q = hit_point[2].q;
                    spark_position = v30.f;
                    for (n = 0; n < 10; n++) {
                        func_0038CDF8(v30.f, ((Vec4 *)((u8 *)D_L01_001E1A24_00358B00 + 0x3c)), (Vec4 *)((u8 *)D_L01_001EAA00 + 0x20), func_003824E0(0.0f, 1.0f));
                        func_L01_003586F8(v30.f);
                    }
                    func_0038CDF8(spark_position, scorch_position, hit_point, func_003824E0(0.0f, 1.0f));
                    if (!(hit_info->p18 != 0 && hit_info->p18->p24 != 0 && hit_info->p18->p24[0x46] == 5)) {
                        func_L01_0035AC28((s32)moby, spark_position, &v20, (Vec4 *)D_L01_001D66B0);
                    }
                    func_003A52A0(6, 0, moby);
                    if (*(s32 *)(pvars + 0x20) == 0) {
                        *(s32 *)(pvars + 0x2C) = func_L01_003F2058(D_L01_002B2B00, 0);
                    }
                }
            }
        }
    }
    if (D_001A4BE0_00358B00.b25ED == 0 && D_L01_001E1A24 != 0 && (D_L01_001E1A24[0x34] ^ 1) & 1) {
        s32 sprite_variant;
        sprite_variant = 0;
        func_L01_004C7D98(&D_001A4BE0_00358B00.v80, &v0);
        if ((level == 0 || level == 1)) {
            below_top_level = level < 4;
        } else if (level == 2 || level == 3) {
            below_top_level = level < 4;
            sprite_variant = 1;
        } else {
            sprite_variant = (level < 4) ^ 1;
            below_top_level = level < 4;
        }
        for (j3 = 2; j3 < 10; j3++) {
            if (D_001A4BE0_00358B00.f25C4 == 19 || D_001A4BE0_00358B00.f25C4 == 20 || *(s32 *)(pvars + 0x20) != 0) {
                for (t = 0; t < 8; t++) {
                    s32 six = 6;
                    particle = 0;
                    if (below_top_level) {
                        func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                        if ((level == 0 || level == 1)) {
                            particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(2, 3) * 5 + 2) / six, func_00382498(0x40, 0x64) | 0x5F404000, 1, 0x4F, 0, 42000.0f, 63000.004f, 0.0f, 1);
                        } else if (level == 2 || level == 3) {
                            particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(2, 3) * 5 + 2) / six, 0x5FC8C8C8, 1, 0x4F, 0, 52500.0f, 73500.0f, 0.0f, 1);
                        }
                    }
                    if (particle != 0) {
                        particle[2] = D_L01_00221098[91][sprite_variant];
                        if (level >= 2) {
                            particle[3] = func_00382468(4) ? 0x48 : 0x44;
                        }
                    }
                    if (!below_top_level) {
                        func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(2, 3) * 5 + 2) / 6, 0, (s32)func_L01_00443A18(2.0f, 3.0f), 0x7F, 0x7F, func_003824E0(0.4f, 0.7f) * 210000.0f, 6300.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = *D_L01_00221098[53];
                        }
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(2, 3) * 5 + 2) / 6, 0x7C0030, (s32)func_L01_00443A18(2.0f, 3.0f), 0x30, 0x30, func_003824E0(0.4f, 0.7f) * 210000.0f * 1.3f, 12600.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = *D_L01_00221098[53];
                        }
                    }
                }
                for (ta = 0; ta < 2; ++ta) {
                    func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                    func_0038CF68(&v0, &v0, func_003824E0(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (func_0013D3E0() % 100 == 0) {
                            func_L01_00466F50(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((func_00382498(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    } else if (!below_top_level) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF0A0A, (s16)((func_00382498(0x78, 0xF0) * 5 + 2) / 6), 0);
                        }
                    }
                }
            } else {
                if (*(s32 *)(pvars + 0x2C) >= 0) {
                    func_L01_003F2278(*(s32 *)(pvars + 0x2C), 0);
                    *(s32 *)(pvars + 0x2C) = -1;
                }
                for (tb = 0; tb < 2; tb++) {
                    f32 fa, fb;
                    particle_col = func_00382498(0x40, 0x64) | 0x5F404000;
                    fa = 0.1f;
                    fb = 0.22f;
                    if (!below_top_level) {
                        particle_col = 0x3F804020;
                        fa = 0.11f;
                        fb = 0.2f;
                    }
                    if (tb == 0 && !below_top_level) {
                        func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(6, 12) * 5 + 2) / 6, particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (particle != 0) {
                            particle[2] = D_L01_00221098[104][func_00382498(0, 3)];
                        }
                    } else {
                        func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, (func_00382498(6, 12) * 5 + 2) / 6, particle_col, 1, 0x3F, 0, fa * 210000.0f, fb * 210000.0f, 0.0f, 1);
                        if (particle != 0) {
                            particle[2] = D_L01_00221098[91][sprite_variant];
                        }
                    }
                    if (!below_top_level) {
                        func_0038CDF8(&v10, &D_L01_00284310[j3], &D_L01_00284320_00358B00[j3], func_003824E0(0.0f, 1.0f));
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, 7, 0, (s32)func_L01_00443A18(2.0f, 3.0f), 0x7F, 0x7F, func_003824E0(0.25f, 0.35f) * 210000.0f, 2100.0f, 0.0f, 6);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = D_L01_00221098[D_L01_001DD688][D_L01_001DD68C];
                        }
                        particle = func_L01_004713C8(&v10, D_L01_001D66B0, 7, 0x7C0030, (s32)func_L01_00443A18(2.0f, 3.0f), 0x30, 0, func_003824E0(0.25f, 0.35f) * 210000.0f * 1.1f, 4200.0f, 0.0f, 0);
                        if (particle != 0) {
                            particle[3] = 0x44;
                            particle[2] = D_L01_00221098[D_L01_001DD688][D_L01_001DD68C];
                        }
                    }
                    if (tb == 0 && level != 4) {
                        func_0038CF68(&v0, &v0, func_003824E0(0.0025f, 0.01f));
                        if ((level == 0 || level == 1)) {
                            n = func_00382468(5) + 1;
                            particle = func_L01_004669B0(0.0f, 0.99f, 0.995f, func_003824E0(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, func_00382498(0x46, 0x96) | 0x404000, 2);
                        } else if (level == 2 || level == 3) {
                            n = func_00382468(5) + 1;
                            particle = func_L01_004669B0(0.0f, 0.99f, 0.995f, func_003824E0(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (particle != 0) {
                                particle[2] = D_L01_00221098[91][sprite_variant];
                            }
                        } else if (!below_top_level) {
                            n = func_00382468(5) + 1;
                            particle = func_L01_004669B0(0.0f, 0.99f, 0.995f, func_003824E0(0.1f, 0.2f) * 210000.0f, &v10, n, &v0, 0x606060, 2);
                            if (particle != 0) {
                                particle[2] = D_L01_00221098[91][sprite_variant];
                            }
                        }
                        if (particle != 0) {
                            particle[3] = func_00382468(3) ? 0x48 : 0x44;
                        }
                    }
                    func_0038CF68(&v0, &v0, func_003824E0(0.0025f, 0.01f));
                    if ((level == 0 || level == 1)) {
                        if (func_0013D3E0() % 100 == 0) {
                            func_L01_00466F50(&v10, &v0, 0, -1.0f, 0.0f);
                        }
                    } else if (level == 2 || level == 3) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((func_00382498(0x78, 0xF0) * 5 + 2) / 6), 1);
                        }
                    } else if (!below_top_level) {
                        if (func_0013D3E0() % 200 == 0) {
                            func_L01_004739D8(&v10, &v0, (func_00382498(0x40, 0x64) << 16) | 0x64004040, func_003824E0(0.1f, 0.2f) * 210000.0f, 0xFF4646, (s16)((func_00382498(0x78, 0xF0) * 5 + 2) / 6), 1);
                        }
                    }
                }
            }
        }
        func_L01_00404808(func_L01_00359E10, moby);
    }
    }
}
/* localdecomp:end func_L01_00358B00 */

LINKER_REMNANT("asm/levels", func_L01_00359E08);

/* localdecomp:start func_L01_00359E10 */
extern u8 D_0014263F[];
typedef struct { u8 b0, b1; u8 pad[0xEE]; } R240_00359E10;
extern R240_00359E10 D_L01_002C5600[];
extern s32 D_L01_001E1A20;
extern s32 *D_L01_001E1A20_00359E10[2];
typedef struct { f32 x, y, z, w; } V4_359E10;
typedef union { u8 b[0x2600]; s32 i[0x980]; } H_359E10;
extern H_359E10 D_001A4BE0_00359E10;
extern V4_359E10 D_L01_00284460[];
extern u8 D_L01_00284320[];
extern f32 func_003824E0(f32, f32);
extern void func_003C2F58(s32, s32, void *);
extern void func_L01_0035B0A0(u8 *);
extern void func_L01_0035A6B0(u8 *, void *, void *);
extern void func_L01_0035A218(u8 *, s32, s32, s32, s32, s32, f32, f32);

/* Draw callback of the whip: draws the scorch marks, scrolls the rope texture, draws a quad for
   each link and a glowing strand through the link ends, plus a jittered second strand from level
   3. */
void func_L01_00359E10(u8 *moby) {
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    u8 *pvars;
    s32 level;
    s32 i, j, k;
    s32 core_color;
    s32 glow_color;
    s32 arc_color;
    f32 half_width, glow_scale;
    f32 jitter, lo;
    f32 scroll;
    s32 **links;

    func_L01_0035B0A0(moby);
    pvars = *(u8 **)(moby + 104);
    scroll = *(f32 *)(pvars + 16) + 0.1f;
    level = ((R240_00359E10 *)(D_0014263F[0] * sizeof(R240_00359E10) + (s32)D_L01_002C5600))->b1;
    *(f32 *)(pvars + 16) = scroll;
    if (scroll >= 4.0f) {
        *(f32 *)(pvars + 16) = scroll - 4.0f;
    }
    links = (s32 **)D_L01_001E1A20_00359E10;
    for (i = 1; i < 10; i++) {
        func_003C2F58((s32)links[i - 1], 0, start);
        func_003C2F58((s32)links[i], 1, end);
        func_L01_0035A6B0(moby, start, end);
    }
    for (j = 0; j < 10; j++) {
        ((u128_t *)D_L01_00284460)[j] = ((u128_t *)D_L01_00284320)[j];
    }
    half_width = func_003824E0(0.03f, 0.05f);
    glow_scale = func_003824E0(3.0f, 5.0f);
    if ((u32)(D_001A4BE0_00359E10.i[0x25C4 / 4] - 0x13) < 2 || *(s32 *)(pvars + 32) != 0) {
        half_width = func_003824E0(0.01f, 0.03f);
        glow_scale = func_003824E0(3.0f, 5.0f);
    }
    func_003C2F58(D_L01_001E1A20, 0, (void *)D_L01_00284460);
    core_color = 0;
    glow_color = 0;
    if (level < 2) {
        core_color = 0x7F7F7F;
        glow_color = 0x2020FF;
    } else if ((u32)(level - 2) < 2) {
        core_color = 0x7F7F7F;
        glow_color = 0xFF8040;
    } else if (level >= 4) {
        core_color = 0xFF0000;
        glow_color = 0xFF1010;
    }
    func_L01_0035A218((u8 *)D_L01_00284460, 9, 0x4F, core_color, glow_color, 0, half_width, glow_scale);
    if (level >= 3) {
        arc_color = 0x2020FF;
        if (level >= 4) {
            arc_color = 0xFF2020;
        }
        jitter = 0.12f;
        if ((u32)(D_001A4BE0_00359E10.i[0x25C4 / 4] - 0x13) < 2 || *(s32 *)(pvars + 32) != 0) {
            jitter = 0.15f;
        }
        lo = -jitter;
        for (k = 0; k < 10; k++) {
            D_L01_00284460[k].x += func_003824E0(lo, jitter);
            D_L01_00284460[k].y += func_003824E0(lo, jitter);
            D_L01_00284460[k].z += func_003824E0(lo, jitter);
        }
        func_L01_0035A218((u8 *)D_L01_00284460, 9, 0x4F, 0x7F7F7F, arc_color, 0, 0.032f, 1.2f);
    }
}
/* localdecomp:end func_L01_00359E10 */

/* localdecomp:start func_L01_0035A190 */
/* Fills a quad packet with a unit square in the y-z plane, its corner texture coordinates from 0
   to 1, no wrap and the default filter. */
void func_L01_0035A190(u8 *quad)
{
    *(unsigned long *)(quad + 128) = 0xFF9000000260;
    *(unsigned long *)(quad + 112) = 0;
    *(f32 *)(quad + 80) = 0.0f;
    *(f32 *)(quad + 84) = 0.0f;
    *(f32 *)(quad + 88) = 1.0f;
    *(f32 *)(quad + 92) = 0.0f;
    *(f32 *)(quad + 96) = 0.0f;
    *(f32 *)(quad + 100) = 1.0f;
    *(f32 *)(quad + 104) = 1.0f;
    *(f32 *)(quad + 108) = 1.0f;
    *(f32 *)(quad + 8) = -1.0f;
    *(f32 *)(quad + 24) = 1.0f;
    *(f32 *)(quad + 40) = -1.0f;
    *(f32 *)(quad + 56) = 1.0f;
    *(f32 *)(quad + 4) = -1.0f;
    *(f32 *)(quad + 36) = 1.0f;
    *(f32 *)(quad + 52) = 1.0f;
    *(f32 *)(quad + 0) = 0.0f;
    *(f32 *)(quad + 16) = 0.0f;
    *(f32 *)(quad + 32) = 0.0f;
    *(f32 *)(quad + 48) = 0.0f;
    *(f32 *)(quad + 12) = 1.0f;
    *(f32 *)(quad + 28) = 1.0f;
    *(f32 *)(quad + 20) = -1.0f;
    *(f32 *)(quad + 44) = 1.0f;
    *(f32 *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035A190 */

/* localdecomp:start func_L01_0035A218 */
#include "vu0.h"
typedef struct {
    Vec4 v[4];
    s32 col[4];
    f32 uv[4][2];
    long f70, f78, f80, f88;
} S_35A218;

extern u8 D_L01_001E29C0_0035A218[];
extern s32 D_L01_001DD690;
extern s32 D_L01_001DD694;
__asm__(".extern D_L01_001DD690, 4");
__asm__(".extern D_L01_001DD694, 4");
extern long func_00389598(s32);
extern void func_L01_0035A190_0035A218(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0();

/* Draws a strand through a list of points as camera-facing quads: a narrow textured core and a
   glow glow_scale times as wide with a scrolling texture, both fading out over the last segment. */
void func_L01_0035A218(u8 *points, s32 point_count, s32 alpha_fix, s32 core_color, s32 glow_color, s32 a5, f32 half_width, f32 glow_scale) {
    Vec4 along, to_camera, side, v3;
    S_35A218 core;
    S_35A218 glow;
    Vec4 core_edge, glow_edge;
    s32 i;
    f32 u0, u1;

    core.f78 = func_00389598(D_L01_001DD690);
    core.f80 = 0xFF9000000260;
    core.f88 = ((long)alpha_fix << 32) | 0x68;
    core.col[3] = core_color;
    core.col[2] = core_color;
    core.col[1] = core_color;
    core.col[0] = core_color;
    core.f70 = 0;
    func_L01_0035A190_0035A218(&core);
    core.uv[0][0] = 0.0f;
    core.uv[0][1] = 0.0f;
    core.uv[1][0] = 0.0f;
    core.uv[1][1] = 1.0f;
    core.uv[2][0] = 1.0f;
    core.uv[2][1] = 0.0f;
    core.uv[3][0] = 1.0f;
    core.uv[3][1] = 1.0f;
    glow.f78 = func_00389598(D_L01_001DD690);
    glow.f80 = 0xFF9000000260;
    glow.col[3] = glow_color;
    glow.col[2] = glow_color;
    glow.col[1] = glow_color;
    glow.col[0] = glow_color;
    glow.f70 = 0;
    glow.f88 = ((long)(alpha_fix / 3) << 32) | 0x68;
    func_L01_0035A190_0035A218(&glow);
    core_edge.q = 0;
    glow_edge.q = 0;
    glow.uv[0][0] = 0.0f;
    glow.uv[0][1] = 0.0f;
    glow.uv[1][0] = 0.0f;
    glow.uv[1][1] = 1.0f;
    glow.uv[2][0] = 0.33f;
    glow.uv[2][1] = 0.0f;
    glow.uv[3][0] = 0.33f;
    glow.uv[3][1] = 1.0f;
    core_edge.f[3] = 1.0f;
    glow_edge.f[3] = 1.0f;
    core_edge.f[2] = half_width;
    glow_edge.f[2] = half_width * glow_scale;
    vec_sub_ba(&along, points + 16, points);
    func_0038CF68(&along, &along, 1.0f);
    vec_sub_ba(&to_camera, D_L01_001E29C0_0035A218, points);
    func_0038CE90(&side, &to_camera, &along);
    func_0038CF68(&side, &side, 1.0f);
    func_0038CE90(&to_camera, &along, &side);
    core.v[0].q = core_edge.q;
    v3.q = *(u128_t *)points;
    func_0038CE20(core.v[1].f, &core.v[0], -1.0f);
    func_0038D028(&core.v[0], &core.v[0], &along);
    func_0038D028(&core.v[1], &core.v[1], &along);
    glow.v[0].q = glow_edge.q;
    func_0038CE20(glow.v[1].f, &glow.v[0], -1.0f);
    func_0038D028(&glow.v[0], &glow.v[0], &along);
    func_0038D028(&glow.v[1], &glow.v[1], &along);
    for (i = 1; i < point_count; i++) {
        core.v[2].q = core_edge.q;
        func_0038CE20(core.v[3].f, &core.v[2], -1.0f);
        glow.v[2].q = glow_edge.q;
        func_0038CE20(glow.v[3].f, &glow.v[2], -1.0f);
        vec_sub_ab(&along, points + i * 16 + 16, points + i * 16);
        func_0038CF68(&along, &along, 1.0f);
        vec_sub_ab(&to_camera, D_L01_001E29C0_0035A218, points + i * 16);
        func_0038CE90(&side, &to_camera, &along);
        func_0038CF68(&side, &side, 1.0f);
        func_0038CE90(&to_camera, &along, &side);
        v3.q = *(u128_t *)(points + i * 16);
        func_0038D028(&core.v[2], &core.v[2], &along);
        func_0038D028(&core.v[3], &core.v[3], &along);
        func_0038D028(&glow.v[2], &glow.v[2], &along);
        func_0038D028(&glow.v[3], &glow.v[3], &along);
        if (i == point_count - 1) {
            core.col[2] = 0;
            core.col[3] = 0;
            glow.col[2] = 0;
            glow.col[3] = 0;
        }
        core.f78 = func_00389598(D_L01_001DD694);
        core.f88 = ((long)alpha_fix << 32) | 0x68;
        core.f78 = func_00389598(0x2B);
        func_003D2DA0(&core, 0, 0);
        func_003D2DA0(&glow, 0, 0);
        u0 = i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        glow.uv[0][0] = u0;
        glow.uv[2][0] = u1;
        glow.uv[1][0] = u0;
        glow.uv[3][0] = u1;
        core.v[0].q = core.v[2].q;
        core.v[1].q = core.v[3].q;
        glow.v[0].q = glow.v[2].q;
        glow.v[1].q = glow.v[3].q;
    }
}
/* localdecomp:end func_L01_0035A218 */

/* localdecomp:start func_L01_0035A6B0 */
typedef struct { f32 u, v; } UV_0035A6B0;
typedef struct { vu0_v4 p[4]; s32 c[4]; UV_0035A6B0 uv[4]; u8 p70[0x20]; } Q_0035A6B0;
typedef struct { u8 p0[0x10]; f32 f10; } S_0035A6B0;
extern u8 D_0014263F[];
extern R240_00359E10 D_L01_002C5600[];
extern H_359E10 D_001A4BE0_00359E10;
extern u8 D_L01_001E29C0_0035A6B0[];
extern s32 D_L01_001DD698;
extern s32 D_L01_001DD69C;
extern f32 D_L01_001DD6A0;
extern f32 D_L01_001DD6A4;
extern s32 D_L01_001DD6A8;
__asm__(".extern D_L01_001DD698, 4");
__asm__(".extern D_L01_001DD69C, 4");
__asm__(".extern D_L01_001DD6A0, 4");
__asm__(".extern D_L01_001DD6A4, 4");
__asm__(".extern D_L01_001DD6A8, 4");
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_003D2DA0();

/* Draws one link of the whip rope from start to end as two camera-facing quads, a wide one and a
   half-width one over it, with colors and width by weapon level and attack state. */
void func_L01_0035A6B0(u8 *moby, void *start_point, void *end_point) {
    extern void func_003D93B0(void *, s32, s32, s32);
    vu0_v4 ca;
    vu0_v4 cb;
    vu0_v4 *start;
    vu0_v4 *end;
    Q_0035A6B0 quad;
    vu0_v4 start_side;
    vu0_v4 end_side;
    vu0_v4 direction;
    vu0_v4 t;
    vu0_v4 u;
    S_0035A6B0 *pvars;
    R240_00359E10 *weapon_row;
    s32 level;
    s32 small;
    s16 flag;
    s32 i;
    f32 half_width;

    weapon_row = &D_L01_002C5600[D_0014263F[0]];
    ca = *(vu0_v4 *)start_point;
    start = &ca;
    cb = *(vu0_v4 *)end_point;
    end = &cb;
    pvars = *(S_0035A6B0 **)(moby + 0x68);
    level = weapon_row->b1;
    if ((u32)(D_001A4BE0_00359E10.i[0x25C4 / 4] - 0x13) >= 2) {
        if (!(small = (level < 4))) {
            half_width = 0.06f;
            goto wdone;
        }
    } else {
        if (!(small = (level < 4))) {
            half_width = 0.09f;
            goto wdone;
        }
    }
    half_width = 0.12f;
wdone:
    D_L01_001DD6A4 = D_L01_001DD6A0 = half_width;
    if (level == 0 || level == 1) {
        D_L01_001DD698 = 0x5F204080;
        D_L01_001DD69C = 0x5F202080;
    } else if (level == 2 || level == 3) {
        D_L01_001DD69C = D_L01_001DD698 = 0x5F804020;
    } else if (!small) {
        D_L01_001DD69C = D_L01_001DD698 = 0x7F000000;
    }
    flag = small;
    func_003D93B0(&quad, D_L01_001DD6A8, small, 0x80);
    quad.c[3] = D_L01_001DD698;
    quad.c[2] = D_L01_001DD698;
    quad.c[1] = D_L01_001DD698;
    quad.c[0] = D_L01_001DD698;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= pvars->f10;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&direction, start, end);
    func_0038CF68(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, D_L01_001E29C0_0035A6B0);
    vec_sub_ba(&end_side, end, D_L01_001E29C0_0035A6B0);
    func_0038CE90(&start_side, &start_side, &direction);
    func_0038CF68(&start_side, &start_side, D_L01_001DD6A0);
    func_0038CE90(&end_side, &end_side, &direction);
    func_0038CF68(&end_side, &end_side, D_L01_001DD6A4);
    vec_sub_ba(&u, start, &start_side);
    t = u;
    quad.p[0] = t;
    vec_add_ba(&u, start, &start_side);
    t = u;
    quad.p[1] = t;
    vec_sub_ba(&u, end, &end_side);
    t = u;
    quad.p[2] = t;
    vec_add_ba(&u, end, &end_side);
    t = u;
    quad.p[3] = t;
    func_003D2DA0(&quad, 0, 0);

    func_003D93B0(&quad, 0xE, flag, 0x80);
    quad.c[3] = D_L01_001DD69C;
    quad.c[2] = D_L01_001DD69C;
    quad.c[1] = D_L01_001DD69C;
    quad.c[0] = D_L01_001DD69C;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= pvars->f10;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vec_sub_ba(&direction, start, end);
    func_0038CF68(&direction, &direction, 1.0f);
    vec_sub_ba(&start_side, start, D_L01_001E29C0_0035A6B0);
    vec_sub_ba(&end_side, end, D_L01_001E29C0_0035A6B0);
    func_0038CE90(&start_side, &start_side, &direction);
    func_0038CF68(&start_side, &start_side, D_L01_001DD6A0 * 0.5f);
    func_0038CE90(&end_side, &end_side, &direction);
    func_0038CF68(&end_side, &end_side, D_L01_001DD6A4 * 0.5f);
    vec_sub_ba(&u, start, &start_side);
    t = u;
    quad.p[0] = t;
    vec_add_ba(&u, start, &start_side);
    t = u;
    quad.p[1] = t;
    vec_sub_ba(&u, end, &end_side);
    t = u;
    quad.p[2] = t;
    vec_add_ba(&u, end, &end_side);
    t = u;
    quad.p[3] = t;
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L01_0035A6B0 */

/* localdecomp:start func_L01_0035AB50 */
/* Ported from rac2-decomp rac2-decomp/src/levels/shared/L00_003EA0E0.c:145-165. */

/* Fills a quad packet with a unit square in the y-z plane (no texture coordinates), no wrap and
   the default filter. */
void func_L01_0035AB50(char *quad)
{
    *(long *)(quad + 112) = 0;
    *(float *)(quad + 8) = -1.0f;
    *(float *)(quad + 24) = 1.0f;
    *(float *)(quad + 40) = -1.0f;
    *(float *)(quad + 56) = 1.0f;
    *(float *)(quad + 4) = -1.0f;
    *(float *)(quad + 36) = 1.0f;
    *(float *)(quad + 52) = 1.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 20) = -1.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035AB50 */

/* localdecomp:start func_L01_0035ABB8 */
/* Fills a quad packet with a square standing on its local origin, from z 0 to 2 and y -1 to 1,
   with no wrap and the default filter. */
void func_L01_0035ABB8(char *quad)
{
    *(long *)(quad + 112) = 0L;
    *(int *)(quad + 8) = 0;
    *(float *)(quad + 24) = 2.0f;
    *(int *)(quad + 40) = 0;
    *(float *)(quad + 4) = -1.0f;
    *(float *)(quad + 36) = 1.0f;
    *(float *)(quad + 52) = 1.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 56) = 2.0f;
    *(float *)(quad + 20) = -1.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0035ABB8 */

/* localdecomp:start func_L01_0035AC28 */
typedef struct {
    f32 f[36];
} Pk_35AC28_0035AC28;

typedef struct {
    Vec4 a;
    Vec4 b;
    Vec4 pos[2];
    u8 pad40[0x20];
    Pk_35AC28_0035AC28 pk[8];
    s32 r[4];
    f32 vel[4];
    f32 off[4];
    s32 x510, x514, x518, x51C;
    u8 pad520[0x10];
} Rec_35AC28_0035AC28;

extern Rec_35AC28_0035AC28 D_L01_00284500_0035AC28[];
extern void func_L01_0035ABB8_0035AC28(char *packet);
extern f32 func_003824E0(f32, f32);
extern s32 func_0013D3E0(void);

/* Leaves a scorch mark at position in the first free of 25 slots: two randomly sized upright
   flames around the point, with their scroll speeds, plus the vectors for the mark under them. */
void func_L01_0035AC28(s32 unused, f32 *pos, Vec4 *normal, Vec4 *b) {
    int slot, flame;
    Rec_35AC28_0035AC28 *mark;
    Rec_35AC28_0035AC28 *marks = D_L01_00284500_0035AC28;
    f32 f, g;
    char *p;

    for (slot = 0; slot < 25; slot++) {
        mark = &marks[slot];
        if (mark->x514 != 0)
            continue;
        for (flame = 0; flame < 2; flame++) {
            p = (char *)mark + flame * 0x90;
            func_L01_0035ABB8_0035AC28((char *)mark + (flame * 0x90 + 0x2A0));
            func_L01_0035ABB8_0035AC28((char *)mark + (flame * 0x90 + 0x60));
            f = func_003824E0(0.3f, 0.5f);
            ((f32 *)(p + 0x60))[1] *= f;
            ((f32 *)(p + 0x60))[5] *= f;
            ((f32 *)(p + 0x60))[9] *= f;
            ((f32 *)(p + 0x60))[13] *= f;
            g = func_003824E0(0.2f, 1.3f);
            ((f32 *)(p + 0x60))[6] *= g;
            ((f32 *)(p + 0x60))[14] *= g;
            ((f32 *)(p + 0x60))[5] *= 0.4f;
            ((f32 *)(p + 0x60))[13] *= 0.4f;
            mark->pos[flame].f[0] = pos[0] + func_003824E0(-0.1f, 0.1f);
            mark->pos[flame].f[1] = pos[1] + func_003824E0(-0.1f, 0.1f);
            mark->pos[flame].f[2] = pos[2];
            mark->pos[flame].f[3] = 1.0f;
            mark->vel[flame] = func_003824E0(-0.03f, -0.01f);
            mark->off[flame] = func_003824E0(-7.99f, 0.0f);
            mark->r[flame] = func_0013D3E0() % 2;
        }
        mark->x510 = 0;
        mark->x514 = 1;
        mark->x518 = 0;
        mark->x51C = 0;
        mark->b.q = b->q;
        mark->a.q = normal->q;
        return;
    }
}
/* localdecomp:end func_L01_0035AC28 */

/* localdecomp:start func_L01_0035AEB8 */
extern u8 D_L01_00284500[];
extern void func_L01_004CAB30(void *, void *);
extern void func_L01_004482A0(f32 *, f32, f32 *, f32, f32, f32);
extern s32 func_0038CAD0(s32 *);

/* Updates the 25 scorch marks: scrolls the flames' textures, grows each mark's strength to 0.5,
   holds it for 50 frames, then fades it to 0 and frees the slot. */
void func_L01_0035AEB8(void)
{
    int slot, flame;
    char *mark;
    float *scroll, *scroll_speed, value, cur;

    char *base = (char *)D_L01_00284500;

    for (slot = 0; slot < 25; slot++) {
        mark = (char *)(slot * 0x530 + (int)base);
        if (*(int *)(mark + 0x514) != 1)
            continue;
        scroll_speed = (float *)(mark + 0x4f0);
        scroll = (float *)(mark + 0x500);
        for (flame = 0; flame < 2; flame++) {
            func_L01_004CAB30(mark + 0x20 + flame * 16, mark + 0x20 + flame * 16);
            cur = scroll[flame];
            value = cur + scroll_speed[flame];
            scroll[flame] = value;
            if (value <= -8.0f)
                scroll[flame] = value + 8.0f;
        }
        if (*(int *)(mark + 0x518) == 0) {
            func_L01_004482A0((float *)(mark + 0x510), 0.5f, (float *)(mark + 0x51c), 0.0024f, 0.00024000001f, 0.024f);
            cur = *(float *)(mark + 0x510);
            if (cur == 0.5f) {
                *(int *)(mark + 0x518) = 2;
                *(int *)(mark + 0x520) = 50;
            }
        } else if (*(int *)(mark + 0x518) == 1) {
            func_L01_004482A0((float *)(mark + 0x510), 0.0f, (float *)(mark + 0x51c), 0.0024f, 0.00024000001f, 0.024f);
            cur = *(float *)(mark + 0x510);
            if (cur == 0.0f)
                *(int *)(mark + 0x514) = 0;
        } else if (func_0038CAD0((int *)(mark + 0x520))) {
            *(int *)(mark + 0x518) = 1;
        }
    }
}
/* localdecomp:end func_L01_0035AEB8 */

/* localdecomp:start func_L01_0035B0A0 */
#include "vu0.h"
typedef struct {
    u8 pad00;
    u8 level;
    u8 pad02[0xEE];
} WhipWeaponRow_0035B0A0;
typedef struct {
    vu0_v4 vertex[4];
    s32 color[4];
    f32 uv[8];
    long wrap, texture, filter, blend;
} WhipFlameQuad_0035B0A0;
typedef struct {
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 position[2];
    u8 pad40[0x20];
    WhipFlameQuad_0035B0A0 model[4];
    WhipFlameQuad_0035B0A0 draw[4];
    s32 flip[4];
    f32 scroll_speed[4];
    f32 scroll[4];
    f32 strength;
    s32 active;
    s32 phase;
    f32 rate;
    s32 hold;
    u8 pad524[0xC];
} WhipFlame_0035B0A0;

extern u8 D_001425C0[];
extern WhipWeaponRow_0035B0A0 D_L01_002C5600_0035B0A0[];
extern WhipFlame_0035B0A0 D_L01_00284500_0035B0A0[];
extern vu0_v4 D_L01_001E29C0_0035B0A0;
extern void func_L01_0035B5A0(s32, f32 *, f32 *, s32, f32);
extern long func_00389598(s32);
extern void func_003C5180_0035B0A0(void *, f32 *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(f32 *, void *, f32);
extern void func_003D2DA0_0035B0A0(WhipFlameQuad_0035B0A0 *, void *, s32);

/* The Plasma Whip uses three upgrade bands. Its two upper bands share this glow. */
static __inline__ s32 whip_flame_color(s32 level, s32 base, s32 middle, s32 final)
{
    s32 color = base;
    if (level == 2 || level == 3) {
        color = middle;
    } else if (level >= 4) {
        color = final;
    }
    return color;
}

/* Draws the active scorch marks: two decals on the surface and two camera-facing flame quads per
   mark, colored by the whip's level and faded with the mark's strength. */
void func_L01_0035B0A0(u8 *moby)
{
    struct { vu0_v4 forward, right, up, translation; } facing;
    vu0_v4 to_camera;
    vu0_v4 surface;
    WhipFlame_0035B0A0 *mark;
    s32 alpha;
    s32 i;
    s32 layer;
    s32 level;
    s32 rgb;

    level = (D_001425C0[0x7F] + D_L01_002C5600_0035B0A0)->level;
    rgb = whip_flame_color(level, 0x103080, 0x803010, 0x803010);
    for (i = 0; i < 25; i++) {
        mark = &D_L01_00284500_0035B0A0[i];
        if (mark->active != 1) {
            continue;
        }
        if (mark->phase == 1) {
            alpha = (s32)(mark->strength * 64.0f * 2.0f);
        } else {
            alpha = 0x40;
        }
        func_L01_0035B5A0((s32)moby, (f32 *)mark->position, (f32 *)mark,
                          rgb + (s32)((u32)alpha << 24), 0.35f);
        func_L01_0035B5A0((s32)moby, (f32 *)mark->position, (f32 *)mark,
                          (s32)((u32)alpha << 24) | 0xFFFFFF, 0.075f);
        for (layer = 0; layer < 2; ++layer) {
            mark->draw[layer].texture = func_00389598(0x17);
            /* Alternate the GS blend source between the two quads. */
            mark->draw[layer].blend = ((long)(layer % 2 + 1) << 2) | 0x8000000040L;
            mark->draw[layer].filter = 0xFF9000000260L;
            mark->draw[layer].wrap = 0;
            mark->draw[layer].color[2] = rgb + (s32)((u32)alpha << 24);
            mark->draw[layer].color[0] = rgb + (s32)((u32)alpha << 24);
            mark->draw[layer].color[3] = rgb;
            mark->draw[layer].color[1] = rgb;
            if (mark->flip[layer] != 0) {
                mark->draw[layer].uv[0] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[1] = 0.0f;
                mark->draw[layer].uv[2] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[3] = 0.0f;
                mark->draw[layer].uv[4] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[5] = 1.0f;
                mark->draw[layer].uv[6] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[7] = 1.0f;
            } else {
                mark->draw[layer].uv[0] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[1] = 1.0f;
                mark->draw[layer].uv[2] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[3] = 1.0f;
                mark->draw[layer].uv[4] = mark->scroll[layer] + 0.0f;
                mark->draw[layer].uv[5] = 0.0f;
                mark->draw[layer].uv[6] = mark->scroll[layer] + 1.0f;
                mark->draw[layer].uv[7] = 0.0f;
            }
            vec_sub_ab(&to_camera, &D_L01_001E29C0_0035B0A0, &mark->position[layer]);
            func_003C5180_0035B0A0(&mark->position[layer], &surface.x, 1);
            func_0038CF68(&facing.forward, &to_camera, 1.0f);
            func_0038CE90(&facing.right, &facing.forward, &surface);
            func_0038CF68(&facing.right, &facing.right, 1.0f);
            func_0038CE90(&facing.up, &facing.right, &facing.forward);
            facing.translation.x = mark->position[layer].x;
            facing.translation.y = mark->position[layer].y;
            facing.translation.z = mark->position[layer].z;
            facing.translation.w = 1.0f;
            if (mark->phase == 1) {
                func_0038CE20((f32 *)&mark->draw[layer].vertex[0], &mark->model[layer].vertex[0], 0.5f);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[1], &mark->model[layer].vertex[1], 0.5f);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[2], &mark->model[layer].vertex[2], 0.5f);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[3], &mark->model[layer].vertex[3], 0.5f);
            } else {
                func_0038CE20((f32 *)&mark->draw[layer].vertex[0], &mark->model[layer].vertex[0], mark->strength);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[1], &mark->model[layer].vertex[1], mark->strength);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[2], &mark->model[layer].vertex[2], mark->strength);
                func_0038CE20((f32 *)&mark->draw[layer].vertex[3], &mark->model[layer].vertex[3], mark->strength);
            }
            func_003D2DA0_0035B0A0(&mark->draw[layer], &facing, 0);
        }
    }
}
/* localdecomp:end func_L01_0035B0A0 */

/* localdecomp:start func_L01_0035B5A0 */
typedef struct {
    f32 m[4][4];
    s32 c40, c44, c48, c4C;
    s32 x50, x54, x58;
    f32 x5C, x60;
    s32 x64;
    f32 x68, x6C;
    long x70, x78, x80, x88;
    f32 r[4][4];
    f32 rot[4];
} S_35A8A0;

extern void func_L01_0035AB50_0035B5A0(S_35A8A0 *);
extern long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(f32 *);
extern void func_0038D328(f32 *, f32 *);
extern void func_003D2DA0(S_35A8A0 *, f32 *, s32);

/* Draws a flat textured quad of the given color and size at position, turned to lie along the
   direction given as the surface normal. */
void func_L01_0035B5A0(s32 unused, f32 *position, f32 *normal, s32 color, f32 scale) {
    S_35A8A0 quad;

    func_L01_0035AB50_0035B5A0(&quad);
    quad.x50 = 0;
    quad.x5C = 1.0f;
    quad.x60 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    quad.x54 = 0;
    quad.x58 = 0;
    quad.x64 = 0;
    quad.x78 = func_00389598(11);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    quad.rot[3] = 0.0f;
    quad.rot[2] = func_0038D160(normal[0], normal[1]);
    quad.rot[1] = -func_0038D160(func_0038CED8(normal), normal[2]);
    quad.rot[0] = 0.0f;
    func_0038D328(quad.r[0], quad.rot);
    quad.r[3][3] = 1.0f;
    quad.r[3][0] = position[0];
    quad.r[3][1] = position[1];
    quad.r[3][2] = position[2];
    func_0038CE20(quad.m[0], quad.m[0], scale);
    func_0038CE20(quad.m[1], quad.m[1], scale);
    func_0038CE20(quad.m[2], quad.m[2], scale);
    func_0038CE20(quad.m[3], quad.m[3], scale);
    func_003D2DA0(&quad, quad.r[0], 0);
}
/* localdecomp:end func_L01_0035B5A0 */
