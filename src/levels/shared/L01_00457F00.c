#include "common.h"
#include "vu0.h"

LINKER_REMNANT("asm/levels", func_L01_00457F00);

/* localdecomp:start func_L01_00457F20 */
extern s32 D_L01_001A71A0[];
extern u8 D_L01_001EAA00[];
extern s32 D_L01_001EAA18[];
extern vu0_v4 D_L01_001EAA20;

extern void *func_00382348(s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
/* Declared without a prototype: the file's later functions prototype it with their own Vec4 / moby types. */
extern s32 func_003D3CB0();
extern s32 func_003D5630();

typedef struct { u8 pad[0x1C]; void *profile; } ProbeVars;
typedef struct { u8 pad[0x68]; ProbeVars *vars; } ProbeObject;

void func_L01_00457F20(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 fparg0) {
    vu0_v4 sp;
    vu0_v4 sp10;
    vu0_v4 sp20;
    vu0_v4 sp30;
    vu0_v4 sp40;
    vu0_v4 sp50;
    vu0_v4 sp60;
    vu0_v4 sp70;
    vu0_v4 sp80;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_13;
    f32 temp_f0_14;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f20_7;
    f32 temp_f20_8;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 var_f23;
    f32 var_f29;
    s16 temp_a0;
    s32 temp_a0_2;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 var_s0;
    long var_s0_2; /* the miss blocks' ok flags are long: retail sets them with addiu/movz, an int folds into sltu */
    s32 var_s0_3;
    long var_s0_4;
    s32 var_s0_5;
    s32 var_s7;
    void *temp_a1;
    void *var_a1;
    u8 *pg;

    temp_a1 = ((ProbeObject *)arg0)->vars->profile;
    if (temp_a1 != 0) {
        sp10 = *(vu0_v4 *)(arg1 + 0x10);
        *(vu0_v4 *)arg1 = sp10;
        sp = *(vu0_v4 *)(arg0 + 0x10);
        temp_a0 = *(s16 *)(arg0 + 0xAA);
        if (temp_a0 == 0x16E4 || temp_a0 == 0x16BD) {
            sp.z += 0.25f;
            sp10.z += 0.25f;
        } else {
            sp.z += *(f32 *)((u8 *)temp_a1 + 8);
            sp10.z += *(f32 *)((u8 *)temp_a1 + 8);
        }
        temp_a0_2 = *(s32 *)(arg1 + 0x50);
        var_a1 = 0;
        if (temp_a0_2 != 0) {
            var_a1 = func_00382348(temp_a0_2);
        }
        if ((*(s32 *)(arg1 + 0x50) != D_L01_001A71A0[0]) && (var_a1 != 0)) {
            sp10.z += *(f32 *)((u8 *)var_a1 + 0x10);
        }
        if ((func_003D3CB0(&sp, &sp10, 0x10, arg0, 0) == 0) || ((temp_v1 = D_L01_001EAA18[0], (temp_v1 != 0)) && (temp_v1 == *(s32 *)(arg1 + 0x50)))) {
            var_s0 = 1;
            if (arg2 != 0) {
                sp20 = *(vu0_v4 *)(arg0 + 0xC0);
                func_0038CF68(&sp20, &sp20, 3.0f);

                vec_add_ab(&sp20, &sp20, arg0 + 0x10);
                sp30 = sp20;
                sp40 = sp20;
                sp30.z += 1.0f;
                sp40.z -= 3.0f;
                var_s0 = (func_003D3CB0(&sp30, &sp40, 0x20, arg0, 0) == 0) ? 0 : var_s0;
            }
            if (arg3 != 0) {
                sp20 = *(vu0_v4 *)(arg0 + 0xC0);
                func_0038CF68(&sp20, &sp20, 3.0f);

                vec_add_ab(&sp20, &sp20, arg0 + 0x10);
                sp30 = sp20;
                sp40 = sp20;
                sp30.z += 1.0f;
                sp40.z -= 3.0f;
                if (func_003D3CB0(&sp30, &sp40, 0, arg0, 0) != 0) {
                    var_s0 = (func_003D5630() == 0) ? 0 : var_s0;
                }
            }
            if (var_s0 != 0) {
                return;
            }
        }

        pg = D_L01_001EAA00;

        for (var_f29 = 10.0f; var_f29 <= 90.0f; var_f29 += 10.0f) {
            vec_sub_ab(&sp30, &sp10, &sp);
            temp_f22 = func_0038D160(sp30.x, sp30.y);
            var_f23 = func_0038CED8(&sp30);
            if (var_f23 < fparg0) {
                var_f23 = fparg0;
            }

            temp_f21 = var_f29 * 0.017453292f;
            temp_f0 = func_0038D098(func_0038DAB8(temp_f21, temp_f22)) * var_f23;
            sp20.x = temp_f0;
            temp_f0_2 = func_0038D0B0(func_0038DAB8(temp_f21, temp_f22)) * var_f23;
            sp20.z = 0.0f;
            sp20.y = temp_f0_2;

            vec_add_ab(&sp20, &sp, &sp20);
            if (sp20.x < 0.0f) {
                sp20.x = 0.5f;
            }
            if (sp20.y < 0.0f) {
                sp20.y = 0.5f;
            }
            if (sp20.z < 0.0f) {
                sp20.z = 0.5f;
            }
            var_s7 = 1;
            if (func_003D3CB0(&sp, &sp20, 0x10, arg0, 0) == 0) {
                var_s7 = 0;
                var_s0_2 = 0;
                if (arg2 != 0) {
                    var_s0_2 = 1;
                    temp_f20 = var_f23 * 0.5f;
                    sp40.x = func_0038D098(func_0038DAB8(temp_f21, temp_f22)) * temp_f20;
                    temp_f0_3 = func_0038D0B0(func_0038DAB8(temp_f21, temp_f22)) * temp_f20;
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_3;

                    vec_add_ab(&sp40, &sp, &sp40);
                    sp50 = sp20;
                    sp60 = sp20;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_2 = (func_003D3CB0(&sp50, &sp60, 0x20, arg0, 0) == 0) ? 0 : var_s0_2;
                    sp50 = sp40;
                    sp60 = sp40;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_2 = (func_003D3CB0(&sp50, &sp60, 0x20, arg0, 0) == 0) ? 0 : var_s0_2;
                }
                if (arg3 != 0) {
                    sp40.x = 2.0f * func_0038D098(func_0038DAB8(temp_f21, temp_f22));
                    temp_f0_4 = 2.0f * func_0038D0B0(func_0038DAB8(temp_f21, temp_f22));
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_4;

                    vec_add_ab(&sp40, &sp, &sp40);
                    sp50 = sp20;
                    sp60 = sp20;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (func_003D3CB0(&sp50, &sp60, 0, arg0, 0) != 0) {
                        var_s0_2 = (func_003D5630() != 0) ? 1 : var_s0_2;
                    }
                    sp50 = sp40;
                    sp60 = sp40;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (func_003D3CB0(&sp50, &sp60, 0, arg0, 0) != 0) {
                        var_s0_2 = (func_003D5630() == 0) ? 0 : var_s0_2;
                    }
                }
                if (!arg2 && !arg3) {
                    var_s0_2 = 1;
                }
                if (var_s0_2 != 0) {
                    *(vu0_v4 *)arg1 = sp20;
                    return;
                }
            } else {
                temp_v1_3 = *(s32 *)(pg + 0x18);
                if ((temp_v1_3 != 0) && (temp_v1_3 == *(s32 *)(arg1 + 0x50))) {
                    *(vu0_v4 *)(arg1 + 0) = sp20;
                }
            }
            if (var_s7 != 0) {
                var_s0_3 = 1;
                vec_sub_ab(&sp40, arg0 + 0x10, (void *)&D_L01_001EAA20);
                sp50 = D_L01_001EAA20;
                if (arg2 != 0) {
                    temp_f20_2 = var_f23 * 0.5f;
                    sp60.x = func_0038D098(func_0038DAB8(temp_f21, temp_f22)) * temp_f20_2;
                    temp_f0_5 = func_0038D0B0(func_0038DAB8(temp_f21, temp_f22)) * temp_f20_2;
                    sp60.z = 0;
                    sp60.y = temp_f0_5;

                    vec_add_ab(&sp60, &sp, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    var_s0_3 = (func_003D3CB0(&sp70, &sp80, 0x20, arg0, 0) == 0) ? 0 : var_s0_3;
                }
                if (arg3 != 0) {
                    temp_f20_3 = var_f23 * 0.5f;
                    sp60.x = func_0038D098(func_0038DAB8(temp_f21, temp_f22)) * temp_f20_3;
                    temp_f0_6 = func_0038D0B0(func_0038DAB8(temp_f21, temp_f22)) * temp_f20_3;
                    sp60.z = 0.0f;
                    sp60.y = temp_f0_6;

                    vec_add_ab(&sp60, &sp, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    if (func_003D3CB0(&sp70, &sp80, 0, arg0, 0) != 0) {
                        var_s0_3 = (func_003D5630() == 0) ? 0 : var_s0_3;
                    }
                }
                if (var_s0_3 != 0) {
                    temp_f0_7 = func_0038CED8((vu0_v4 *) &sp40);
                    if ((*(f32 *)(arg1 + 0x44) < temp_f0_7) && (var_f29 < 60.0f)) {
                        temp_f20_4 = func_0038CF38((void *)&D_L01_001EAA20, arg1 + 0x10);
                        if (temp_f20_4 < func_0038CF38(arg1 + 0x30, arg1 + 0x10)) {
                            *(f32 *)(arg1 + 0x44) = temp_f0_7;
                            *(vu0_v4 *)(arg1 + 0x30) = sp50;
                        }
                    }
                }
            }
            temp_f21_2 = -(var_f29 * 0.017453292f);
            temp_f0_8 = func_0038D098(func_0038DAB8(temp_f21_2, temp_f22)) * var_f23;
            sp20.x = temp_f0_8;
            temp_f0_9 = func_0038D0B0(func_0038DAB8(temp_f21_2, temp_f22)) * var_f23;
            sp20.z = 0.0f;
            sp20.y = temp_f0_9;

            vec_add_ab(&sp20, &sp, &sp20);
            if (sp20.x < 0.0f) {
                sp20.x = 0.5f;
            }
            if (sp20.y < 0.0f) {
                sp20.y = 0.5f;
            }
            if (sp20.z < 0.0f) {
                sp20.z = 0.5f;
            }
            var_s7 = 1;
            if (func_003D3CB0(&sp, &sp20, 0x10, arg0, 0) == 0) {
                var_s7 = 0;
                var_s0_4 = 0;
                if (arg2 != 0) {
                    var_s0_4 = 1;
                    temp_f20_5 = var_f23 * 0.5f;
                    sp40.x = func_0038D098(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_5;
                    temp_f0_10 = func_0038D0B0(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_5;
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_10;

                    vec_add_ab(&sp40, &sp, &sp40);
                    sp50 = sp20;
                    sp60 = sp20;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_4 = (func_003D3CB0(&sp50, &sp60, 0x20, arg0, 0) == 0) ? 0 : var_s0_4;
                    sp50 = sp40;
                    sp60 = sp40;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    var_s0_4 = (func_003D3CB0(&sp50, &sp60, 0x20, arg0, 0) == 0) ? 0 : var_s0_4;
                }
                if (arg3 != 0) {
                    sp40.x = 2.0f * func_0038D098(func_0038DAB8(temp_f21_2, temp_f22));
                    temp_f0_11 = 2.0f * func_0038D0B0(func_0038DAB8(temp_f21_2, temp_f22));
                    sp40.z = 0.0f;
                    sp40.y = temp_f0_11;

                    vec_add_ab(&sp40, &sp, &sp40);
                    sp50 = sp20;
                    sp60 = sp20;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (func_003D3CB0(&sp50, &sp60, 0, arg0, 0) != 0) {
                        var_s0_4 = (func_003D5630() != 0) ? 1 : var_s0_4;
                    }
                    sp50 = sp40;
                    sp60 = sp40;
                    sp50.z += 1.0f;
                    sp60.z -= 3.0f;
                    if (func_003D3CB0(&sp50, &sp60, 0, arg0, 0) != 0) {
                        var_s0_4 = (func_003D5630() == 0) ? 0 : var_s0_4;
                    }
                }
                if (!arg2 && !arg3) {
                    var_s0_4 = 1;
                }
                if (var_s0_4 != 0) {
                    *(vu0_v4 *)arg1 = sp20;
                    return;
                }
            } else {
                temp_v1_5 = *(s32 *)(pg + 0x18);
                if ((temp_v1_5 != 0) && (temp_v1_5 == *(s32 *)(arg1 + 0x50))) {
                    *(vu0_v4 *)(arg1 + 0) = sp20;
                }
            }
            if (var_s7 != 0) {
                var_s0_5 = 1;
                vec_sub_ab(&sp40, arg0 + 0x10, (void *)&D_L01_001EAA20);
                sp50 = D_L01_001EAA20;
                if (arg2 != 0) {
                    temp_f20_6 = var_f23 * 0.5f;
                    sp60.x = func_0038D098(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_6;
                    temp_f0_12 = func_0038D0B0(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_6;
                    sp60.z = 0;
                    sp60.y = temp_f0_12;

                    vec_add_ab(&sp60, &sp, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    var_s0_5 = (func_003D3CB0(&sp70, &sp80, 0x20, arg0, 0) == 0) ? 0 : var_s0_5;
                }
                if (arg3 != 0) {
                    temp_f20_7 = var_f23 * 0.5f;
                    sp60.x = func_0038D098(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_7;
                    temp_f0_13 = func_0038D0B0(func_0038DAB8(temp_f21_2, temp_f22)) * temp_f20_7;
                    sp60.z = 0;
                    sp60.y = temp_f0_13;

                    vec_add_ab(&sp60, &sp, &sp60);
                    sp70 = sp60;
                    sp80 = sp60;
                    sp70.z += 1.0f;
                    sp80.z -= 3.0f;
                    if (func_003D3CB0(&sp70, &sp80, 0, arg0, 0) != 0) {
                        var_s0_5 = (func_003D5630() == 0) ? 0 : var_s0_5;
                    }
                }
                if (var_s0_5 != 0) {
                    temp_f0_14 = func_0038CED8((vu0_v4 *) &sp40);
                    if ((*(f32 *)(arg1 + 0x44) < temp_f0_14) && (var_f29 < 60.0f)) {
                        temp_f20_8 = func_0038CF38((void *)&D_L01_001EAA20, arg1 + 0x10);
                        if (temp_f20_8 < func_0038CF38(arg1 + 0x30, arg1 + 0x10)) {
                            *(f32 *)(arg1 + 0x44) = temp_f0_14;
                            *(vu0_v4 *)(arg1 + 0x30) = sp50;
                        }
                    }
                }
            }
        }
        /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow count
         * arg2's and arg3's refs here at a deeper loop level, so global allocates both before the loop's
         * hit flag var_s7 (retail $s5/$s6/$s7). */
        do {
            if ((arg2 != 0) || (arg3 != 0)) {
                *(vu0_v4 *)(arg1 + 0) = *(vu0_v4 *)(arg1 + 0x30);
                if (func_0038CF38(arg0 + 0x10, arg1 + 0x30) < 1.0f) {
                    sp30 = *(vu0_v4 *)(arg0 + 0xC0);
                    func_0038CF68(&sp30, &sp30, fparg0 / 1.25f);

                    vec_add_ba(&sp30, &sp30, arg0 + 0x10);
                    *(vu0_v4 *)arg1 = sp30;
                }
            }
        } while (0);
    }
}
/* localdecomp:end func_L01_00457F20 */

/* localdecomp:start func_L01_00458C98 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

typedef struct {
    Vec4 v0;
    Vec4 pos;
    Vec4 v32;
    u8 pad48[32];
    s32 w80;
    u8 pad84[20];
    u8 *pvars;
} Moby_4559A8;

extern s32 D_L01_001EAA18[];

extern s32 func_003D3CB0(Vec4 *a, Vec4 *b, s32 flags, Moby_4559A8 *moby, s32 e);

void func_L01_00458C98(Moby_4559A8 *moby, Moby_4559A8 *other) {
    Vec4 v[2];
    u8 *p = *(u8 **)(moby->pvars + 28);
    if (p == 0) {
        return;
    }
    v[0].q = moby->pos.q;
    v[1].q = other->pos.q;
    v[0].f[2] += 0.1f;
    v[0].f[2] += *(f32 *)(p + 8);
    v[1].f[2] += *(f32 *)(p + 8);
    if (func_003D3CB0(&v[0], &v[1], 16, moby, 0) != 0) {
        if (D_L01_001EAA18[0] == 0) {
            return;
        }
        if (D_L01_001EAA18[0] != other->w80) {
            return;
        }
    }
    other->v0.q = other->pos.q;
    other->v32.q = other->pos.q;
}
/* localdecomp:end func_L01_00458C98 */

/* localdecomp:start func_L01_00458D50 */
extern s32 D_L01_001EAA18_00458D50[];
#include "vu0.h"
extern Vec4 D_L01_001EAA40_00458D50;

extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C3D30(Vec4 *, s32, s32, f32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);

s32 func_L01_00458D50(void *self, void *out) {
    Moby_4559A8 *m = (Moby_4559A8 *)self;
    u8 *o = (u8 *)out;
    u8 *p = *(u8 **)(m->pvars + 0x1C);
    Vec4 a, b, end, start, up;
    f32 h, base, ang;

    if (p == 0) {
        return 0;
    }
    if (*(f32 *)(p + 0x90) == 0.0f) {
        return 0;
    }
    a.q = m->pos.q;
    b.f[0] = func_0038D098(*(f32 *)((u8 *)m + 0xF8));
    b.f[1] = func_0038D0B0(*(f32 *)((u8 *)m + 0xF8));
    b.f[2] = 0.0f;
    vec_add_ab(&a, &a, &b);
    start.q = m->pos.q;
    end.q = m->pos.q;
    start.f[2] += 3.0f;
    end.f[2] = 0.01f;
    if (func_003D3CB0(&start, &end, 0, m, 0)) {
        *(s32 *)(o + 0x5C) = D_L01_001EAA18_00458D50[0];
    }
    h = func_003C3D30(&a, 0x22, 0, 0.5f);
    if (!(h < m->pos.f[2])) {
        return 0;
    }
    if (*(f32 *)(p + 0xC) < fabs_asm(h - m->pos.f[2])) {
    b.f[0] = func_0038D098(*(f32 *)((u8 *)m + 0xF8)) * 9.0f;
    b.f[1] = func_0038D0B0(*(f32 *)((u8 *)m + 0xF8)) * 9.0f;
    b.f[2] = 0.0f;
    vec_add_ba(&a, &m->pos, &b);
    *(u128_t *)(o + 0x60) = a.q;
    h = func_003C3D30(&a, 0x22, 0, 6.0f);
    base = m->pos.f[2] - 2.0f;
    up = D_L01_001EAA40_00458D50;
    ang = func_0038D160(up.f[2], func_0038CED8(&up));
    if (base < h && ang < 0.17453292f) {
        *(f32 *)(o + 0x4C) = h;
        return 1;
    }
    return 2;
    }
    return 0;
}
/* localdecomp:end func_L01_00458D50 */

/* localdecomp:start func_L01_00458F78 */
extern s32 func_L01_00458D50(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00457F20(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12);

void func_L01_00458F78(u8 *a, u8 *s, s32 a2, s32 a3) {
    u128_t tmp;
    u8 *p;
    u8 *s2;

    *(s32 *)(s + 0x58) = func_L01_00458D50(a, s);
    if (a2 == 0 && a3 == 0) {
        func_L01_00458C98((Moby_4559A8 *)a, (Moby_4559A8 *)s);
    }
    p = *(u8 **)(s + 0x50);
    if (p != 0) {
        *(u128_t *)(s + 0x10) = *(u128_t *)(p + 0x10);
        tmp = *(u128_t *)(p + 0x10);
    } else {
        tmp = *(u128_t *)(s + 0x10);
    }
    if (*(f32 *)(s + 0x10) == 0.0f && *(f32 *)(s + 0x14) == 0.0f) {
        return;
    }
    if (func_0038CF38(s + 0x20, &tmp) > 1.0f) {
        *(u128_t *)s = *(u128_t *)(s + 0x10);
        *(u128_t *)(s + 0x20) = *(u128_t *)(s + 0x10);
        func_L01_00457F20(a, s, a2, a3, 12.0f);
        *(u128_t *)(s + 0x70) = *(u128_t *)(a + 0x10);
        *(s32 *)(s + 0x40) = 0;
    }
    s2 = a + 0x10;
    if (func_0038CF38(s2, s) < 0.75f) {
        *(u128_t *)s = *(u128_t *)(s + 0x10);
        *(u128_t *)(s + 0x20) = *(u128_t *)(s + 0x10);
        func_L01_00457F20(a, s, a2, a3, 12.0f);
        *(u128_t *)(s + 0x70) = *(u128_t *)(a + 0x10);
        *(s32 *)(s + 0x40) = 0;
    }
    if (func_0038CF38(s2, s + 0x70) > 8.0f) {
        *(u128_t *)s = *(u128_t *)(s + 0x10);
        *(u128_t *)(s + 0x20) = *(u128_t *)(s + 0x10);
        func_L01_00457F20(a, s, a2, a3, 12.0f);
        *(u128_t *)(s + 0x70) = *(u128_t *)(a + 0x10);
        *(s32 *)(s + 0x40) = 0;
    }
    if (*(s32 *)(s + 0x40) >= 7) {
        *(u128_t *)s = *(u128_t *)(s + 0x10);
        *(u128_t *)(s + 0x20) = *(u128_t *)(s + 0x10);
        func_L01_00457F20(a, s, a2, a3, 12.0f);
        *(u128_t *)(s + 0x70) = *(u128_t *)(a + 0x10);
        *(s32 *)(s + 0x40) = 0;
    }
}
/* localdecomp:end func_L01_00458F78 */

/* localdecomp:start func_L01_00459188 */
typedef int u128_455E98 __attribute__((mode(TI)));

void func_L01_00459188(u8 *a0, u8 *a1, u8 *a2) {
    *(u8 **)(a2 + 80) = a1;
    *(u128_455E98 *)(a2 + 16) = *(u128_455E98 *)(a1 + 16);
    *(u128_455E98 *)(a2 + 0) = *(u128_455E98 *)(a1 + 16);
    *(u128_455E98 *)(a2 + 32) = *(u128_455E98 *)(a1 + 16);
    *(u128_455E98 *)(a2 + 112) = *(u128_455E98 *)(a0 + 16);
    *(s32 *)(a2 + 64) = 0;
}
/* localdecomp:end func_L01_00459188 */

/* localdecomp:start func_L01_004591B8 */
typedef unsigned int Q __attribute__((mode(TI)));
extern void func_L01_00457F20(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12);
void func_L01_004591B8(u8 *a0, Q *a1, u8 *a2) {
    Q v = *a1;
    Q tmp[1];
    *(s32 *)(a2 + 80) = 0;
    *(Q *)(a2 + 32) = v;
    *(Q *)(a2 + 16) = v;
    *(Q *)(a2 + 0) = v;
    tmp[0] = v;
    *(Q *)(a2 + 112) = *(Q *)(a0 + 16);
    func_L01_00457F20(a0, a2, 0, 0, 12.0f);
    *(s32 *)(a2 + 64) = 0;
}
/* localdecomp:end func_L01_004591B8 */

/* localdecomp:start func_L01_00459218 */
extern u8 *D_L01_001E001C_00459218;
extern u8 *D_L01_001E0020_00459218;

void func_L01_00459218(s32 a0, u8 **out, s32 max, s32 *count) {
    u8 *p;
    s32 i;
    *count = 0;
    for (i = 0; i < max; i++) {
        out[i] = 0;
    }
    for (p = D_L01_001E001C_00459218; p < D_L01_001E0020_00459218; p += 0x100) {
        if (*(s16 *)(p + 0xAA) == 0x1BE0) {
            out[*count] = p;
            (*count)++;
            if (*count > max - 1) {
                break;
            }
        }
    }
}
/* localdecomp:end func_L01_00459218 */

/* localdecomp:start func_L01_004592A8 */
extern f32 func_0038CF38(void *, void *);

u8 *func_L01_004592A8(u8 *me, u8 **list, s32 n, s32 *out) {
    s32 i;
    s32 j;
    u8 *o;
    u8 *best;
    f32 bestD;
    f32 d;

    for (i = 0; i < n; i++) {
        out[i] = 0;
    }
    bestD = 9999.0f;
    best = 0;
    for (j = 0; j < n; j++) {
        o = list[j];
        d = 0.0f;
        d += func_0038CF38(me + 16, o + 16);
        if (fabs_asm(*(f32 *)(o + 24) - *(f32 *)(me + 24)) > 3.0f) {
            d += 100.0f;
        }
        if (d < bestD) {
            best = o;
            bestD = d;
        }
    }
    return best;
}
/* localdecomp:end func_L01_004592A8 */

/* localdecomp:start func_L01_004593B8 */
#include "vu0.h"
typedef int Q_004593B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004593B8;
extern u8 *D_L01_001E001C;
extern f32 func_L01_0040E518(void *, void *);

static __inline__ s32 inlist_004593B8(u8 *x, u8 **list, s32 n) {
    s32 i;
    s32 found = 0;
    for (i = 0; i < n; i++) {
        if (x == list[i]) {
            found = 1;
        }
    }
    return found;
}

u8 *func_L01_004593B8(s32 a0, u8 *obj, u8 **list, s32 *n, V_004593B8 *pos) {
    V_004593B8 p;
    V_004593B8 *pp;
    u8 *a;
    u8 *b;
    u8 *v;
    u8 *r;
    f32 da;
    f32 db;
    pp = &p;
    b = 0;
    a = 0;
    r = 0;
    *(Q_004593B8 *)&p = *(Q_004593B8 *)pos;
    list[*n] = obj;
    (*n)++;
    v = *(u8 **)(obj + 0x68);
    if (*(s32 *)v != -1) {
        a = D_L01_001E001C + (*(s32 *)v << 8);
    }
    if (*(s32 *)(v + 4) != -1) {
        b = D_L01_001E001C + (*(s32 *)(v + 4) << 8);
    }
    if (a != 0 && b == 0) {
        if (!inlist_004593B8(a, list, *n)) {
            r = a;
        }
    } else if (b != 0 && a == 0) {
        if (!inlist_004593B8(b, list, *n)) {
            r = b;
        }
    } else {
        db = 0.0f;
        db += func_L01_0040E518(b + 0x10, pp);
        if (3.0f < fabs_asm(*(f32 *)(b + 0x18) - pp->z)) {
            db += 100.0f;
        }
        da = 0.0f;
        da += func_L01_0040E518(a + 0x10, pp);
        if (3.0f < fabs_asm(*(f32 *)(a + 0x18) - pp->z)) {
            da += 100.0f;
        }
        r = b;
        if (da < db) {
            r = a;
        }
    }
    return r;
}
/* localdecomp:end func_L01_004593B8 */

/* localdecomp:start func_L01_00459590 */
extern u8 D_L01_001E2E20[];
extern s32 func_0038DC20(void *);
extern f32 func_L01_0040E548(void *, void *);

s32 func_L01_00459590(void *a0, f32 *out) {
    f32 d = 1048576.0f;
    s32 r;
    f32 t;

    r = func_0038DC20(a0);
    if (r != -1) {
        t = func_L01_0040E548(a0, D_L01_001E2E20);
        if (t < d) {
            d = t;
        }
    }
    if (out != 0) {
        *out = d;
    }
    return r;
}
/* localdecomp:end func_L01_00459590 */
