#include "common.h"

/* localdecomp:start func_L04_003D10D0 */
/* Copies a chain node's level settings from the source moby's pvars into its own; a positive
   second distance overrides the first. */
void func_L04_003D10D0(u8 *moby, u8 *source) {
    u8 *settings = *(u8 **)(source + 104);
    u8 *pvars = *(u8 **)(moby + 104);
    *(s32 *)(pvars + 128) = *(s32 *)(settings + 0);
    if (*(f32 *)(settings + 4) > 0.0f) {
        *(f32 *)(pvars + 132) = *(f32 *)(settings + 4);
    }
    *(s32 *)(pvars + 136) = *(s32 *)(settings + 8);
    if (*(f32 *)(settings + 12) > 0.0f) {
        *(f32 *)(pvars + 132) = *(f32 *)(settings + 12);
    }
    *(s32 *)(pvars + 144) = *(s32 *)(settings + 88);
    *(s32 *)(pvars + 152) = *(s32 *)(settings + 32);
}
/* localdecomp:end func_L04_003D10D0 */

/* localdecomp:start func_L04_003D1128 */
typedef void (*Fn_003CF2A0)(u8 *);

extern u8 D_001A30B0[];
extern void func_003C2880(s32);
extern void func_003A4F28(s32);
extern Fn_003CF2A0 *func_L01_0043B548(s32, s32);

/* Removes a chain node's control object and turret, stops its sound if the slot still belongs to
   it, then calls class 0x19E1's handler. */
void func_L04_003D1128(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    s32 sound_slot;
    u8 *slot;

    if (*(s32 *)(pvars + 156) != 0) {
        func_003C2880(*(s32 *)(pvars + 156));
        *(s32 *)(pvars + 156) = 0;
    }
    if (*(s32 *)(pvars + 160) != 0) {
        func_003C2880(*(s32 *)(pvars + 160));
        *(s32 *)(pvars + 160) = 0;
    }
    sound_slot = *(s32 *)(pvars + 164);
    if (sound_slot != -1) {
        slot = D_001A30B0 + (sound_slot << 7);
        if (*(u8 **)(slot + 220) == moby && slot[208] != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(pvars + 164) = -1;
    (*func_L01_0043B548(6625, 108))(moby);
}
/* localdecomp:end func_L04_003D1128 */

/* localdecomp:start func_L04_003D11E0 */
/* Returns 3 when the moby is in state 2, and 0 otherwise. */
int func_L04_003D11E0(u8 *moby) {
    int result = 3;
    if (moby[32] != 2) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L04_003D11E0 */

/* localdecomp:start func_L04_003D11F8 */
#include "vu0.h"

extern f32 func_00382538(void);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern void func_L01_00409658(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

/* Draws a jagged glowing beam between two points: ten points with the inner ones randomly
   offset, plus two glows at each end. */
void func_L04_003D11F8(vu0_v4 *from, vu0_v4 *to) {
    vu0_v4 point;
    vu0_v4 segment;
    f32 points[10][4] __attribute__((aligned(16)));
    s32 i;

    vec_sub_ab(&segment, to, from);
    func_0038CE20(&segment, &segment, 0.111111112f);
    point = *from;
    for (i = 0; i < 10; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 9) {
            func_003C4C18(points[i], 0.3f);
        }
        points[i][3] = 0.075f;
        vec_add_ab(&point, &point, &segment);
    }
    func_L01_00409658(points, 0.075f, 4.0f, 0.0f, 0x17, 0x17, 0xB, -1, 0x80802020, 0);
    func_003D9508(from, 0x31, -1, 1, 0.5f, 0.3f, func_00382538());
    func_003D9508(from, 0x31, 0x80802020, 1, 1.2f, 0.3f, func_00382538());
    func_003D9508(to, 0x31, -1, 1, 0.5f, 0.3f, func_00382538());
    func_003D9508(to, 0x31, 0x80802020, 1, 1.2f, 0.3f, func_00382538());
}
/* localdecomp:end func_L04_003D11F8 */

/* localdecomp:start func_L04_003D1420 */
#include "vu0.h"

typedef struct O_3D1420_003D1420 O_3D1420_003D1420;
typedef struct {
    u8 pad0[0x90];
    s32 i90;
    O_3D1420_003D1420 *p94;
} M_3D1420_003D1420;
struct O_3D1420_003D1420 {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0x68 - 0x20];
    M_3D1420_003D1420 *p68;
    u8 pad6C[0x90 - 0x6C];
    s32 i90;
    u8 pad94[0xD0 - 0x94];
    vu0_q qD0;
    vu0_q qE0;
};
extern f32 D_L04_001DEB30_003D1420; __asm__(".extern D_L04_001DEB30_003D1420, 4");
extern f32 D_L04_001DEB34_003D1420; __asm__(".extern D_L04_001DEB34_003D1420, 4");
extern void func_0038CE20(void *, void *, f32);
extern void func_L04_003D11F8_003D1420(vu0_q *, vu0_q *);

/* Draw callback that draws the beam from a chain node to the next one; a finished end is offset
   along its own axes, others start at their position. */
void func_L04_003D1420(O_3D1420_003D1420 *node) {
    vu0_q ends[2];
    vu0_q side_offset;
    vu0_q origin;
    vu0_q qa, qb;
    M_3D1420_003D1420 *pvars;
    O_3D1420_003D1420 *next;

    pvars = node->p68;
    next = pvars->p94;
    if (pvars->i90 < 0) {
        ends[0] = node->q10;
    } else {
        func_0038CE20(&ends[0], &node->qE0, D_L04_001DEB30_003D1420);
        func_0038CE20(&side_offset, &node->qD0, D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %4\n"
                "\tlqc2 %1, %5\n"
                "\tvadd.xyz %1, %1, %0\n"
                "\tlqc2 %0, %6\n"
                "\tsqc2 %0, %3\n"
                "\tsqc2 %1, %2"
                : "=&j"(qa), "=&j"(qb), "=m"(ends[0]), "=m"(origin)
                : "m"(ends[0]), "m"(side_offset), "m"(node->q10));
        vec_add_ab(&ends[0], &ends[0], &origin);
    }
    if (next->i90 < 0) {
        ends[1] = pvars->p94->q10;
    } else {
        func_0038CE20(&ends[1], &pvars->p94->qE0, D_L04_001DEB30_003D1420);
        func_0038CE20(&side_offset, &pvars->p94->qD0, -D_L04_001DEB34_003D1420);
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(ends[1]));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(side_offset));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(ends[1]) : "j"(qa));
        vec_add_ab(&ends[1], &ends[1], &pvars->p94->q10);
    }
    func_L04_003D11F8_003D1420(&ends[0], &ends[1]);
}
/* localdecomp:end func_L04_003D1420 */

