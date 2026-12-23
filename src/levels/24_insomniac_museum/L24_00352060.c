#include "common.h"

/* declared by functions of L24_003519E8.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern s32 D_L24_001E8F58[];

/* localdecomp:start func_L24_00352060 */
typedef union Mo_t_00352060 { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; long d[0x20]; u128_t q[0x10]; } Mo_00352060;
typedef union Pv_t_00352060 { u8 b[0x1000]; s8 c[0x1000]; s16 h[0x800]; u16 uh[0x800]; s32 i[0x400]; u32 u[0x400]; f32 f[0x400]; void *p[0x400]; long d[0x200]; u128_t q[0x100]; } Pv_00352060;
typedef union G_t_00352060 { u8 b[0x4000]; s8 c[0x4000]; s16 h[0x2000]; u16 uh[0x2000]; s32 i[0x1000]; u32 u[0x1000]; f32 f[0x1000]; void *p[0x1000]; long d[0x800]; u128_t q[0x400]; } G_00352060;
typedef union { f32 f[4]; s32 i[4]; s8 c[16]; u8 b[16]; s16 h[8]; u16 uh[8]; u128_t q; } __attribute__((aligned(16))) U16_00352060;
extern s32 D_L24_001DF0C0;
extern u8 *D_L24_001DF51C;
typedef struct { u8 pad0[0x80]; } E80_00352060;
extern E80_00352060 *D_L24_001DF600;
extern void *D_L24_0021D600[];
extern f32 D_L24_001DD518;
__asm__(".extern D_L24_001DD518, 4");
extern f32 D_L24_001DD51C;
__asm__(".extern D_L24_001DD51C, 4");
extern f32 D_L24_001DD520;
__asm__(".extern D_L24_001DD520, 4");
extern f32 D_L24_001DD524;
__asm__(".extern D_L24_001DD524, 4");
extern f32 D_L24_001DD528;
__asm__(".extern D_L24_001DD528, 4");
extern f32 D_L24_001DD52C;
__asm__(".extern D_L24_001DD52C, 4");
extern f32 D_L24_001DD530;
__asm__(".extern D_L24_001DD530, 4");
extern f32 D_L24_001DD534;
__asm__(".extern D_L24_001DD534, 4");
extern f32 D_L24_001DD538;
__asm__(".extern D_L24_001DD538, 4");
extern f32 D_L24_001DD53C;
__asm__(".extern D_L24_001DD53C, 4");
extern f32 D_L24_001DD540;
__asm__(".extern D_L24_001DD540, 4");
extern f32 D_L24_001DD544;
__asm__(".extern D_L24_001DD544, 4");
extern f32 D_L24_001DD550;
__asm__(".extern D_L24_001DD550, 4");
extern f32 D_L24_001DD554;
__asm__(".extern D_L24_001DD554, 4");
extern f32 D_L24_001DD558;
__asm__(".extern D_L24_001DD558, 4");
extern f32 D_L24_001DD55C;
__asm__(".extern D_L24_001DD55C, 4");
extern f32 D_L24_001DD560;
__asm__(".extern D_L24_001DD560, 4");
extern f32 D_L24_001DD564;
__asm__(".extern D_L24_001DD564, 4");
extern f32 D_L24_001DD568;
__asm__(".extern D_L24_001DD568, 4");
extern f32 *func_00382348(void *);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern s32 func_0038CAD0(void *);
extern s32 func_0038CB00(void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2880(void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_003C4138(void *, f32, f32);
extern void func_003C41A0(void *, f32, void *, f32, f32, f32);
extern s32 func_003D5630();
extern void func_L01_003016B0(void *, s32, f32, f32);
extern void func_L01_00315900(void *, s32, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004468C8(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern f32 func_L01_00447878(void *, void *, s32, f32, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_L01_004513A8(void *, s32, s32);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00458F78(void *, void *, s32, s32);
extern void func_L01_00459188(void *, void *, void *);
extern void func_L01_0045A748(void *, void *);
extern void func_L01_0045A7A8(void *, void *, f32);
extern void func_L01_0045A9F0(void *);
extern s32 func_L01_0045AA10(void *, f32);
extern s32 func_L01_0045AA30(void *, void *);
extern s32 func_L01_0045BD10(void *, f32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BE38(void *, void *);
extern void func_L01_0045C150(void *, void *, s32, s32);
extern void func_L01_00468A68(void *, void *, s32, s32);
extern void func_L01_0046A938(void *, void *, s32, f32, f32);
extern void func_L02_003516A8(void *);
extern void func_L24_0034E250(void *, void *, void *, void *, s32, f32, f32);
extern s32 func_L24_00354948(void);
extern void func_L24_003552F8(void *);
extern s32 func_L24_003554A8();
extern s32 func_L24_003556A8(void *);
#include "vu0.h"
/* Per-frame behavior update of a walking creature that follows paths, leaps between cuboids,
   picks up and throws nearby objects and attacks its target. The mode byte (+0x95) picks when to
   change behavior, and the state byte (+0x20) picks the animation and movement to run. */
void func_L24_00352060(Mo_00352060 *moby) {
    U16_00352060 start_pos;
    U16_00352060 point;
    U16_00352060 offset;
    u8 *water_z;
    U16_00352060 sp30;
    U16_00352060 sp40;
    s32 var_4;
    s32 var_5;
    s32 var_5_2;
    s32 var_5_3;
    s32 var_5_4;
    s32 var_5_5;
    s32 var_5_6;
    s32 var_5_7;
    s32 var_5_9;
    s32 var_f13;
    s32 var_f14;
    s32 var_f15;
    f32 *temp_4_8;
    f32 temp_4_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 start_distance;
    f32 speed;
    f32 angle;
    f32 temp_f2;
    f32 var_f0;
    f32 var_f12;
    f32 var_f20;
    s32 *path;
    s32 variant;
    s32 temp_2_7;
    s32 path_index;
    s32 ripples_left;
    s32 drops_left;
    s32 var_2;
    s32 var_2_2;
    s32 var_2_3;
    s32 var_condition_bit;
    u16 mode_bits;
    u16 jump_mode_bits;
    u32 var_3;
    u8 temp_3;
    u8 temp_3_2;
    u8 temp_3_5;
    u8 temp_3_6;
    u8 temp_3_7;
    u8 temp_3_8;
    u8 temp_4;
    void *temp_16;
    void *goal;
    void *temp_16_3;
    void *temp_16_4;
    void *temp_16_5;
    void *landing_cuboid;
    void *jump_cuboid;
    void *temp_16_8;
    void *temp_18_2;
    Pv_00352060 *pvars;
    void *temp_2;
    void *temp_2_2;
    void *temp_2_3;
    void *temp_2_4;
    void *temp_2_5;
    void *temp_2_6;
    void *temp_4_4;
    void *temp_4_5;
    void *moby_class;
    void *jump_class;
    void *temp_5;
    void *follow_target;
    void *temp_5_3;
    void *temp_5_4;
    void *temp_5_5;
    void *temp_5_6;
    void *temp_6;
    void *var_5_8;

    /* pvars +0x2DC is the object being carried, +0x2E0 the one picked as the next to fetch,
       +0x230 the target. */
    pvars = moby->p[0x68/4];
    if (func_L24_00354948() != 0) {
        return;
    }
    start_pos.q = moby->q[0x10/16];
    /* Timer values written as (ticks * 5 + 2) / 6 are converted from 60 Hz to 50 Hz ticks. */
    switch (moby->b[0x95]) {
    case 0:
        if ((func_L01_004561E0(moby) != 0) && (pvars->h[0x2D6/2] == 0)) {
            pvars->h[0x2D6/2] = (func_00382498(0, 0x28) * 5 + 2) / 6;
        }
        if ((pvars->h[0x234/2] == 1) && (func_0038CB00(pvars->b + 0x2D6) != 0)) {
            pvars->f[0xA0/4] = 0.06981317f;
            func_L01_004450F0(moby, 0xD, 2);
            if (moby->b[0x43] != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
            if (pvars->i[0x2E4/4] != 0) {
                func_L01_004450F0(moby, 0x14, 2);
                if (moby->b[0x43] != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
                if (pvars->i[0x2E4/4] == 2) {
                    func_L01_004450F0(moby, 0x15, -1);
                }
            }
            if (pvars->i[0x32C/4] != -1) {
                func_L01_004450F0(moby, 8, -1);
                if (moby->b[0x43] != 7) {
                    func_003C3A10(moby, 7, 0, 5);
                }
            }
        } else if ((pvars->i[0x2D8/4] != 0) && (func_0038CB00(pvars->b + 0x2D6) != 0) && (pvars->i[0x2E4/4] == 0)) {
            moby->b[0x95] = 1;
            moby->b[0xBE] &= 0xFD;
            pvars->i[0x2D8/4] = 0;
            if (pvars->i[0x2D0/4] < 0xFA) {
                pvars->i[0x2D0/4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234/2] == 1) {
            pvars->f[0xA0/4] = 0.06981317f;
            func_L01_004450F0(moby, 0xD, 2);
            if (moby->b[0x43] != 6) {
                func_003C3A10(moby, 6, 0, 8);
            }
        }
        break;
    case 2:
        if ((pvars->h[0x234/2] != 1) && (moby->b[0x20] != 0x14) && (moby->b[0x20] != 0xE) && (moby->b[0x20] != 0x10)) {
            if (moby->b[0x43] != 7) {
                func_003C3A10(moby, 7, 0, 8);
            }
            func_L01_004450F0(moby, 9, 1);
            pvars->q[0x340/16] = pvars->q[0x220/16];
            pvars->i[0x2D0/4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 3:
        {
            s32 r;
            pvars->c[0x1A9] = 1;
            r = func_L01_00454370(moby, pvars->b + 0x160);
            if (r & 1) {
                func_L02_003516A8(moby);
                func_L01_00315900(moby, 0, 0);
                return;
            }
            if (r & 2) {
                if (pvars->h[0x234/2] == 1) {
                    if (func_L24_003554A8(moby) != 0) {
                        func_L01_004450F0(moby, 0xD, 2);
                        if (moby->b[0x43] != 6) {
                            func_003C3A10(moby, 6, 0, 8);
                        }
                    } else {
                        func_L01_004450F0(moby, 0xC, 2);
                        if (moby->b[0x43] != 7) {
                            func_003C3A10(moby, 7, 0, 8);
                        }
                    }
                } else {
                    if (moby->b[0x43] != 7) {
                        func_003C3A10(moby, 7, 0, 8);
                    }
                    func_L01_004450F0(moby, 9, 1);
                    pvars->q[0x340/16] = pvars->q[0x220/16];
                    pvars->i[0x2D0/4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
                }
            }
        }
        break;
    case 4:
        moby->f[0x18/4] -= 0.24000001f;
        break;
    }
                switch (moby->b[0x20]) {                    /* switch 2 */
                case 1:
                case 26:
                    break;
                case 2:                             /* switch 2 */
                    pvars->f[0xA0/4] = 0.61086524f;
                    func_L01_0045BD78(moby, D_L24_001DD52C * 0.00040000002f, D_L24_001DD528 * 0.020000001f, D_L24_001DD534 * 0.017453292f * 0.00040000002f, D_L24_001DD530 * 0.017453292f * 0.020000001f);
                    if (func_L01_0045BE38(moby, D_L24_0021D600[pvars->i[0x2F4/4]]) != 0) {
                        func_L01_004450F0(moby, 4, -1);
                        if (moby->b[0x43] != 2) {
                            func_003C3A10(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 4:                             /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        path_index = pvars->i[0x2F4/4];
                        if (path_index != -1) {
                            temp_16 = moby->b + 0x10;
                            path = D_L24_0021D600[path_index];
                            start_distance = func_0038CF38(temp_16, (u8 *)path + 0x10);
                            if (func_0038CF38(temp_16, (u8 *)path + (*path * 0x10)) < start_distance) {
                                func_L01_0045C150(moby, D_L24_0021D600[pvars->i[0x2F4/4]], 0, *path - 1);
                            } else {
                                func_L01_0045C150(moby, D_L24_0021D600[pvars->i[0x2F4/4]], *path - 1, 0);
                            }
                            func_L01_004450F0(moby, 2, -1);
                            if (moby->b[0x43] != 4) {
                                func_003C3A10(moby, 4, 0, 0x11);
                            }
                        } else {
                            func_L01_004450F0(moby, 6, -1);
                            if (moby->b[0x43] != 4) {
                                func_003C3A10(moby, 4, 0, 0x11);
                            }
                        }
                    }
                    func_L01_0045AA10(moby, moby->f[0xF8/4]);
                    break;
                case 6:                             /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        func_L01_0045BD78(moby, D_L24_001DD52C * 0.00040000002f, D_L24_001DD528 * 0.020000001f, D_L24_001DD534 * 0.017453292f * 0.00040000002f, D_L24_001DD530 * 0.017453292f * 0.020000001f);
                        func_L01_00443B88(&point, 4.0f, 6.0f);
                        vec_add_ab(pvars->b + 0x300, &point, moby->b + 0x10);
                    }
                    goal = pvars->b + 0x300;
                    func_L01_0045A748(moby, goal);
                    if (func_0038CF38(moby->b + 0x10, goal) < 2.0f) {
                        func_L01_004450F0(moby, 4, -1);
                        if (moby->b[0x43] != 2) {
                            func_003C3A10(moby, 2, 0, 0x11);
                        }
                    }
                    break;
                case 9:                             /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        func_L01_0045BD78(moby, D_L24_001DD51C * 0.00040000002f, D_L24_001DD518 * 0.020000001f, D_L24_001DD524 * 0.017453292f * 0.00040000002f, D_L24_001DD520 * 0.017453292f * 0.020000001f);
                    }
                    func_L01_0045A748(moby, (pvars->b + 0x340));
                    if (func_L24_003556A8(moby) == 1) {
                        func_L01_004450F0(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 0xC);
                        }
                    }
                    if ((func_0038CF38(moby->b + 0x10, (pvars->b + 0x340)) < 6.0f) || (pvars->i[0x330/4] >= 0xD)) {
                        func_L01_004450F0(moby, 0xA, -1);
                        if (moby->b[0x43] != 0xB) {
                            func_003C3A10(moby, 0xB, 0, 7);
                        }
                    }
                    break;
                case 10:                             /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        func_L01_004450F0(moby, 4, -1);
                        if (moby->b[0x43] != 1) {
                            func_003C3A10(moby, 1, 0, 7);
                        }
                    }
                    break;
                case 8:                             /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        func_L01_0045BD78(moby, D_L24_001DD51C * 0.00040000002f, D_L24_001DD518 * 0.020000001f, D_L24_001DD524 * 0.017453292f * 0.00040000002f, D_L24_001DD520 * 0.017453292f * 0.020000001f);
                    }
                    temp_16_3 = (u8 *)&D_L24_001DF600[pvars->i[0x32C/4]];
                    temp_18_2 = temp_16_3 + 0x30;
                    if (func_0038CF38((moby->b + 0x10), temp_18_2) < 0.5f) {
                        func_L01_0045BD10(moby, ((G_00352060 *)temp_16_3)->f[0x78/4]);
                    } else {
                        func_L01_0045A748(moby, temp_18_2);
                    }
                    if ((func_0038CF38((moby->b + 0x10), temp_16_3 + 0x30) < 0.5f) && (func_0038DBA0(moby->f[0xF8/4], ((G_00352060 *)temp_16_3)->f[0x78/4]) < 0.17453292f)) {
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 8);
                        }
                        func_L01_004450F0(moby, 0x18, -1);
                    }
                    break;
                case 12:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        if (moby->b[0x43] == 7) {
                            func_L01_0045BD78(moby, D_L24_001DD51C * 0.00040000002f, D_L24_001DD518 * 0.020000001f, D_L24_001DD524 * 0.017453292f * 0.00040000002f, D_L24_001DD520 * 0.017453292f * 0.020000001f);
                        } else {
                            func_L01_0045BD78(moby, D_L24_001DD52C * 0.00040000002f, D_L24_001DD528 * 0.020000001f, D_L24_001DD534 * 0.017453292f * 0.00040000002f, D_L24_001DD530 * 0.017453292f * 0.020000001f);
                        }
                        func_L01_00459188(moby, pvars->p[0x230/4], (pvars->b + 0x360));
                        pvars->f[0x354/4] = (f32) (func_L01_00443A18(D_L24_001DD564, D_L24_001DD568) * 0.017453292f);
                    }
                    if (func_L24_003556A8(moby) == 1) {
                        func_L01_004450F0(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 0xC);
                        }
                    }
                    if ((pvars->i[0x330/4] >= 3) && (func_L24_003556A8(moby) == 1)) {
                        func_L01_004450F0(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 4);
                        }
                    }
                    follow_target = pvars->p[0x230/4];
                    if (follow_target != pvars->p[0x3B0/4]) {
                        func_L01_00459188(moby, follow_target, (pvars->b + 0x360));
                    }
                    func_L01_00458F78(moby, (pvars->b + 0x360), 0, 0);
                    func_L01_0045A7A8(moby, (pvars->b + 0x360), pvars->f[0x354/4]);
                    if ((func_0038CF38(moby->b + 0x10, pvars->b + 0x220) < D_L24_001DD53C) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) < (D_L24_001DD538 * 0.017453292f))) {
                        if (func_00382468(2) != 0) {
                            if (moby->b[0x43] != 0xF) {
                                func_003C3A10(moby, 0xF, 0, 8);
                            }
                            func_L01_004450F0(moby, 0x12, -1);
                        } else {
                            if (moby->b[0x43] != 0x10) {
                                func_003C3A10(moby, 0x10, 0, 8);
                            }
                            func_L01_004450F0(moby, 0x12, -1);
                        }
                    }
                    break;
                case 14:                            /* switch 2 */
                    if (((u32) (moby->b[0x42] - 8) < 2U) && (pvars->p[0x2DC/4] == 0) && (func_L01_004395E0(moby) > 9.0f) && (func_003C2F58(moby, 0, &point), (func_L01_003FB640(&point, 1, moby, D_L24_001DD540) != 0))) {
                        G_00352060 *e = (G_00352060 *) D_L24_001E8F58[0];
                        if ((e != 0) && (e == pvars->p[0x2E0/4])) {
                            pvars->p[0x2DC/4] = e;
                            e->i[0x98/4] = 0;
                            temp_4_5 = pvars->p[0x2E0/4];
                            if (((G_00352060 *)temp_4_5)->h[0xAA/2] == 0x1663) {
                                ((G_00352060 *)temp_4_5)->c[0xBC] = 1;
                            }
                        }
                    }
                    if (pvars->p[0x2E0/4] != 0) {
                        func_L01_0045AA10(moby, func_0038D160(((G_00352060 *)(pvars->p[0x2E0/4]))->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)(pvars->p[0x2E0/4]))->f[0x14/4] - moby->f[0x14/4]));
                    } else {
                        func_L01_0045A9F0(moby);
                    }
                    if (func_L01_0044E1B8(moby, 18.0f) != 0) {
                        if (pvars->p[0x2DC/4] != 0) {
                            func_L01_004450F0(moby, 0x10, -1);
                            if (moby->b[0x43] != 0xA) {
                                func_003C3A10(moby, 0xA, 0, ((s32) func_003824E0(6.0f, 10.0f) * 5 + 2) / 6);
                            }
                        } else if (func_L24_003554A8(moby) != 0) {
                            func_L01_004450F0(moby, 0xD, -1);
                            if (func_0038CF38(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 6) {
                                func_003C3A10(moby, 6, 0, 8);
                            }
                        }
                    }
                    temp_2 = pvars->p[0x2E0/4];
                    if ((temp_2 == 0) || (temp_3 = ((G_00352060 *)temp_2)->b[0x20], (temp_3 == 0xFE)) || (temp_3 == 0xFD)) {
                        if (func_L24_003554A8(moby) != 0) {
                            func_L01_004450F0(moby, 0xD, -1);
                            if (func_0038CF38(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 6) {
                                func_003C3A10(moby, 6, 0, 8);
                            }
                        } else {
                            func_L01_004450F0(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                func_003C3A10(moby, 7, 0, 8);
                            }
                        }
                        if (pvars->i[0x33C/4] != 0) {
                            func_L01_004450F0(moby, 0xB, -1);
                            if (moby->b[0x43] != 4) {
                                func_003C3A10(moby, 4, 0, 0xC);
                            }
                            pvars->i[0x33C/4] = 0;
                        }
                    }
                    if (pvars->i[0x2F0/4] != 0) {
                        func_L01_004450F0(moby, 0xC, -1);
                        if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                            if (moby->b[0x43] != 4) {
                                func_003C3A10(moby, 4, 0, 8);
                            }
                        } else if (moby->b[0x43] != 7) {
                            func_003C3A10(moby, 7, 0, 8);
                        }
                    }
                    break;
                case 15:                            /* switch 2 */
                    if (func_L24_00351FD8(moby->b) != 0) {
                        if (moby->b[0x43] != 0xA) {
                            func_003C3A10(moby, 0xA, 0, ((s32) func_003824E0(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        func_L01_004450F0(moby, 0x10, -1);
                    } else {
                        func_L01_004450F0(moby, 0x11, -1);
                        if (moby->b[0x43] != 5) {
                            func_003C3A10(moby, 5, 0, 5);
                        }
                    }
                    break;
                case 17:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        func_L01_0045BD78(moby, D_L24_001DD52C * 0.00040000002f, D_L24_001DD528 * 0.020000001f, D_L24_001DD534 * 0.017453292f * 0.00040000002f, D_L24_001DD530 * 0.017453292f * 0.020000001f);
                    }
                    func_L01_0045A7A8(moby, pvars->b + 0x220, 0.43633232f);
                    if (func_L24_00351FD8(moby->b) != 0) {
                        if (moby->b[0x43] != 0xA) {
                            func_003C3A10(moby, 0xA, 0, ((s32) func_003824E0(6.0f, 10.0f) * 5 + 2) / 6);
                        }
                        func_L01_004450F0(moby, 0x10, -1);
                    }
                    break;
                case 16:                            /* switch 2 */
                    temp_2_2 = pvars->p[0x230/4];
                    func_L01_0045BD10(moby, func_0038D160(((G_00352060 *)temp_2_2)->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)temp_2_2)->f[0x14/4] - moby->f[0x14/4]));
                    if ((moby->b[0x42] == 0xA) && (func_L01_0044E1B8(moby, 16.5f) != 0)) {
                        vec_sub_ab(&point, pvars->b + 0x220, ((G_00352060 *)pvars->p[0x2DC/4])->b + 0x10);
                        func_0038CF68(&point, &point, D_L24_001DD55C * 0.020000001f);
                        point.f[2] = func_L01_00447878(pvars->p[0x2DC/4] + 0x10, pvars->b + 0x220, 0, D_L24_001DD55C * 0.020000001f, -(D_L24_001DD560 * 0.00040000002f));
                        temp_6 = pvars->p[0x2DC/4];
                        func_L24_0034E250(moby, &point, temp_6 + 0x10, temp_6 + 0xF0, ((G_00352060 *)(pvars->p[0x2E0/4]))->h[0xAA/2], D_L24_001DD560 * 0.00040000002f, (f32) pvars->b[0x45]);
                        func_003C2880(pvars->p[0x2DC/4]);
                        pvars->p[0x2DC/4] = 0;
                    }
                    if (moby->b[0x60] & 2) {
                        if (func_00382468(2) != 0) {
                            if (moby->b[0x43] != 0xB) {
                                func_003C3A10(moby, 0xB, 0, 8);
                            }
                            func_L01_004450F0(moby, 0x13, -1);
                            break;
                        }
                        if (func_L24_003554A8(moby) != 0) {
                            func_L01_004450F0(moby, 0xD, -1);
                            if (moby->b[0x43] != 6) {
                                func_003C3A10(moby, 6, 0, 8);
                            }
                            if ((func_0038CF38(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                func_003C3A10(moby, 4, 0, 8);
                            }
                        } else {
                            func_L01_004450F0(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                func_003C3A10(moby, 7, 0, 8);
                            }
                            if (pvars->i[0x33C/4] != 0) {
                                func_L01_004450F0(moby, 0xB, -1);
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 0xC);
                                }
                                pvars->i[0x33C/4] = 0;
                            }
                        }
                    }
                    break;
                case 19:                            /* switch 2 */
                    if (moby->b[0x60] & 2) {
                        if (func_L24_003554A8(moby) != 0) {
                            func_L01_004450F0(moby, 0xD, -1);
                            if (moby->b[0x43] != 6) {
                                func_003C3A10(moby, 6, 0, 8);
                            }
                            if ((func_0038CF38(moby->b + 0x10, pvars->p[0x2E0/4] + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                func_003C3A10(moby, 4, 0, 8);
                            }
                        } else {
                            func_L01_004450F0(moby, 0xC, -1);
                            if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                func_003C3A10(moby, 7, 0, 8);
                            }
                            if (pvars->i[0x33C/4] != 0) {
                                func_L01_004450F0(moby, 0xB, -1);
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 0xC);
                                }
                                pvars->i[0x33C/4] = 0;
                            }
                        }
                    }
                    break;
                case 13:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        if (moby->b[0x43] == 7) {
                            func_L01_0045BD78(moby, D_L24_001DD51C * 0.00040000002f, D_L24_001DD518 * 0.020000001f, D_L24_001DD524 * 0.017453292f * 0.00040000002f, D_L24_001DD520 * 0.017453292f * 0.020000001f);
                        } else {
                            func_L01_0045BD78(moby, D_L24_001DD52C * 0.00040000002f, D_L24_001DD528 * 0.020000001f, D_L24_001DD534 * 0.017453292f * 0.00040000002f, D_L24_001DD530 * 0.017453292f * 0.020000001f);
                        }
                        if (pvars->p[0x2E0/4] != 0) {
                            func_L01_00459188(moby, pvars->p[0x2E0/4], pvars->b + 0x360);
                        }
                    }
                    if (pvars->i[0x2F0/4] != 0) {
                        func_L01_004450F0(moby, 0xC, -1);
                        if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, ((G_00352060 *)pvars->p[0x230/4])->b + 0x10) < 6.0f)) {
                            if (moby->b[0x43] != 4) {
                                func_003C3A10(moby, 4, 0, 8);
                            }
                        } else if (moby->b[0x43] != 7) {
                            func_003C3A10(moby, 7, 0, 8);
                        }
                    } else {
                        G_00352060 *t = pvars->p[0x2E0/4];
                        if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD)) {
                            if (func_L24_003554A8(moby) != 0) {
                                func_L01_004450F0(moby, 0xD, -1);
                                if (moby->b[0x43] != 6) {
                                    func_003C3A10(moby, 6, 0, 8);
                                }
                                if ((func_0038CF38(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < 6.0f) && (moby->b[0x43] != 4)) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else {
                                func_L01_004450F0(moby, 0xC, -1);
                                if ((pvars->b[0x5F] == 0) && (func_0038CF38(moby->b + 0x10, ((G_00352060 *)pvars->p[0x230/4])->b + 0x10) < 6.0f)) {
                                    if (moby->b[0x43] != 4) {
                                        func_003C3A10(moby, 4, 0, 8);
                                    }
                                } else if (moby->b[0x43] != 7) {
                                    func_003C3A10(moby, 7, 0, 8);
                                }
                                if (pvars->i[0x33C/4] != 0) {
                                    func_L01_004450F0(moby, 0xB, -1);
                                    if (moby->b[0x43] != 4) {
                                        func_003C3A10(moby, 4, 0, 0xC);
                                    }
                                    pvars->i[0x33C/4] = 0;
                                }
                            }
                        } else {
                            if (t != pvars->p[0x3B0/4]) {
                                func_L01_00459188(moby, t, pvars->b + 0x360);
                            }
                            func_L01_00458F78(moby, pvars->b + 0x360, 0, 0);
                            func_L01_0045A748(moby, pvars->b + 0x360);
                            if (((G_00352060 *)pvars->p[0x2E0/4])->h[0xAA/2] == 0x1663) {
                                if ((func_0038CF38(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < D_L24_001DD554) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(((G_00352060 *)pvars->p[0x2E0/4])->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)pvars->p[0x2E0/4])->f[0x14/4] - moby->f[0x14/4])) < (D_L24_001DD550 * 0.017453292f))) {
                                    if (fabs_asm(moby->f[0x18/4] - ((G_00352060 *)pvars->p[0x2E0/4])->f[0x18/4]) < D_L24_001DD558) {
                                        if (moby->b[0x43] != 8) {
                                            func_003C3A10(moby, 8, 0, 8);
                                        }
                                        func_L01_004450F0(moby, 0xE, -1);
                                    } else {
                                        if (moby->b[0x43] != 9) {
                                            func_003C3A10(moby, 9, 0, 8);
                                        }
                                        func_L01_004450F0(moby, 0xE, -1);
                                    }
                                }
                            } else if ((func_0038CF38(moby->b + 0x10, ((G_00352060 *)pvars->p[0x2E0/4])->b + 0x10) < D_L24_001DD554) && (func_0038DBA0(moby->f[0xF8/4], func_0038D160(((G_00352060 *)pvars->p[0x2E0/4])->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)pvars->p[0x2E0/4])->f[0x14/4] - moby->f[0x14/4])) < (D_L24_001DD550 * 0.017453292f))) {
                                if ((fabs_asm(moby->f[0x18/4] - ((G_00352060 *)pvars->p[0x2E0/4])->f[0x18/4]) < D_L24_001DD558) || (((G_00352060 *)pvars->p[0x2E0/4])->h[0xAA/2] == 0x1663)) {
                                    if (moby->b[0x43] != 8) {
                                        func_003C3A10(moby, 8, 0, 8);
                                    }
                                    func_L01_004450F0(moby, 0xE, -1);
                                } else {
                                    if (moby->b[0x43] != 9) {
                                        func_003C3A10(moby, 9, 0, 8);
                                    }
                                    func_L01_004450F0(moby, 0xE, -1);
                                }
                            } else if (*(u8 *)&D_L24_001DF0C0 == (u8)((s32)moby >> 8)) {
                                func_L01_00456230(pvars->p[0x2E0/4], 0);
                                func_L24_003554A8(moby);
                            }
                            if (func_L24_003556A8(moby) == 1) {
                                func_L01_004450F0(moby, 0x18, -1);
                                if (moby->b[0x43] != 3) {
                                    func_003C3A10(moby, 3, 0, 0xC);
                                }
                            }
                        }
                    }
                    break;
                case 18:                            /* switch 2 */
                    temp_2_6 = pvars->p[0x230/4];
                    func_L01_0045AA10(moby, func_0038D160(((G_00352060 *)temp_2_6)->f[0x10/4] - moby->f[0x10/4], ((G_00352060 *)temp_2_6)->f[0x14/4] - moby->f[0x14/4]));
                    if (moby->b[0x60] & 2) {
                        if ((func_0038CF38((moby->b + 0x10), pvars->b + 0x220) > D_L24_001DD53C) || (func_0038DBA0(moby->f[0xF8/4], func_0038D160(pvars->f[0x220/4] - moby->f[0x10/4], pvars->f[0x224/4] - moby->f[0x14/4])) > (D_L24_001DD538 * 0.017453292f))) {
                            if ((pvars->b[0x5F] == 0) && (func_0038CF38((moby->b + 0x10), pvars->p[0x230/4] + 0x10) < 6.0f)) {
                                if (moby->b[0x43] != 4) {
                                    func_003C3A10(moby, 4, 0, 8);
                                }
                            } else if (moby->b[0x43] != 7) {
                                func_003C3A10(moby, 7, 0, 8);
                            }
                            func_L01_004450F0(moby, 0xC, -1);
                        } else if (func_00382468(2) != 0) {
                            if (moby->b[0x43] != 0xF) {
                                func_003C3A10(moby, 0xF, 0, 8);
                            }
                            func_L01_004450F0(moby, 0x12, -1);
                        } else {
                            if (moby->b[0x43] != 0x10) {
                                func_003C3A10(moby, 0x10, 0, 8);
                            }
                            func_L01_004450F0(moby, 0x12, -1);
                        }
                    }
                    if ((func_L01_004395E0(moby) > 10.0f) && (moby->b[0x42] == 0xF)) {
                        func_L01_004468C8(moby, 0, D_L24_001DD540, (pvars->b[0x5F] != 0) ? 0x08010001 : 0x08000001, (f32) pvars->b[0x44], D_L24_001DD544, 0, 1, 0);
                    } else if ((func_L01_004395E0(moby) > 10.0f) && (moby->b[0x42] == 0x10)) {
                        func_L01_004468C8(moby, 1, D_L24_001DD540, (pvars->b[0x5F] != 0) ? 0x08010001 : 0x08000001, (f32) pvars->b[0x44], D_L24_001DD544, 0, 1, 0);
                    }
                    break;
                case 24:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        point.f[0] = func_0038D098(moby->f[0xF8/4]) * 7.5f;
                        temp_f0 = func_0038D0B0(moby->f[0xF8/4]) * 7.5f;
                        point.f[2] = 0.0f;
                        point.f[1] = temp_f0;
                        vec_add_ab(&point, moby->b + 0x10, &point);
                        pvars->f[0x308/4] = func_003C3D30(&point, 0, 0, 0.5f);
                        pvars->f[0x30C/4] = (f32) moby->f[0x18/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t;
                        moby->f[0x48/4] = 1.0f;
                        t = func_L01_004395E0(moby);
                        if ((t > 11.0f) && (t < 22.0f)) {
                            func_0038CF68(&sp30, moby->b + 0xC0, 0.3409091f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        }
                        if ((t > 11.0f) && (t < 17.0f)) {
                            func_003C41A0(&point.f[2], pvars->f[0x308/4] + 1.5f, pvars->b + 0x320, 0.016666668f, 0.11904763f, 0.25f);
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            if (fabs_asm(pvars->f[0x308/4] - pvars->f[0x30C/4]) > 6.0f) {
                                moby->f[0x48/4] = 0.35f;
                            } else {
                                moby->f[0x48/4] = 0.8f;
                            }
                            func_003C41A0(&point.f[2], pvars->f[0x308/4], pvars->b + 0x320, 0.021428572f, 0.15f, 0.3f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            func_L01_0045AA30(moby, &offset);
                        }
                        if (moby->b[0x60] & 2) {
                            pvars->f[0xA0/4] = 0.06981317f;
                            func_L01_004450F0(moby, 0xD, 2);
                            if (moby->b[0x43] != 6) {
                                func_003C3A10(moby, 6, 0, 8);
                            }
                        }
                    }
                    break;
                case 20:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        moby_class = moby->p[0x24/4];
                        mode_bits = moby->uh[0x34/2] & 0xFFBE;
                        moby->uh[0x34/2] = mode_bits;
                        moby->uh[0x34/2] = (u16) (mode_bits | (((G_00352060 *)moby_class)->uh[0x44/2] & 0x1000));
                        moby->i[0x98/4] = (s32) ((G_00352060 *)moby_class)->i[0x10/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t = func_L01_004395E0(moby);
                        landing_cuboid = (u8 *)&D_L24_001DF600[(t < 17.0f) ? pvars->i[0x324/4] : pvars->i[0x328/4]];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            func_0038CF68(&sp30, moby->b + 0xC0, 0.18181819f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        } else {
                            moby->f[0x48/4] = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t < 17.0f) {
                                moby->f[0x48/4] = 0.5f;
                                func_003C41A0(&point.f[2], ((G_00352060 *)landing_cuboid)->f[0x38/4] + 1.5f, pvars->b + 0x320, 0.25f, 0.03125f, 0.375f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            func_003C4138(moby->b + 0x48, 0.75f, 0.2f);
                            func_003C41A0(&point.f[2], ((G_00352060 *)landing_cuboid)->f[0x38/4], pvars->b + 0x320, 0.3f, 0.3f, 0.48000002f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            func_L01_0045AA30(moby, &offset);
                        }
                        if (func_L01_0044E1B8(moby, 31.0f) != 0) {
                            moby->f[0x48/4] = 1.0f;
                            pvars->f[0xA0/4] = 0.06981317f;
                            if (moby->b[0x43] != 8) {
                                func_003C3A10(moby, 8, 0, 8);
                            }
                            func_L01_004450F0(moby, 0xE, 2);
                            pvars->c[0x1A9] = 1;
                        }
                    }
                    break;
                case 11:                            /* switch 2 */
                    point.f[0] = 443.82f;
                    point.f[2] = 21.11f;
                    point.f[1] = 137.81f;
                    func_L01_0045BD10(moby, func_0038D160(443.82f - moby->f[0x10/4], 137.81f - moby->f[0x14/4]));
                    if (func_0038DBA0(moby->f[0xF8/4], func_0038D160(point.f[0] - moby->f[0x10/4], point.f[1] - moby->f[0x14/4])) < 0.10471976f) {
                        func_L01_004450F0(moby, 0x18, -1);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 0xC);
                        }
                        pvars->i[0x33C/4] = 0;
                    }
                    break;
                case 21:                            /* switch 2 */
                    if (func_L01_004561B8(moby) != 0) {
                        jump_class = moby->p[0x24/4];
                        jump_mode_bits = moby->uh[0x34/2] & 0xFFBE;
                        moby->uh[0x34/2] = jump_mode_bits;
                        moby->uh[0x34/2] = (u16) (jump_mode_bits | (((G_00352060 *)jump_class)->uh[0x44/2] & 0x1000));
                        moby->i[0x98/4] = (s32) ((G_00352060 *)jump_class)->i[0x10/4];
                    }
                    if (moby->b[0x42] == 3) {
                        f32 t = func_L01_004395E0(moby);
                        jump_cuboid = (u8 *)&D_L24_001DF600[(t < 17.0f) ? pvars->i[0x324/4] : pvars->i[0x328/4]];
                        if ((t > 11.0f) && (t < 22.0f)) {
                            func_0038CF68(&sp30, moby->b + 0xC0, 0.18181819f);
                            vec_add_ba(&point, moby->b + 0x10, &sp30);
                        } else {
                            moby->f[0x48/4] = 1.0f;
                        }
                        if (t > 11.0f) {
                            if (t <= 17.0f) {
                                moby->f[0x48/4] = 0.75f;
                                func_003C41A0(&point.f[2], ((G_00352060 *)jump_cuboid)->f[0x38/4] + 1.5f, pvars->b + 0x320, 0.25f, 0.013888889f, 0.275f);
                            }
                        }
                        if (t == 17.0f) {
                            pvars->i[0x320/4] = 0;
                        }
                        if ((t > 17.0f) && (t < 22.0f)) {
                            func_003C4138(moby->b + 0x48, 1.0f, 0.075f);
                            func_003C41A0(&point.f[2], ((G_00352060 *)jump_cuboid)->f[0x38/4], pvars->b + 0x320, 0.060000002f, 0.90000004f, 0.96000004f);
                        }
                        if ((t > 11.0f) && (t < 22.0f)) {
                            vec_sub_ab(&offset, &point, moby->b + 0x10);
                            func_L01_0045AA30(moby, &offset);
                        }
                        if (func_L01_0044E1B8(moby, 31.0f) != 0) {
                            moby->f[0x48/4] = 1.0f;
                            pvars->f[0xA0/4] = 0.06981317f;
                            if (moby->b[0x43] != 8) {
                                func_003C3A10(moby, 8, 0, 8);
                            }
                            func_L01_004450F0(moby, 0xE, 2);
                            pvars->c[0x1A9] = 1;
                        }
                    }
                    break;
                case 7:                             /* switch 2 */
                    if (((s32) D_L24_001DF0C0 >= 3) && ((temp_16_8 = D_L24_001DF51C + (pvars->i[0x2EC/4] << 8), temp_4_8 = func_00382348(temp_16_8), (temp_16_8 == 0)) || (temp_3_5 = ((G_00352060 *)temp_16_8)->b[0x20], (temp_3_5 == 0xFE)) || (temp_3_5 == 0xFD) || (*temp_4_8 <= 0.0f)) && (pvars->h[0x234/2] == 1)) {
                        func_L01_004450F0(moby, 0x14, 2);
                        if (moby->b[0x43] != 3) {
                            func_003C3A10(moby, 3, 0, 8);
                        }
                    }
                    break;
                }
            vec_sub_ba(&point, moby->b + 0x10, &start_pos);
            if ((func_0038CED8(&point) < 0.060000002f) && ((temp_3_6 = moby->b[0x20], (temp_3_6 == 0xC)) || (temp_3_6 == 9) || (temp_3_6 == 0xD))) {
                pvars->i[0x330/4] = (s32) (pvars->i[0x330/4] + 1);
            } else {
                func_0038CAD0(pvars->b + 0x330);
            }
            if (((u32) (moby->b[0x20] - 0x14) >= 2U) && (func_L01_004513A8(moby->b + 0x10, 0, 0) < 0.1f)) {
                temp_3_7 = moby->b[0x95];
                if (temp_3_7 != 4) {
                if ((temp_3_7 != 3) && ((func_003D5630() == 0) || (func_003D5630() == 1))) {
                    func_L01_004450F0(moby, 0x17, 4);
                    if (moby->b[0x43] != 0xE) {
                        func_003C3A10(moby, 0xE, 6, 5);
                    }
                    water_z = moby->b + 0x18;
                    offset.q = moby->q[0x10/16];
                    func_L01_003016B0(&offset, 3, 3.25f, 1.025f);
                    for (ripples_left = 2; ripples_left >= 0; ripples_left--) {
                        sp30.f[0] = moby->f[0x10/4] + func_003824E0(-0.3f, 0.3f);
                        temp_f1 = moby->f[0x14/4] + func_003824E0(-0.3f, 0.3f);
                        sp30.f[2] = moby->f[0x18/4];
                        sp30.f[1] = temp_f1;
                        func_L01_0046A938(&sp30, water_z, -1, func_003824E0(0.5f, 0.75f), 5250.0f);
                    }
                    drops_left = 0xF;
                    do {
                        drops_left -= 1;
                        angle = func_00382538();
                        speed = func_003824E0(0, 0.060000002f);
                        sp30.f[0] = func_0038D098(angle) * speed;
                        sp30.f[1] = func_0038D0B0(angle) * speed;
                        sp30.f[2] = func_003824E0(0.060000002f, 0.16000001f);
                        sp40.f[0] = moby->f[0x10/4] + (sp30.f[0] * 8.0f);
                        sp40.f[1] = moby->f[0x14/4] + (sp30.f[0] * 8.0f);
                        sp40.f[2] = moby->f[0x18/4] - func_003824E0(0, 0.2f);
                        variant = func_00382468(2);
                        func_L01_00468A68(&sp40, &sp30, variant, func_00382498(0x5A, 0x78));
                    } while (drops_left >= 0);
                }
                }
            }
            func_L24_003552F8(moby);
}
/* localdecomp:end func_L24_00352060 */
