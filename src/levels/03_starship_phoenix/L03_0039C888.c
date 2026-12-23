#include "common.h"

/* localdecomp:start func_L03_0039C888 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_00142CBE[]; __asm__(".extern D_00142CBE, 16");
extern u8 D_001426EB[]; __asm__(".extern D_001426EB, 16");
extern s32 D_001D6694_sda; __asm__(".extern D_001D6694_sda, 4");
extern f32 D_001DE380_sda[2]; __asm__(".extern D_001DE380_sda, 8");
extern f32 D_001DE388_sda[2]; __asm__(".extern D_001DE388_sda, 8");
extern u8 D_001A4C60[];
extern u128_t *D_L03_0021D8C0_0039C888[]; __asm__(".extern D_L03_0021D8C0_0039C888, 16");
extern void func_L03_0039D038();
extern void func_003C2880();
extern s32 func_L01_004BA800();
extern void func_L03_0039D188();
extern f32 func_0038CF38();
extern void func_L01_0045A9F0();
extern s32 func_0038CAD0();
extern s32 func_00382498();
extern s32 func_00382468();
extern void func_003C3A10();
extern void func_L01_004450F0();
extern s32 func_L01_00456500();
extern void func_L01_00458F78();
extern void func_L03_0039D6A8();
extern void func_L03_0039D4D8();
extern void func_L01_0045A748();
extern void func_L03_0039D380();
extern void func_L03_0039D418();
extern f32 func_L01_0040E570();
extern f32 func_L01_004395E0();
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038CB00();
extern s32 func_L01_004561B8();

typedef struct S_0039C888 S_0039C888;
typedef struct T_0039C888 T_0039C888;
struct T_0039C888 {
    u8 p0[0x120]; u8 x120[0x80]; u8 x1A0[0x174]; s32 x314; u8 p318[4]; s32 x31C; u8 p320[0x10];
    f32 x330; f32 x334; s16 x338; s16 x33A; s16 x33C; s16 x33E; s32 x340;
};
struct S_0039C888 {
    u8 p0[0x10]; u8 x10[8]; f32 x18; u8 p1C[4]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u16 x34;
    u8 p36[0xC]; u8 x42; u8 x43; u8 p44[0x1C]; u8 x60; u8 p61[7]; T_0039C888 *x68; u8 p6C[0x8C]; f32 xF8;
};

/* Update of a character that either follows the hero around (idle, walk, run) or goes round a
   path, now and then stopping to perform animations or climbing up and down at the first nodes. */