/* localdecomp:start func_L04_003D1530 */
__asm__(".extern D_L04_001DEBC0, 4");
extern s32 D_L04_001DEBC0;
/* For query kind 1, sets the size to 28 and returns the table at D_L04_001DEBC0; returns 0 for
   other kinds. */
s32 *func_L04_003D1530(s32 a0, s32 kind, s32 *out_size) {
    if (kind == 1) {
        *out_size = 28;
        return &D_L04_001DEBC0;
    }
    return 0;
}
/* localdecomp:end func_L04_003D1530 */

/* localdecomp:start func_L04_003D1550 */
#include "vu0.h"

typedef struct {
    u8 p0[0x80];
    vu0_v4 v80;
    vu0_v4 v90;
    u8 pA0[0x30];
    vu0_v4 vD0;
    u8 pE0[0x10];
    u8 aF0[0x26C];
    u8 *p35C;
    u8 p360[0x1680];
    u8 *p19E0;
    u8 p19E4[0x87C];
    f32 f2260;
    f32 f2264;
    u8 p2268[0x358];
    u8 *p25C0;
    s32 i25C4;
    s32 i25C8;
    s32 i25CC;
    u8 p25D0[0x15];
    u8 b25E5;
} G_003D1550;
typedef struct {
    u8 p0[0x44];
    u8 *p44;
} T_003D1550;
typedef struct {
    u8 p0[0x14];
    s32 i14;
    u8 p18[0xC];
    s32 i24;
    u8 p28[0xC];
    s32 i34;
    u8 p38[0x2C];
    s32 i64;
    u8 p68[0x3C];
    u8 bA4;
} C_003D1550;
typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 i28;
    s32 i2C;
    f32 f30;
    u8 p34[4];
    s32 i38;
} P_003D1550;
extern G_003D1550 D_001A4BE0; __asm__(".extern D_001A4BE0, 16");
extern T_003D1550 D_001A30B0_003D1550; __asm__(".extern D_001A30B0_003D1550, 16");
extern C_003D1550 D_00143950; __asm__(".extern D_00143950, 16");
extern u8 *D_001D52FC;
extern s32 D_L04_002D1F30[];
typedef struct {
    u8 p0[0x68];
    u8 *p68;
    u8 p6C[0x94];
} M_003D1550;
extern M_003D1550 *D_L04_001DFD9C;
extern P_003D1550 D_L04_001E2840; __asm__(".extern D_L04_001E2840, 16");
extern u8 D_L04_001F06C0[];
extern f32 D_L04_001DEB60; __asm__(".extern D_L04_001DEB60, 4");
extern f32 D_L04_001DEB64; __asm__(".extern D_L04_001DEB64, 4");
extern f32 D_L04_001DEB68; __asm__(".extern D_L04_001DEB68, 4");
extern f32 D_L04_001DEB70[2]; __asm__(".extern D_L04_001DEB70, 4");
extern f32 D_L04_001DEB80; __asm__(".extern D_L04_001DEB80, 4");
extern f32 D_L04_001DEB84; __asm__(".extern D_L04_001DEB84, 4");
extern f32 D_L04_001DEB88; __asm__(".extern D_L04_001DEB88, 4");
extern f32 D_L04_001DEB8C; __asm__(".extern D_L04_001DEB8C, 4");
extern f32 D_L04_001DEB90; __asm__(".extern D_L04_001DEB90, 4");
extern f32 D_L04_001DEB94; __asm__(".extern D_L04_001DEB94, 4");
extern f32 D_L04_001DEB98; __asm__(".extern D_L04_001DEB98, 4");
extern f32 D_L04_001DEB9C; __asm__(".extern D_L04_001DEB9C, 4");
extern f32 D_L04_001DEBA0; __asm__(".extern D_L04_001DEBA0, 4");
extern f32 D_L04_001DEBAC; __asm__(".extern D_L04_001DEBAC, 4");
extern f32 D_L04_001DEBB0; __asm__(".extern D_L04_001DEBB0, 4");
extern s32 D_L04_001DEBB8; __asm__(".extern D_L04_001DEBB8, 4");

