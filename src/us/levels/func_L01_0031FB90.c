#include "common.h"

/* NTSC-U counterpart of func_L01_00320088 (src/levels/shared/L01_0031E788.c).
 * The two effect timers take the random frame count directly on this disc. */
/* localdecomp:start func_L01_0031FB90 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xBD8];
    u8 *lockTarget;
    u8 padBDC[0x1210 - 0xBDC];
    s32 fireButton;
    u8 pad1214[0x1220 - 0x1214];
    s32 handTicks;
    u8 pad1224[0x1430 - 0x1224];
    u8 *target;
    u8 pad1434[0x16B0 - 0x1434];
    s32 f16B0;
    u8 pad16B4[0x16D4 - 0x16B4];
    s32 f16D4;
    s32 f16D8;
    u8 pad16DC[0x25C0 - 0x16DC];
    u8 *moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[3];
    u8 noFiring;
    u8 pad25EE[0x28BC - 0x25EE];
    s32 aimingWait;
} Hero_0031FB90;
extern Hero_0031FB90 D_001A4BE0;
extern u8 D_001425C0[];
extern u8 D_L01_002C5640[];
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 pad40[4];
    s32 w44;
    u8 pad48[8];
    s32 w50;
    s32 w54;
} Vars_0031FB90;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31[0x11];
    u8 b42;
    u8 b43;
    u8 pad44[0x1C];
    u8 b60;
    u8 pad61[7];
    Vars_0031FB90 *vars;
    u8 pad6C[0x10];
    s16 h7C;
    u8 pad7E[0x2C];
    u16 oclass;
} Moby_0031FB90;
typedef struct {
    vu0_q dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 damage;
    s32 w20;
} Query_0031FB90;
typedef struct {
    s32 a;
    s32 b;
} Filter_0031FB90;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
} Row_0031FB90;

__asm__(".extern D_L01_001DC9B4, 4");
__asm__(".extern D_L01_001DC98C, 4");
__asm__(".extern D_L01_001DC980, 4");
__asm__(".extern D_L01_001DC9C4, 4");
__asm__(".extern D_L01_001DC9CC, 4");
__asm__(".extern D_L01_001DC97C_0031FB90, 4");
__asm__(".extern D_L01_001DC9B0, 4");
__asm__(".extern D_L01_001DC9C8, 4");
__asm__(".extern D_L01_001DC984_0031FB90, 4");
extern s32 D_L01_001DC9B4;
extern s32 D_L01_001DC98C;
extern s32 D_L01_001DC980;
extern s32 D_L01_001DC9C4;
extern s32 D_L01_001DC9CC;
extern s32 D_L01_001DC97C_0031FB90;
extern s32 D_L01_001DC9B0;
extern s32 D_L01_001DC9C8;
extern f32 D_L01_001DC984_0031FB90;
extern s32 D_L01_001E1830_0031FB90;
extern s32 D_L01_001E1828_0031FB90;
extern f32 D_L01_001E182C_0031FB90;
extern f32 D_L01_001E18A0_0031FB90;
extern s32 D_L01_001E18A4_0031FB90;
extern s32 D_L01_001DFBC0_0031FB90;
extern u16 D_001A82EC[];
extern u8 D_001A30B0[];
extern vu0_v4 D_L01_001E2A60_0031FB90[];
extern Filter_0031FB90 D_L01_001DC9D0[];
extern u8 D_L01_002AE990[];
typedef struct {
    u8 b[320];
} E320_0031FB90;
typedef struct {
    u8 b[160];
} E160_0031FB90;
extern vu0_v4 D_L01_00276B20_0031FB90[][20];
extern vu0_v4 D_L01_00276DA0_0031FB90[][10];
extern vu0_v4 D_L01_00276A40_0031FB90[];
extern vu0_v4 D_L01_00276AB0_0031FB90[];
extern u8 *D_L01_001E1838_0031FB90[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1858_0031FB90[] __attribute__((section(".sdata")));
extern s32 D_L01_001E1878_0031FB90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1880_0031FB90[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001EAAA0_0031FB90;
extern u8 D_001A4C60[];
extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;

extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382468(s32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_0038CAD0(s32);
extern s32 fe_func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void fe_func_0038CF68(void *, s32, f32);
extern s32 fe_func_003A52A0(s32, s32, void *);

static __inline__ void stop_sound(Moby_0031FB90 *m, Vars_0031FB90 *vars)
{
    extern void fe_func_003A4F28(s32);
    u8 *slot;
    if (vars->w50 != -1) {
        slot = D_001A30B0 + vars->w50 * 0x80;
        if (*(Moby_0031FB90 **)(slot + 0xDC) == m && slot[0xD0] != 0) {
            fe_func_003A4F28(vars->w50);
        }
    }
    vars->w50 = -1;
}

void func_L01_0031FB90(Moby_0031FB90 *m)
{
    extern void func_L01_00321BD0(Moby_0031FB90 *);
    extern s32 func_L01_00417F60(s32, s32);
    extern s32 func_L01_004FC518(s32, s32);
    extern void func_L01_00441E00(void *, s32, s32, s32, s32);
    extern void fe_func_003C2F58(void *, s32, void *);
    extern s32 func_L01_00421FE0(s32);
    extern u8 *func_L01_0044D930(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void func_L01_003F0338(s32, s32);
    extern s32 func_L01_004B6C68(void);
    extern s32 func_L01_0050DA08(s32);
    extern void func_L01_00322A80(void *, void *, f32);
    extern void fe_func_003C3A10(void *, s32, s32, s32);
    extern s32 func_L01_004A6D20(void *, s32);
    extern void fe_func_0038D890(void *, void *, void *, f32);
    extern void func_L01_004420D0(f32 *, void *, void *, void *, void *, f32);
    extern void fe_func_00382580(void *, f32, f32);
    extern void func_L01_004026A0(void *, void *);
    extern void func_L01_00321CB8(u8 *);
    extern void func_L01_00321E98(u8 *);
    extern s32 fe_func_0038CBA0(void *, s32);
    extern u8 *func_L01_0044CF68(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *,
                                 s32, s32, s32);
    extern s32 func_L01_00321BA0(Moby_0031FB90 *);
    extern s32 func_L01_00321A88(u8 *);
    extern s32 func_L01_00321C80(void);
    extern void func_L01_003213A8(Moby_0031FB90 *, s32);
    extern void func_L01_004E6A08(s32);
    extern s32 func_L01_003F0118(void *, s32);
    extern s32 func_L01_0050D8F8(s32, s32);
    extern f32 fe_func_0038CEA8(void *);
    extern void func_L01_00321108(u8 *);
    extern void func_L01_00321580(u8 *);
    extern void func_L01_00321210(u8 *);
    extern u8 *func_L01_0034DAA0(s32, s32, void *, void *, s32);
    extern s32 fe_func_003D4D00(void *, f32, s32, void *, s32);
    Vars_0031FB90 *vars = m->vars;
    vu0_v4 at;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 count;
    s32 level;
    u8 *beam;
    f32 grow;
    s32 i, j, k2, k4, k5;

    level = ((Row_0031FB90 *)((s32)D_L01_002C5640 + D_001425C0[0x47] * 0xF0))->level;
    if (level == 0) {
        D_L01_001DC98C = 30;
        D_L01_001DC980 = 3;
    } else if (level == 1) {
        D_L01_001DC98C = 30;
        D_L01_001DC980 = 4;
    } else if (level == 2) {
        D_L01_001DC98C = 35;
        D_L01_001DC980 = 5;
    } else if (level == 3) {
        D_L01_001DC98C = 35;
        D_L01_001DC980 = 6;
    } else if (level >= 4) {
        D_L01_001DC98C = 40;
        D_L01_001DC980 = 7;
    }
    if (D_L01_001DC9B4 != 0) {
        D_L01_001DC980 = 1;
    }
    if (m->state == 0) {
        m->b30 = 0xFF;
        D_L01_001E1830_0031FB90 = 0;
        m->state = 1;
        D_L01_001DC9C4 = 0x7F40FF40;
        func_L01_00321BD0(m);
    }
    if (D_001A82EC[0] == 0 && ((Row_0031FB90 *)((s32)D_L01_002C5640 + D_001425C0[0x47] * 0xF0))->level == 0) {
        func_L01_00417F60(0xCA4, 0x67);
    }
    if (D_L01_001DC9CC >= 8) {
        func_L01_00417F60(0x1519, 0x124);
        D_L01_001DC9CC = 0;
    }
    if (D_001A4BE0.state == 1) {
        func_L01_004FC518(0x1D, 1);
    }
    if (m->b42 == m->b43 && (m->b60 & 2)) {
        func_L01_00441E00(m, 1, 0, 2, 0);
    }
    {
        s32 lv = ((Row_0031FB90 *)((s32)D_L01_002C5640 + D_001425C0[0x47] * 0xF0))->level;
        if (lv == 2) {
            m->h7C = 3;
        } else if (lv == 1) {
            m->h7C = 1;
        } else if ((u32)lv > 2) {
            m->h7C = 7;
        }
    }
    fe_func_003C2F58(m, 0, &at);
    *(vu0_q *)&vars->v10 = *(vu0_q *)&at;
    if (D_L01_001DC97C_0031FB90 != -1) {
        func_L01_00421FE0(D_L01_001DC97C_0031FB90);
        D_L01_001DC97C_0031FB90 = -1;
    }
    if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
        *(vu0_q *)&vars->v30 = *(vu0_q *)D_L01_001E2A60_0031FB90;
    } else {
        *(vu0_q *)&vars->v30 = *(vu0_q *)(D_001A4BE0.moby + 0xC0);
    }
    beam = func_L01_0044D930(&vars->v10, &vars->v30, 0.34906584f, 0.95993108f, 10.0f, 0.78539819f,
                             0.61086524f, 1);
    if (D_L01_001E1830_0031FB90 == 0) {
        if (vars->w54 >= 0) {
            func_L01_003F0338(vars->w54, 0);
            vars->w54 = -1;
        }
        stop_sound(m, vars);
    }
    if (D_L01_001D6694 == 6) {
        stop_sound(m, vars);
    } else if (func_L01_004B6C68() || D_001A4BE0.state == 0x65 || D_001A4BE0.state == 0x74) {
        stop_sound(m, vars);
    }
    if (!func_L01_0050DA08(-1) && D_L01_001DC9B0 == 0 && D_L01_001E1830_0031FB90 == 0 &&
        (*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fireButton)) {
        fe_func_003A52A0(3, 0, (u8 *)m);
        D_L01_001E18A4_0031FB90 = 0;
    }
    if ((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fireButton) && func_L01_0050DA08(-1) &&
        D_L01_001DC9B0 == 0 && D_001A4BE0.noFiring == 0 && D_L01_001D6694 == 0 && D_001A4BE0.state != 0x74) {
        s32 n;
        s32 have;

        D_L01_001E1830_0031FB90++;
        if (D_L01_001E1830_0031FB90 > 150) {
            D_L01_001E1830_0031FB90 = 150;
        }
        vars->w44 = D_L01_001DC98C;
        if (D_001A4BE0.noFiring == 0) {
            f32 k;

            grow = (f32)D_L01_001E1830_0031FB90 * 0.007f;
            if (0.7f < grow) {
                grow = 0.7f;
            }
            func_L01_00322A80(m, &at, grow);
            if (m->b43 != 2) {
                fe_func_003C3A10(m, 2, 0, 0);
            }
            if (!func_L01_004A6D20(m, vars->w50)) {
                if (D_L01_001D6694 == 0 && D_001A4BE0.state != 0x74) {
                    vars->w50 = fe_func_003A52A0(2, 4, (u8 *)m);
                }
            }
            if (D_L01_001E1830_0031FB90 >= 5) {
                if (D_L01_001DFBC0_0031FB90 & 1) {
                    s32 i;
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(D_001A4BE0.moby + 0xE0);
                        fe_func_0038D890(&a, &a, &vars->v30,
                                         fe_func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        fe_func_0038CF68((f32 *)&a, (s32)&a, fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                            *(vu0_q *)&b = *(vu0_q *)D_L01_001E2A60_0031FB90;
                        } else {
                            *(vu0_q *)&b = *(vu0_q *)(D_001A4BE0.moby + 0xC0);
                        }
                        fe_func_0038CF68((f32 *)&b, (s32)&b, -fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&b, &vars->v10, &b);
                        fe_func_003C2F58(m, 1, &c);
                        for (j = 0; j < 20; j++) {
                            k = j * 0.05f;
                            if (j == 19) {
                                k = 1.0f;
                            }
                            func_L01_004420D0(&D_L01_00276B20_0031FB90[i][j].x, &vars->v10, &c, &a, &b, k);
                            D_L01_00276B20_0031FB90[i][j].x += fe_func_003824E0(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].y += fe_func_003824E0(-0.05f, 0.05f);
                            D_L01_00276B20_0031FB90[i][j].z += fe_func_003824E0(-0.05f, 0.05f);
                        }
                    }
                }
                if (D_L01_001E1830_0031FB90 >= 20 && level >= 2) {
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(D_001A4BE0.moby + 0xE0);
                        fe_func_0038D890(&a, &a, &vars->v30,
                                         fe_func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        fe_func_0038CF68((f32 *)&a, (s32)&a, fe_func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (fe_func_0038CAD0((s32)&D_L01_001E1878_0031FB90[i]) && D_001A4BE0.state != 7 &&
                            D_001A4BE0.state != 0xB && D_001A4BE0.state != 0xE && D_001A4BE0.state != 0x14) {
                            fe_func_00382580(&b, 3.0f, 3.0f);
                            vec_add_ab(&b, &b, &vars->v10);
                            if (fe_func_003D3CB0(&vars->v10, &b, 0x10, D_001A4BE0.moby, 0)) {
                                *(vu0_q *)&D_L01_001E1880_0031FB90[i] = *(vu0_q *)&D_L01_001EAAA0_0031FB90;
                            } else {
                                vu0_v4 *cp = &c;
                                f32 r = fe_func_003824E0(-70.0f, 70.0f);
                                if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                                    fe_func_0038D890(cp, D_L01_001E2A60_0031FB90, D_L01_001E2A60_0031FB90 + 2,
                                                     r * 0.017453292f);
                                } else {
                                    fe_func_0038D890(cp, D_001A4BE0.moby + 0xC0, D_001A4BE0.moby + 0xE0,
                                                     r * 0.017453292f);
                                }
                                fe_func_0038CF68((f32 *)&c, (s32)&c, 3.0f);
                                vec_add_ab(&D_L01_001E1880_0031FB90[i], &D_001A4C60, &c);
                            }
                            D_L01_001E1878_0031FB90[i] = fe_func_00382498(15, 25);
                        } else {
                            vec_sub_ba(&b, &D_L01_001E1880_0031FB90[i], &vars->v10);
                            fe_func_0038CF68((f32 *)&b, (s32)&b, fe_func_003824E0(1.0f, 4.0f) + grow);
                            vec_add_ab(&b, &vars->v10, &b);
                            for (j = 0; j < 10; j++) {
                                k = j * 0.1f;
                                if (j == 9) {
                                    k = 1.0f;
                                }
                                func_L01_004420D0(&D_L01_00276DA0_0031FB90[i][j].x, &vars->v10,
                                                  &D_L01_001E1880_0031FB90[i], &a, &b, k);
                                D_L01_00276DA0_0031FB90[i][j].x += fe_func_003824E0(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].y += fe_func_003824E0(-0.04f, 0.04f);
                                D_L01_00276DA0_0031FB90[i][j].z += fe_func_003824E0(-0.04f, 0.04f);
                            }
                        }
                    }
                }
                func_L01_004026A0(func_L01_00321CB8, m);
            }
        }
        {
            u8 **list = (u8 **)&a;
            fe_func_0038CBA0(list, 0x20);
            *(Filter_0031FB90 *)&c = D_L01_001DC9D0[0];
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)(D_001A4BE0.moby + 0xC0), 32.0f);
            }
            fe_func_0038CF68((f32 *)&vars->v30, (s32)&vars->v30, 1.0f);
            func_L01_0044CF68(&vars->v10, &vars->v30, 0.34906584f, 0.34906584f, 32.0f, &count, (s32)list, 8,
                              0, 0.34906584f, 0.34906584f, 0, &c, 1, -1, 0);
            n = 15;
            if ((u32)(level - 2) < 2) {
                n = 12;
            } else if (level >= 4) {
                n = 10;
            }
            if (count > 0 && (D_L01_001E1830_0031FB90 % n == 0 || D_L01_001E1830_0031FB90 == 150)) {
                if (count > 8) {
                    count = 8;
                }
                for (k2 = 0; k2 < count; k2++) {
                    have = func_L01_00321BA0(m);
                    if ((level == 0 && have >= 3) || (level == 1 && have >= 4) || (level == 2 && have >= 5) ||
                        (level == 3 && have >= 6) || (level == 4 && have >= 7)) {
                        break;
                    }
                    if (func_L01_00321A88(list[k2])) {
                        fe_func_003A52A0(0, 0, (u8 *)m);
                        break;
                    }
                }
            }
        }
        if (func_L01_00321C80()) {
            func_L01_003213A8(m, 0x7F40FF40);
        }
        return;
    }
    if (D_L01_001E1830_0031FB90 >= 20 && D_L01_001DC9C8 == 0) {
        if (vars->w44 == D_L01_001DC98C) {
            f32 ang;
            f32 len;
            s32 small;

            func_L01_004E6A08(-1);
            vars->w54 = func_L01_003F0118(D_L01_002AE990, 0);
            func_L01_0050D8F8(-1, 1);
            D_L01_001DC9CC = -1;
            D_L01_001E18A4_0031FB90 = 1;
            fe_func_003A52A0(1, 0, (u8 *)m);
            stop_sound(m, vars);
            D_L01_001DC9B0 = 1;
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E2A60_0031FB90, 32.0f);
            } else {
                fe_func_0038CF68((f32 *)&vars->v30, (s32)(D_001A4BE0.moby + 0xC0), 32.0f);
            }
            vec_add_ba(&vars->v0, &vars->v30, &at);
            small = (u32)level < 2;
            *(vu0_q *)&vars->v20 = *(vu0_q *)&vars->v10;
            vars->v20.z += D_L01_001DC984_0031FB90;
            vec_sub_ab(&vars->v20, &vars->v20, &vars->v10);
            if (small) {
                ang = -107.0f;
            } else if ((u32)(level - 2) < 2) {
                ang = -80.0f;
            } else {
                ang = -60.0f;
            }
            fe_func_0038D890(&vars->v20, &vars->v20, &vars->v30, ang * 0.017453292f);
            len = fe_func_0038CEA8(&vars->v20);
            D_L01_001E18A0_0031FB90 = 0.2f;
            if (func_L01_00321C80()) {
                D_L01_001E18A0_0031FB90 = fe_func_003824E0(0.05f, 0.1f);
            }
            for (i = 0; i < D_L01_001DC980; i++) {
                f32 s;

                if (small) {
                    ang += 107.0f;
                    s = len * D_L01_001E18A0_0031FB90;
                } else if ((u32)(level - 2) < 2) {
                    ang += 52.5f;
                    s = len * D_L01_001E18A0_0031FB90;
                } else {
                    s = len * 0.35f;
                    ang += 30.0f;
                }
                fe_func_0038CF68((f32 *)&vars->v20, (s32)&vars->v20, s);
                fe_func_0038D890(&D_L01_00276A40_0031FB90[i], &vars->v20, &vars->v30, ang * 0.017453292f);
                vec_add_ba(&D_L01_00276A40_0031FB90[i], &vars->v10, &D_L01_00276A40_0031FB90[i]);
            }
            for (k4 = 0; k4 < D_L01_001DC980; k4++) {
                /* Per-level arms with the same delay: jump2 cross-jumps them after reload and only the
                 * compare stays (retail's unused sltiu $s2). rac2 precedent for equal arms merged at jump2:
                 * src/levels/08_tabora/L08_002BE8E8.c. */
                if (small) {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                } else if ((u32)(level - 2) < 2) {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                } else {
                    D_L01_001E1858_0031FB90[k4] = k4 * 2 + fe_func_00382468(8);
                }
            }
            {
                for (k5 = 1; k5 >= 0; k5--) {
                    D_L01_001E1878_0031FB90[k5] = 0;
                }
            }
            func_L01_00321108((u8 *)m);
            D_L01_001E1828_0031FB90 = 90;
            D_L01_001E182C_0031FB90 = 0.01f;
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                fe_func_0038CE20(&a, D_L01_001E2A60_0031FB90, 10.0f);
            } else {
                fe_func_0038CE20(&a, D_001A4BE0.moby + 0xC0, 10.0f);
            }
            fe_func_0038CE20(&b, D_001A4BE0.moby + 0xE0, 1.5f);
            vec_add_ba(&a, (u8 *)&D_001A4BE0 + 0x80, &a);
            vec_add_ab(&a, &b, &a);
            func_L01_0034DAA0((s32)beam, 0x804020, &a, m, 0);
        }
        if (vars->w44 >= 5 && D_L01_001DC9B4 == 0) {
            func_L01_00322A80(m, &at, 0.7f);
        }
        if (D_L01_001DC9B4 == 0) {
            if (vars->w44 == 0x1B) {
                func_L01_00321580((u8 *)m);
            }
            if (D_L01_001DFBC0_0031FB90 % 3 != 0) {
                func_L01_00321210((u8 *)m);
            }
            func_L01_004026A0(func_L01_00321E98, m);
        }
        fe_func_0038CAD0((s32)&vars->w44);
    } else if ((u32)(D_L01_001E1830_0031FB90 - 1) < 19) {
        if (D_L01_001DC9CC != -1) {
            D_L01_001DC9CC++;
        }
        fe_func_003A52A0(5, 0, (u8 *)m);
    } else if (D_L01_001E1830_0031FB90 >= 20 && D_L01_001DC9C8 != 0) {
        if (func_L01_00321C80()) {
            func_L01_004E6A08(-1);
            vars->w54 = func_L01_003F0118(D_L01_002AE990, 0);
            fe_func_003A52A0(1, 0, (u8 *)m);
            stop_sound(m, vars);
            D_L01_001DC9B0 = 1;
            func_L01_00321108((u8 *)m);
            for (i = 0; i < D_L01_001DC980; i++) {
                u8 *t = D_L01_001E1838_0031FB90[i];

                ((Query_0031FB90 *)&a)->dir = *(vu0_q *)&D_L01_00276AB0_0031FB90[i];
                func_L01_0034DAA0((s32)t, 0x804020, &a, m, 0);
                ((Query_0031FB90 *)&a)->w20 = 1;
                ((Query_0031FB90 *)&a)->owner = m;
                vec_sub_ba(&a, &D_L01_00276AB0_0031FB90[i], &m->pos);
                fe_func_0038CF68((f32 *)&a, (s32)&a, 1.0f);
                a.w = 5627.9248046875f;
                ((Query_0031FB90 *)&a)->oclass = m->oclass;
                ((Query_0031FB90 *)&a)->b18 = 3;
                ((Query_0031FB90 *)&a)->b19 = 2;
                {
                    s32 off = D_001425C0[0x47] * 0xF0;

                    ((Query_0031FB90 *)&a)->damage = ((Row_0031FB90 *)((s32)D_L01_002C5640 + off))->f6C;
                }
                ((Query_0031FB90 *)&a)->flags = 0x410000;
                fe_func_0038CF68((f32 *)&a, (s32)&a, 0.5f);
                fe_func_003D4D00(&D_L01_00276AB0_0031FB90[i], 1.0f, 1, D_001A4BE0.moby, (s32)&a);
            }
        }
        if (vars->w44 >= 5 && D_L01_001DC9B4 == 0) {
            func_L01_00322A80(m, &at, 0.7f);
        }
        fe_func_0038CAD0((s32)&vars->w44);
    }
    if (vars->w44 <= 0) {
        D_L01_001DC9B4 = 0;
        D_L01_001E1830_0031FB90 = 0;
        D_L01_001DC9B0 = 0;
        func_L01_00321BD0(m);
        D_L01_001DC9C8 = 0;
        D_L01_001DC9C4 = 0x7F40FF40;
    }
    if (D_L01_001E1830_0031FB90 < 20 && D_L01_001DC9B4 == 0) {
        D_L01_001DC9B0 = 0;
        func_L01_00321BD0(m);
        D_L01_001E1830_0031FB90 = 0;
        D_L01_001DC9C8 = 0;
        D_L01_001DC9C4 = 0x7F40FF40;
    }
}
/* localdecomp:end func_L01_0031FB90 */