void func_L03_0039C888(S_0039C888 *moby) {
    T_0039C888 *pvars;
    f32 distance;
    int roll;
    func_L03_0039D038(moby);
    if (D_00142CBE[0] != 0) {
        func_003C2880(moby);
        return;
    }
    if (D_001D6694_sda == 2) {
        moby->x31 = 0;
        moby->x34 |= 1;
        return;
    }
    if (func_L01_004BA800() == 0) {
        moby->x31 = 1;
        moby->x34 &= 0xFFFE;
    }
    func_L03_0039D188(moby);
    pvars = moby->x68;
    distance = func_0038CF38(moby->x10, D_001A4C60);
    switch (moby->x20) {
    case 1:
        func_L01_0045A9F0(moby);
        if (func_0038CAD0(&pvars->x340)) {
            roll = func_00382498(600, 900);
            pvars->x340 = (roll * 5 + 2) / 6;
            if (func_00382468(2)) {
                if (moby->x43 != 8) func_003C3A10(moby, 8, 0, 8);
            } else {
                if (moby->x43 != 3) func_003C3A10(moby, 3, 0, 8);
            }
            func_L01_004450F0(moby, 4, -1);
        }
        if (distance > 10.0f) {
            if (func_L01_00456500(D_001A4C60, pvars->x31C) == 0) {
                if (distance >= 18.0f) {
                    func_L03_0039D4D8(moby, pvars);
                } else {
                    func_L03_0039D418(moby, pvars);
                }
            }
        }
        break;
    case 4:
    case 5:
        if (moby->x60 & 2) {
            func_L03_0039D380(moby, pvars);
        }
        break;
    case 3:
        func_L01_00458F78(moby, pvars->x120, 0, 0);
        func_L03_0039D6A8(moby, pvars->x120, pvars);
        if (distance < 6.0f || func_L01_00456500(D_001A4C60, pvars->x31C) != 0) {
            func_L03_0039D380(moby, pvars);
        } else if (distance > 20.0f) {
            func_L03_0039D4D8(moby, pvars);
        }
        break;
    case 2:
        func_L01_00458F78(moby, pvars->x120, 0, 0);
        func_L01_0045A748(moby, pvars->x120);
        if (distance < 4.0f || func_L01_00456500(D_001A4C60, pvars->x31C) != 0) {
            func_L03_0039D380(moby, pvars);
        } else if (distance < 16.0f) {
            func_L03_0039D418(moby, pvars);
        }
        break;
    case 6: {
        u128_t *tab = D_L03_0021D8C0_0039C888[pvars->x314];
        u128_t v = tab[pvars->x338 + 1];
        func_L03_0039D6A8(moby, &v, pvars);
        if (D_001426EB[0] == 0 && func_00382468(0x2D0) == 0) {
            if (func_00382468(2)) {
                if (moby->x43 != 3) func_003C3A10(moby, 3, 0, 3);
            } else {
                if (moby->x43 != 8) func_003C3A10(moby, 8, 0, 3);
            }
            func_L01_004450F0(moby, 10, -1);
        } else {
            distance = func_L01_0040E570(moby->x10, (u8 *)tab + ((pvars->x338 << 4) + 0x10));
            if (distance < 0.0001f) {
                u128_t *t2 = D_L03_0021D8C0_0039C888[pvars->x314];
                u16 s = pvars->x338;
                pvars->x33E = s;
                pvars->x338 = s + (u16)pvars->x33A;
                if (pvars->x338 >= *(s32 *)t2) {
                    int n = *(u16 *)t2 - 2;
                    pvars->x33A = -1;
                    pvars->x338 = n;
                }
                if (pvars->x338 < 0) {
                    pvars->x338 = 1;
                    pvars->x33A = 1;
                }
                if (pvars->x33E < 2) {
                    if (func_00382468(4) == 0) {
                        pvars->x330 = moby->x18;
                        pvars->x334 = 0;
                        if (moby->x43 != 4) func_003C3A10(moby, 4, 0, 3);
                        func_L01_004450F0(moby, 7, -1);
                    }
                }
            }
        }
        break;
    }
    case 7:
        if (moby->x42 == 4 && func_L01_004395E0(moby) > 8.0f) {
            int i = pvars->x33E;
            pvars->x334 += (D_001DE380_sda[i] - pvars->x334) * 0.18f;
            moby->xF8 = func_0038DAB8(moby->xF8, func_0038DB00(D_001DE388_sda[i], moby->xF8) * 0.1f);
            moby->x18 = pvars->x330 + pvars->x334;
        }
        if (moby->x60 & 2) {
            roll = func_00382498(60, 120);
            pvars->x33C = (roll * 5 + 2) / 6;
            if (moby->x43 != 5) func_003C3A10(moby, 5, 0, 3);
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if (func_0038CB00(&pvars->x33C)) {
            if (moby->x43 != 6) func_003C3A10(moby, 6, 0, 3);
            func_L01_004450F0(moby, 9, -1);
        }
        break;
    case 9:
        if (moby->x42 == 6 && func_L01_004395E0(moby) > 1.0f) {
            pvars->x334 = pvars->x334 * 0.96000004f;
            moby->x18 = pvars->x330 + pvars->x334;
        }
        if (moby->x60 & 2) {
            if (moby->x43 != 1) func_003C3A10(moby, 1, 0, 3);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 10:
    case 11:
        if (moby->x60 & 2) {
            if (moby->x43 != 1) func_003C3A10(moby, 1, 0, 3);
            func_L01_004450F0(moby, 6, -1);
        }
        break;
    case 12:
        if (func_L01_004561B8(moby)) {
            pvars->x340 = func_00382498(0x177, 0x2EE);
        }
        if (func_0038CAD0(&pvars->x340)) {
            if (moby->x43 != 9) func_003C3A10(moby, 9, 0, 15);
            func_L01_004450F0(moby, 13, -1);
        }
        break;
    case 13:
        if (moby->x60 & 2) {
            if (moby->x43 != 7) func_003C3A10(moby, 7, 0, 15);
            func_L01_004450F0(moby, 12, -1);
        }
        break;
    }
    func_L03_0043BE98(moby, pvars->x1A0, 2, 4, moby->x20 == 1 || moby->x20 == 12);
}
/* localdecomp:end func_L03_0039C888 */

/* localdecomp:start func_L03_0039D038 */
extern f32 func_00431070(f32, f32);
extern void func_L03_0039D578(u8 *, u8 *);
extern void func_L03_0039D380(void *, void *);
extern void func_00446C10(u8 *, u8 *, u8 *);
extern u8 D_001426E8[];
extern u8 *D_001A71A0[];

/* First-frame setup of the character: walking parameters and an idle timer, then starts it on
   its path or standing, depending on D_001426E8. */
void func_L03_0039D038(u8 *moby) {
    u8 *pvars;
    f32 idle_time;
    if (moby[0x20] == 0) {
        pvars = *(u8 **)(moby + 0x68);
        idle_time = func_00431070(300.0f, 600.0f);
        *(f32 *)(pvars + 0x30) = 1.0f;
        *(f32 *)(pvars + 0x38) = 1.0f;
        *(f32 *)(pvars + 0x50) = 0.010053097f;
        *(f32 *)(pvars + 0x34) = 0.2f;
        *(f32 *)(pvars + 0x40) = 1.4835298f;
        *(f32 *)(pvars + 0x3C) = 1.0f;
        *(s32 *)(pvars + 0x340) = (s32)((idle_time * 5.0f + 2.0f) / 6.0f);
        *(f32 *)(pvars + 0x60) = 0.34906584f;
        *(f32 *)(pvars + 0x5C) = 0.00392f;
        *(f32 *)(pvars + 0x64) = 0.01f;
        *(f32 *)(pvars + 0x4C) = 0.50265485f;
        *(f32 *)(pvars + 0x54) = 0.010053097f;
        if (D_001426E8[0] != 0) {
            func_L03_0039D578(moby, pvars);
        } else {
            moby[0x30] = 0xFF;
            func_00446C10(moby, D_001A71A0[0], pvars + 0x120);
            func_L03_0039D380(moby, pvars);
        }
    }
}
/* localdecomp:end func_L03_0039D038 */

/* localdecomp:start func_L03_0039D188 */
extern u8 D_001426E0[];
extern u16 D_00143954[];
extern u16 D_001A864C[];
extern s32 D_L03_002E52F0[];
extern u8 D_001A4C60[];
extern s32 D_L03_001DF99C_0039D188;
extern s32 D_00142C10[];
extern u8 D_L03_001E24C0[];
extern s32 func_00382380_0039D188();
extern void func_L01_00456230();
extern void func_0039EF28();
extern void func_L03_0039D578();
extern f32 func_L01_0040E548();
extern void func_L01_004472C0();
extern s32 func_L01_00447490();
extern void func_003C3A10();
extern void func_L01_004450F0();

typedef struct {
    u8 p0[0x20]; u8 x20; u8 p21[0xF]; u8 x30; u8 x31; u8 p32[2]; u8 x34; u8 p35[0xE]; u8 x43;
    u8 p44[0x23]; u8 x67; u8 p68[4]; u8 x6C; u8 p6D[2]; u8 x6F; u8 p70[0x38]; u8 xA8;
} S_0039D188;
typedef struct { u8 p[0x310]; s32 x310; u8 p314[4]; s32 x318; } T_0039D188;

/* Per-frame events of the character: triggers a one-time scene when the hero enters its cuboid,
   switches it to its path when flagged, probes the ground and reacts to hits. */
void func_L03_0039D188(S_0039D188 *moby) {
    T_0039D188 *pvars = *(T_0039D188 **)((u8 *)moby + 0x68);
    if (D_001426E0[8] == 0) {
        if (D_00143954[0] == 0 || (D_001A864C[0] != 0 && D_L03_002E52F0[0] == 0 && D_L03_002E52F0[9] == -1)) {
            if (func_00382380_0039D188(D_001A4C60, pvars->x310, 0) != 0) {
                func_L01_00456230(D_L03_001DF99C_0039D188 + (pvars->x318 << 8), 1);
                D_001426E0[8] = 1;
                func_0039EF28();
            }
        }
    }
    if (moby->x20 < 6 && (D_00142C10[0] & 0x10000)) {
        func_L03_0039D578(moby, pvars);
    }
    if (((moby->x34) ^ 1) & 1) {
        if (moby->x31 != 0) {
            if (func_L01_0040E548(D_L03_001E24C0, (u8 *)moby + 0x10) < 576.0f) {
                func_L01_004472C0(moby);
                moby->x6F = 0x16;
            }
        }
    }
    if ((u8)(moby->x20 - 1) < 4) {
        if (func_L01_00447490(moby, -1, 0) != 0) {
            if (moby->x43 != 10) func_003C3A10(moby, 10, 4, 2);
            func_L01_004450F0(moby, 5, -1);
        }
    } else {
        if (moby->x20 == 6) {
            if (func_L01_00447490(moby, -1, 0) != 0) {
                if (moby->x43 != 10) func_003C3A10(moby, 10, 4, 2);
                func_L01_004450F0(moby, 11, -1);
            }
        }
    }
    moby->xA8 = 0xFF;
}
/* localdecomp:end func_L03_0039D188 */

/* localdecomp:start func_L03_0039D380 */
#include "vu0.h"
typedef struct { u8 pad0[0x43]; u8 b43; } A_0039D380;
typedef struct { u8 pad0[0x58]; s32 f58; u8 pad5C[0x74]; vu0_v4 vD0; } P_0039D380;
/* Stops the character: picks one of two idle animations, clears its speed and goes to state 1. */
void func_L03_0039D380(void *moby_arg, void *pvars_arg) {
    A_0039D380 *moby = moby_arg;
    P_0039D380 *pvars = pvars_arg;
    if (func_00382468(2) != 0) {
        if (moby->b43 != 7) {
            func_003C3A10(moby, 7, 0, 8);
        }
    } else if (moby->b43 != 0) {
        func_003C3A10(moby, 0, 0, 8);
    }
    pvars->f58 = 0;
    qzero(&pvars->vD0);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L03_0039D380 */

/* localdecomp:start func_L03_0039D418 */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_0038CF68(u8 *, u8 *, f32);
extern void func_L01_00459188(u8 *, u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern u8 *D_001A71A0[];

/* Makes the character walk after the hero (state 3). */
void func_L03_0039D418(u8 *moby, u8 *pvars) {
    if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 8);
    *(f32 *)(pvars + 0x50) = 0.002f;
    *(f32 *)(pvars + 0x54) = 0.004f;
    *(f32 *)(pvars + 0x58) = 0.0600000024f;
    if (0.0600000024f < *(f32 *)(pvars + 0xE0)) {
        func_0038CF68(pvars + 0xD0, pvars + 0xD0, 0.0600000024f);
        *(f32 *)(pvars + 0xE0) = *(f32 *)(pvars + 0x58);
    }
    func_L01_00459188(moby, D_001A71A0[0], pvars + 0x120);
    func_L01_004450F0(moby, 3, -1);
}
/* localdecomp:end func_L03_0039D418 */

/* localdecomp:start func_L03_0039D4D8 */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_00459188(u8 *, u8 *, u8 *);
extern void func_L01_004450F0(u8 *, s32, s32);
extern u8 *D_001A71A0[];

/* Makes the character run after the hero (state 2). */
void func_L03_0039D4D8(u8 *moby, u8 *pvars) {
    if (moby[0x43] != 2) {
        func_003C3A10(moby, 2, 0, 8);
    }
    *(f32 *)(pvars + 0x58) = 0.24000001f;
    *(f32 *)(pvars + 0x50) = 0.0048f;
    *(f32 *)(pvars + 0x54) = 0.006f;
    func_L01_00459188(moby, D_001A71A0[0], pvars + 0x120);
    func_L01_004450F0(moby, 2, -1);
}
/* localdecomp:end func_L03_0039D4D8 */

/* localdecomp:start func_L03_0039D578 */
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern u8 *D_L03_0021D8C0[];
extern s32 D_00142C14[];
extern s32 D_001DE390_sda;
__asm__(".extern D_001DE390_sda, 4");

/* Puts the character at the start of its path in state 6, or, if bit 0x200000 of D_00142C14 is
   set, at a fixed spot in state 12. */
void func_L03_0039D578(u8 *moby, u8 *pvars) {
    *(u128_t *)(moby + 0x10) = *(u128_t *)(D_L03_0021D8C0[*(s32 *)(pvars + 0x314)] + 0x10);
    if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 0);
    *(f32 *)(pvars + 0x58) = 0.060000002f;
    *(f32 *)(pvars + 0x4C) = 0.12566371f;
    *(f32 *)(pvars + 0x50) = 0.0025132743f;
    *(f32 *)(pvars + 0x54) = 0.0025132743f;
    pvars[0x344] = 0xFF;
    *(s16 *)(pvars + 0x338) = 1;
    *(s16 *)(pvars + 0x33A) = 1;
    func_L01_004450F0(moby, 6, -1);
    moby[0x30] = 0x40;
    if (D_00142C14[0] & 0x200000) {
        *(u128_t *)(moby + 0x10) = *(u128_t *)&D_001DE390_sda;
        *(f32 *)(moby + 0xF8) = 1.5707964f;
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 0);
        func_L01_004450F0(moby, 12, -1);
    }
}
/* localdecomp:end func_L03_0039D578 */

/* localdecomp:start func_L03_0039D6A8 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 v10; u8 pad20[0x22]; u8 b42; u8 pad43[0xB5]; f32 fF8; } A_0039D6A8;
typedef struct { u8 pad0[0x320]; vu0_v4 v320; u8 pad330[0x14]; u8 b344; } B_0039D6A8;
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2F58(void *, s32, void *);
/* Walks the character towards a point. While turning in animation 1 it shifts the moby so the
   planted foot stays where it was. */
void func_L03_0039D6A8(void *moby_arg, void *goal, void *pvars_arg) {
    A_0039D6A8 *moby = moby_arg;
    B_0039D6A8 *pvars = pvars_arg;
    f32 *t = goal;
    vu0_v4 foot;
    vu0_v4 slip;
    s32 foot_index;
    if (moby->b42 == 1 && 0.17453292f < func_0038DBA0(func_0038D160(t[0] - moby->v10.x, t[1] - moby->v10.y), moby->fF8)) {
        f32 x;
        foot_index = 0;
        x = func_L01_004395E0(moby);
        if (2.5f <= x && x < 18.0f) foot_index = 1;
        func_L01_0045A748(moby, goal);
        func_003C2F58(moby, foot_index, &foot);
        if (pvars->b344 == foot_index) {
            vec_sub_ba(&slip, &pvars->v320, &foot);
            slip.z = 0;
            vec_add_ba(&moby->v10, &moby->v10, &slip);
        } else {
            pvars->v320 = foot;
        }
        pvars->b344 = foot_index;
    } else {
        pvars->b344 = 0xFF;
        func_L01_0045A748(moby, goal);
    }
}
/* localdecomp:end func_L03_0039D6A8 */