extern void func_L04_003D3018(u8 *, u8 *);
extern s32 func_L04_003D3228(u8 *, u8 *);
extern void func_L04_003D3B90(void);
extern void func_L04_003D3EE0(void);
extern void func_L04_003D3F00(u8 *, u8 *);
extern void func_L04_003D3F68(u8 *, u8 *, void *);
extern void func_L04_003553F0(u8 *, f32, void *, void *, s32, u32, s32, s32);
extern void func_L04_003FDF80(s32);
extern void func_L04_00477498(void *, void *, u32, s32, f32);
extern s32 func_L04_0050CB28(s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_0040E408(void *, void *, f32);
extern s32 func_L01_00424CB0(void *, f32, f32, f32, f32, f32);
extern void func_L01_00424D88(s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern u8 *func_L01_00449020(void *);
extern s32 func_L01_0044C108(void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00456230(void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_0038CBA0(void *, s32);
extern void func_0038CDF8(void *, void *, void *, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C7C38(void *);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_00382760(void *, f32, f32, f32);
extern void func_003A4F28(s32);
extern s32 func_003A52A0(s32, s32, void *);

/* Update for a mountable gun turret. Handles the hero getting on and off, then runs by state: 1
   waits empty (with a blinking light), 2 is aimed and fired by the hero from its two barrels in
   turn, 3 is worked by a gunner moby that aims at its own target or sweeps at random. */
void func_L04_003D1550(u8 *moby) {
    vu0_v4 seat_pos;
    vu0_v4 seat_offset;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 g;
    u8 *pvars;
    u8 *gunner;
    u8 *target_info;
    u8 *light;
    s32 i;
    s32 count;
    s32 target_index;
    u32 buttons_held;
    u32 buttons_pressed;
    u8 control_mode;
    s32 turn_sound;
    f32 yaw_damping, pitch_damping;
    u8 invert_mode;
    f32 x;
    f32 y;
    f32 r1, r2, r3, r4, r5, r6, r7;
    f32 y1, y2, y3;
    f32 dx, dy, dz;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        func_L04_003D3018(moby, pvars);
    }
    if (func_L01_0044C108(moby + 0x10) == 0) {
        return;
    }
    if (func_L04_003D3228(moby, pvars) == 0) {
        return;
    }

    if (moby[0x43] == 1 || moby[0x43] == 2 || moby[0x43] == 5 || moby[0x43] == 4) {
        *(f32 *)(pvars + 0x88) = func_0038DAB8(*(f32 *)(pvars + 0x88), 0.136135697f);
        *(f32 *)(pvars + 0x8C) = *(f32 *)(pvars + 0x8C) + 0.160000011f;
    } else {
        *(f32 *)(pvars + 0x88) = func_0038DAB8(*(f32 *)(pvars + 0x88), 0.0418879054f);
        *(f32 *)(pvars + 0x8C) = *(f32 *)(pvars + 0x8C) - 0.0400000028f;
    }
    if (0.5f < *(f32 *)(pvars + 0x8C)) {
        *(f32 *)(pvars + 0x8C) = 0.5f;
    } else if (*(f32 *)(pvars + 0x8C) < 0.0f) {
        *(f32 *)(pvars + 0x8C) = 0.0f;
    }
    *(s32 *)(moby + 0x78) = func_0038DBD8(0x8F505050, 0x8F808080,
                                          func_0038D0B0(*(f32 *)(pvars + 0x88)) * 0.5f + *(f32 *)(pvars + 0x8C));
    *(u16 *)(moby + 0x34) &= ~4;
    func_003C2F58(moby, 4, &seat_pos);
    seat_pos.z += D_L04_001DEB88;

    if (pvars[0x82] != 2) {
        if (func_0038CAD0(pvars + 0x98) && moby[0xBC] == 1 && D_001A4BE0.i25CC != 0x14 &&
            D_001A4BE0.i25CC != 7 && D_001A4BE0.i25C4 != 0x39 && D_L04_002D1F30[0] == 0) {
            *(vu0_q *)&D_001A4BE0.v90 = *(vu0_q *)(moby + 0xF0);
            seat_offset.x = func_0038D098(D_001A4BE0.v90.z) * D_L04_001DEB84;
            seat_offset.y = func_0038D0B0(D_001A4BE0.v90.z) * D_L04_001DEB84;
            seat_offset.z = 0.0f;
            vec_add_ba(&D_001A4BE0.v80, &seat_pos, &seat_offset);
            func_0038CBA0(D_001A4BE0.aF0, 0xA0);
            seat_offset.x = func_0038D098(D_001A4BE0.v90.z) * D_L04_001DEB8C;
            seat_offset.y = func_0038D0B0(D_001A4BE0.v90.z) * D_L04_001DEB8C;
            seat_offset.z = 0.0f;
            r1 = D_L04_001DEB90 - D_L04_001DEB88;
            vec_add_ab(&D_001A4BE0.vD0, &seat_pos, &seat_offset);
            D_001A4BE0.vD0.z += r1;
            if (((*(s32 *)(D_001D52FC + 0x1A4) & 0x10) && pvars[0x81] == 0) ||
                (moby[0x20] == 2 && D_001A4BE0.i25C4 != 0x31)) {
                func_L01_003EB5E0(0, 0);
                func_L04_003D3EE0();
                *(s32 *)(D_001A4BE0.p25C0 + 0x98) = *(s32 *)(*(u8 **)(D_001A4BE0.p25C0 + 0x24) + 0x10);
                D_001A4BE0.b25E5 = 0;
                func_L04_0050CB28(0, 1);
                D_001A4BE0.p19E0 = 0;
                moby[0xBC] = 2;
                func_L01_004450F0(moby, 1, -1);
                func_L01_00456230(moby, 0);
                func_003C3A10(moby, 0, 0, 1);
            } else {
                if (moby[0x20] != 2) {
                    *(s32 *)(pvars + 0xAC) = 2;
                    func_L01_003EB438(0, D_001A4BE0.p25C0 + 0x10, D_001A4BE0.p25C0 + 0xF0, 0, 0, 0);
                    if (moby[0x43] != 3) {
                        func_003C3A10(moby, 3, 0, 4);
                    }
                }
                func_L01_004450F0(moby, 2, -1);
                func_L01_00456230(moby, 1);
                *(f32 *)(moby + 0x48) = 2.0f;
                if (pvars[0x81] != 0) {
                    pvars[0x82] = 1;
                }
            }
        } else if (moby[0xBC] == 2) {
            if (1.20000005f < func_0038CF00(&seat_pos, D_001A4BE0.p25C0 + 0x10) ||
                D_001A4BE0.p35C != moby || pvars[0x82] == 1) {
                moby[0xBC] = 0;
                *(s32 *)(pvars + 0x98) = 50;
            }
        } else if (D_001A4BE0.i25CC != 0x14 && D_001A4BE0.i25CC != 7 &&
                   D_001A4BE0.i25C4 != 0x39) {
            if ((pvars[0x82] == 1 && func_0038CF00(&seat_pos, D_001A4BE0.p25C0 + 0x10) < 4.0f) ||
                (D_001A4BE0.p35C == moby &&
                 func_0038CF00(&seat_pos, D_001A4BE0.p25C0 + 0x10) < 1.20000005f)) {
                if (*(s32 *)(pvars + 0x98) == 0 && D_L04_002D1F30[0] == 0) {
                    if (pvars[0x82] == 1) {
                        *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8) - D_L04_001DEB80;
                    }
                    moby[0xBC] = 1;
                    func_L04_0050CB28(0x31, 1);
                    D_001A4BE0.p19E0 = moby;
                    *(s32 *)(D_001A4BE0.p25C0 + 0x98) = 0;
                    D_001A4BE0.b25E5 = 1;
                    func_L04_003D3B90();
                }
            }
        }
    }

    switch (moby[0x20]) {
    case 1:
        if (pvars[0x82] != 2 && func_0038CF38(moby + 0x10, &D_001A4BE0.v80) < 4.0f) {
            if (pvars[0x82] == 1) {
                *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8) - D_L04_001DEB80;
                *(f32 *)(pvars + 0xC0) = 0.0f;
            } else {
                y1 = *(f32 *)(moby + 0x18);
                *(f32 *)(moby + 0x18) = y1 + ((*(f32 *)(pvars + 0xB8) - D_L04_001DEB80) - y1) * 0.109999999f;
                if (D_001A4BE0.p35C != moby) {
                    r2 = func_0038D160(D_001A4BE0.v80.x - *(f32 *)(moby + 0x10),
                                      D_001A4BE0.v80.y - *(f32 *)(moby + 0x14));
                    r2 = func_0038DB00(r2, *(f32 *)(moby + 0xF8));
                    r2 = func_0038DAB8(r2, 3.14159274f);
                    *(f32 *)(pvars + 0xC0) = func_0038DAB8(*(f32 *)(pvars + 0xC0), r2 * 0.00999999978f) * 0.899999976f;
                    *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xC0));
                } else {
                    *(f32 *)(pvars + 0xC0) = 0.0f;
                }
            }
            func_0038D000(&d, D_L04_001DEB70, moby + 0xC0);
            vec_add_ab(&d, &d, &seat_pos);
            if (*(s32 *)(pvars + 0xC8) == -1) {
                *(s32 *)(pvars + 0xCC) = 0;
                *(s32 *)(pvars + 0xC8) = func_L01_00424CB0(&d, 0.400000006f, 0.0f, 4.0f, 4.0f, 4.0f);
                func_003A52A0(2, 0, moby);
                return;
            }
            dx = d.x;
            dy = d.y;
            dz = d.z;
            light = D_L04_001F06C0 + (*(s32 *)(pvars + 0xC8) << 5);
            *(f32 *)(light + 0x10) = dx;
            *(f32 *)(light + 0x14) = dy;
            *(f32 *)(light + 0x18) = dz;
            count = *(s32 *)(pvars + 0xCC) + 1;
            *(s32 *)(pvars + 0xCC) = count;
            if (count >= 0x29 || !(count & 4) || (count >= 0x19 && (count & 0xA) == 0xA)) {
                *(f32 *)(light + 0x0) = 4.0f;
                *(f32 *)(light + 0x1C) = 0.400000006f;
            } else {
                *(s32 *)(light + 0x1C) = 0;
            }
            return;
        }
        y2 = *(f32 *)(moby + 0x18);
        if (y2 < *(f32 *)(pvars + 0xB8)) {
            *(f32 *)(moby + 0x18) = y2 + 0.0200000014f;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8);
        }
        if (D_001A4BE0.p35C == moby) {
            return;
        }
        if (*(s32 *)(pvars + 0xC8) != -1) {
            func_003A52A0(0, 0, moby);
            func_L01_00424D88(*(s32 *)(pvars + 0xC8));
            *(s32 *)(pvars + 0xC8) = -1;
        }
        return;

    case 2:
        func_L04_003D3F00(moby, pvars);
        D_001A30B0_003D1550.p44 = moby;
        y3 = *(f32 *)(moby + 0x18);
        if (y3 < *(f32 *)(pvars + 0xB8)) {
            *(f32 *)(moby + 0x18) = y3 + 0.0200000014f;
        } else {
            *(f32 *)(moby + 0x18) = *(f32 *)(pvars + 0xB8);
        }
        invert_mode = D_00143950.bA4;
        if (D_L04_001DEBB8 != 0) {
            x = *(f32 *)(D_001D52FC + 0x108) + *(f32 *)(D_001D52FC + 0x100);
            c.x = x;
            if (1.0f < x) {
                c.x = 1.0f;
            } else if (x < -1.0f) {
                c.x = -1.0f;
            }
            {
                f32 hi = 1.0f;
                f32 lo = -1.0f;

                y = -(*(f32 *)(D_001D52FC + 0x10C) + *(f32 *)(D_001D52FC + 0x104));
                c.y = y;
                if (hi < y) {
                    c.y = hi;
                } else if (y < lo) {
                    c.y = lo;
                }
            }
        } else {
            c.x = D_001A4BE0.f2260;
            c.y = D_001A4BE0.f2264;
        }
        switch (invert_mode) {
        case 0:
            y = c.y;
            if (D_00143950.i14 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 1:
            y = c.y;
            if (D_00143950.i24 == 0) {
                y = -y;
            }
            c.y = y;
            break;
        case 2:
            y = c.y;
            if (D_00143950.i34 == 0) {
                y = -y;
            }
            c.y = y;
            x = c.x;
            if (D_00143950.i64 != 0) {
                x = -x;
            }
            c.x = x;
            break;
        }
        r3 = func_0038CED8(&c);
        if (1.0f < r3) {
            func_L01_0040E408(&c, &c, r3);
        }
        *(f32 *)(pvars + 0xC0) = *(f32 *)(pvars + 0xC0) + D_L04_001DEB94 * 0.0174532924f * 0.000400000019f * -c.x;
        if (c.x == 0.0f) {
            *(f32 *)(pvars + 0xC0) = 0.0f;
        }
        if (*(f32 *)(pvars + 0xC0) != 0.0f) {
            u8 *e1;
            u8 *b1;
            count = *(s32 *)(pvars + 0xBC);
            if (count == -1 || (b1 = (u8 *)&D_001A30B0_003D1550, *(u8 **)((e1 = b1 + (count << 7)) + 0xDC) != moby) ||
                e1[0xD0] == 0) {
                *(s32 *)(pvars + 0xBC) = func_003A52A0(3, 4, moby);
            }
        } else {
            turn_sound = *(s32 *)(pvars + 0xBC);
            if (turn_sound != -1) {
                u8 *e2 = (u8 *)&D_001A30B0_003D1550 + (turn_sound << 7);
                if (*(u8 **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    func_003A4F28(turn_sound);
                }
            }
            *(s32 *)(pvars + 0xBC) = -1;
        }
        *(f32 *)(pvars + 0xC4) = *(f32 *)(pvars + 0xC4) + D_L04_001DEB98 * 0.0174532924f * 0.000400000019f * -c.y;
        if (c.y == 0.0f) {
            *(f32 *)(pvars + 0xC4) = 0.0f;
        }
        *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xC0));
        r4 = func_0038DAB8(*(f32 *)(pvars + 0xA0), *(f32 *)(pvars + 0xC4));
        *(f32 *)(pvars + 0xA0) = r4;
        if (r4 < -0.52359879f) {
            *(f32 *)(pvars + 0xA0) = -0.52359879f;
            *(f32 *)(pvars + 0xC4) = 0.0f;
        } else if (0.52359879f < r4) {
            *(f32 *)(pvars + 0xA0) = 0.52359879f;
            *(f32 *)(pvars + 0xC4) = 0.0f;
        }
        yaw_damping = (D_L04_001DEB9C - 1.0f) * 1.20000005f + 1.0f;
        pitch_damping = (D_L04_001DEBA0 - 1.0f) * 1.20000005f + 1.0f;
        *(f32 *)(pvars + 0xC0) = *(f32 *)(pvars + 0xC0) * yaw_damping;
        *(f32 *)(pvars + 0xC4) = *(f32 *)(pvars + 0xC4) * pitch_damping;
        *(f32 *)(pvars + 0x1B8) = *(f32 *)(pvars + 0x138) = -*(f32 *)(pvars + 0xA0);
        func_L01_0044E850(moby, pvars + 0xF0, 2, 0.0432000011f, 0.432000041f);
        func_L01_0044E850(moby, pvars + 0x170, 3, 0.0432000011f, 0.432000041f);

        control_mode = D_00143950.bA4;
        buttons_held = *(s32 *)(D_001D52FC + 0x1A0);
        if ((buttons_held & 0x20) || ((buttons_held & 8) && control_mode != 0) ||
            ((moby[0x43] == 1 || moby[0x43] == 2) && !(moby[0x60] & 2))) {
            buttons_pressed = *(s32 *)(D_001D52FC + 0x1A4);
            if ((buttons_pressed & 0x20) || ((buttons_pressed & 8) && control_mode != 0)) {
                if (*(s32 *)(pvars + 0xB0) == 0) {
                    func_003C3A10(moby, 2, 0, 1);
                } else {
                    func_003C3A10(moby, 1, 0, 1);
                }
            } else if (moby[0x42] == 1) {
                if (func_L01_0044E1B8(moby, 1.0f)) {
                    func_00382760(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    func_003C2F58(moby, 0, &e);
                    func_L04_003553F0(moby, (f32)pvars[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    func_003A52A0(1, 0, moby);
                    D_L04_001E2840.i28 = 8;
                    D_L04_001E2840.f20 = 0.0299999993f;
                    D_L04_001E2840.f30 = 0.0299999993f;
                    D_L04_001E2840.i38 = 6;
                    D_L04_001E2840.i2C = 0;
                    *(s32 *)(pvars + 0xB0) = 0;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = func_003824E0(-1.0f, 1.0f);
                        g.y = func_003824E0(-1.0f, 1.0f);
                        g.z = func_003824E0(-1.0f, 1.0f);
                        f = g;
                        func_0038CF68(&f, &f, func_0038CEA8(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        func_0038CF68(&f, &f, func_003824E0(0.0600000024f, 0.120000005f));
                        func_L04_00477498(&e, &f, 0x5F2F4F6F, func_00382498(4, 8), 50000.0f);
                    }
                    func_0038CF68(&d, &d, 0.0100000007f);
                    func_L04_00477498(&e, &d, 0x2F4F7F7F, func_00382498(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    func_003C3A10(moby, 2, 0, 1);
                }
            } else if (moby[0x42] == 2) {
                if (func_L01_0044E1B8(moby, 1.0f)) {
                    func_00382760(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    func_003C2F58(moby, 1, &e);
                    func_L04_003553F0(moby, (f32)pvars[0x44], &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    func_003A52A0(1, 0, moby);
                    D_L04_001E2840.i28 = 8;
                    D_L04_001E2840.f20 = 0.0299999993f;
                    D_L04_001E2840.f30 = 0.0299999993f;
                    D_L04_001E2840.i38 = 6;
                    D_L04_001E2840.i2C = 0;
                    *(s32 *)(pvars + 0xB0) = 1;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = func_003824E0(-1.0f, 1.0f);
                        g.y = func_003824E0(-1.0f, 1.0f);
                        g.z = func_003824E0(-1.0f, 1.0f);
                        f = g;
                        func_0038CF68(&f, &f, func_0038CEA8(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        func_0038CF68(&f, &f, func_003824E0(0.0600000024f, 0.120000005f));
                        func_L04_00477498(&e, &f, 0x5F2F4F6F, func_00382498(4, 8), 50000.0f);
                    }
                    func_0038CF68(&d, &d, 0.0100000007f);
                    func_L04_00477498(&e, &d, 0x2F4F7F7F, func_00382498(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    func_003C3A10(moby, 1, 0, 1);
                }
            }
        } else if (moby[0x43] != 3 && (moby[0x60] & 2)) {
            func_003C3A10(moby, 3, 0, 1);
        }

        if (func_0038CAD0(pvars + 0xAC)) {
            func_003C7C38(moby);
            *(u16 *)(moby + 0x34) |= 4;
            func_L04_003FDF80(0);
            r5 = D_L04_001DEB60;
            if (*(f32 *)(pvars + 0xA0) < 0.0f) {
                r5 = r5 + *(f32 *)(pvars + 0xA0) * D_L04_001DEB68;
            }
            func_003C2F58(moby, 5, &c);
            func_00382760(&d, r5, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
            d.z += D_L04_001DEB64;
            vec_add_ab(&e, &c, &d);
            func_L01_003EB350(0, &e);
            f.x = 0.0f;
            f.y = -*(f32 *)(pvars + 0xA0);
            f.z = *(f32 *)(moby + 0xF8);
            func_L01_003EB3C0(0, &f);
        }
        func_L01_003F6F20(0, moby, 0xFF0F0FFF, 0, 0xD, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        return;

    case 3:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0xE0) = 0;
            *(s32 *)(pvars + 0x94) = 0;
        }
        if (*(u8 **)(pvars + 0xD4) != 0) {
            if ((*(u8 **)(pvars + 0xD4))[0x20] == 0xFE) {
                func_L01_004450F0(moby, 5, -1);
                *(u8 **)(pvars + 0xD4) = 0;
                return;
            }
            if ((*(u8 **)(pvars + 0xD4))[0x20] == 0xFD) {
                func_L01_004450F0(moby, 5, -1);
                *(u8 **)(pvars + 0xD4) = 0;
                return;
            }
            func_L04_003D3F68(moby, pvars, &seat_pos);
            target_index = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0xD4) + 0x68) + 0x50);
            if (target_index == -1) {
                return;
            }
            target_info = func_L01_00449020(&D_L04_001DFD9C[target_index]);
            if (target_info == 0) {
                return;
            }
            if (*(s16 *)(target_info + 0x1C) == 0) {
                if (func_0038CAD0(pvars + 0xE0)) {
                    *(f32 *)(pvars + 0xDC) = func_003824E0(-0.52359879f, 0.52359879f);
                    *(f32 *)(pvars + 0xD8) = func_00382538();
                    *(s32 *)(pvars + 0xE0) = func_00382498(0x4B, 0x96);
                }
                func_L01_00448890(moby + 0xF8, pvars + 0xC0, 0, *(f32 *)(pvars + 0xD8),
                                  D_L04_001DEB94 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEB94 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEBAC * 0.5f * 0.0174532924f * 0.0200000014f);
                func_L01_00448890(pvars + 0xA0, pvars + 0xC4, 0, *(f32 *)(pvars + 0xDC),
                                  D_L04_001DEB98 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEB98 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEBB0 * 0.5f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby[0x43] - 4) < 2 && (moby[0x60] & 2)) {
                    func_003C3A10(moby, 0, 0, 5);
                }
            } else {
                if (func_0038CAD0(pvars + 0xE0)) {
                    func_003C2F58(moby, 0, &d);
                    func_003C2F58(moby, 1, &e);
                    func_0038CDF8(&f, &d, &e, 0.5f);
                    vec_sub_ba(&g, target_info, &f);
                    r6 = func_0038D160(g.x, g.y);
                    *(f32 *)(pvars + 0xD8) = func_0038DAB8(r6, func_003824E0(-0.0872664601f, 0.0872664601f));
                    r7 = func_0038D160(func_0038CED8(&g), g.z);
                    *(f32 *)(pvars + 0xDC) = func_0038DAB8(r7, func_003824E0(-0.0872664601f, 0.0872664601f));
                    *(s32 *)(pvars + 0xE0) = func_00382498(0x19, 0x32);
                }
                func_L01_00448890(moby + 0xF8, pvars + 0xC0, 0, *(f32 *)(pvars + 0xD8),
                                  D_L04_001DEB94 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEB94 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEBAC * 0.699999988f * 0.0174532924f * 0.0200000014f);
                func_L01_00448890(pvars + 0xA0, pvars + 0xC4, 0, *(f32 *)(pvars + 0xDC),
                                  D_L04_001DEB98 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEB98 * 0.5f * 0.0174532924f * 0.000400000019f,
                                  D_L04_001DEBB0 * 0.699999988f * 0.0174532924f * 0.0200000014f);
                if ((u32)(moby[0x43] - 4) >= 2) {
                    if (*(s32 *)(pvars + 0xB0) == 0) {
                        func_003C3A10(moby, 4, 0, 1);
                    } else {
                        func_003C3A10(moby, 5, 0, 1);
                    }
                }
            }
            *(f32 *)(pvars + 0x1B8) = *(f32 *)(pvars + 0x138) = -*(f32 *)(pvars + 0xA0);
            func_L01_0044E850(moby, pvars + 0xF0, 2, 0.0432000011f, 0.432000041f);
            func_L01_0044E850(moby, pvars + 0x170, 3, 0.0432000011f, 0.432000041f);
            if (moby[0x43] == 5) {
                if (func_L01_0044E1B8(moby, 1.0f)) {
                    func_00382760(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    func_003C2F58(moby, 0, &e);
                    func_L04_003553F0(moby, (f32)pvars[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    func_003A52A0(1, 0, moby);
                    *(s32 *)(pvars + 0xB0) = 0;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = func_003824E0(-1.0f, 1.0f);
                        g.y = func_003824E0(-1.0f, 1.0f);
                        g.z = func_003824E0(-1.0f, 1.0f);
                        f = g;
                        func_0038CF68(&f, &f, func_0038CEA8(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        func_0038CF68(&f, &f, func_003824E0(0.0600000024f, 0.120000005f));
                        func_L04_00477498(&e, &f, 0x5F2F4F6F, func_00382498(4, 8), 50000.0f);
                    }
                    func_0038CF68(&d, &d, 0.0100000007f);
                    func_L04_00477498(&e, &d, 0x2F4F7F7F, func_00382498(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    func_003C3A10(moby, 4, 0, 1);
                }
            } else if (moby[0x43] == 4) {
                if (func_L01_0044E1B8(moby, 1.0f)) {
                    func_00382760(&d, 1.20000005f, *(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0xA0));
                    func_003C2F58(moby, 1, &e);
                    func_L04_003553F0(moby, (f32)pvars[0x44] * 0.100000001f, &d, &e, 0x10000, 0xFFFFFFFF, 0, 0);
                    func_003A52A0(1, 0, moby);
                    *(s32 *)(pvars + 0xB0) = 1;
                    for (i = 4; i >= 0; i--) {
                        *(vu0_q *)&g = 0;
                        g.x = func_003824E0(-1.0f, 1.0f);
                        g.y = func_003824E0(-1.0f, 1.0f);
                        g.z = func_003824E0(-1.0f, 1.0f);
                        f = g;
                        func_0038CF68(&f, &f, func_0038CEA8(&d) * 0.579999924f);
                        vec_add_ab(&f, &d, &f);
                        func_0038CF68(&f, &f, func_003824E0(0.0600000024f, 0.120000005f));
                        func_L04_00477498(&e, &f, 0x5F2F4F6F, func_00382498(4, 8), 50000.0f);
                    }
                    func_0038CF68(&d, &d, 0.0100000007f);
                    func_L04_00477498(&e, &d, 0x2F4F7F7F, func_00382498(3, 6), 500000.0f);
                } else if (moby[0x60] & 2) {
                    func_003C3A10(moby, 5, 0, 1);
                }
            }
        } else {
            if ((u32)(moby[0x43] - 4) < 2 && (moby[0x60] & 2)) {
                func_003C3A10(moby, 0, 0, 5);
            }
            gunner = *(u8 **)(D_L04_001DFD9C[*(s32 *)(pvars + 0xD0)].p68 + 0x11C);
            if (gunner != 0) {
                *(u8 **)(pvars + 0xD4) = gunner;
                func_L04_003D3F68(moby, pvars, &seat_pos);
            }
        }
        return;
    }
}
/* localdecomp:end func_L04_003D1550 */
