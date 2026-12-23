#include "common.h"
#include "vu0.h"

extern u8 D_L05_001E2700[];
extern void func_0038CB00(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00404808(void *, u8 *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(u8 *);
extern void func_L01_00451DF8(void *a, void *b, s32 c, s32 d, f32 e);

/* localdecomp:start func_L05_0035B308 */
extern void func_003C2F58(s32, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_003C5458(void *, s32, f32, f32);
__asm__(".extern D_L05_001DD6F0, 8");
extern u8 D_L05_001DD6F0[8];
__asm__(".extern D_L05_001DD710, 8");
extern s32 D_L05_001DD710[2];
__asm__(".extern D_L05_001DD6E0, 8");
extern f32 D_L05_001DD6E0[2];
__asm__(".extern D_L05_001DD6D8, 8");
extern f32 D_L05_001DD6D8[2];

/* Draw callback for the two glows at the offsets from the torso's point 2, the ones the thruster
   particles come from. */
void func_L05_0035B308(u8 *moby)
{
    u8 *pvars;
    s32 i;
    vu0_v4 position;
    u8 joint_matrix[0x40];
    vu0_v4 offset;

    pvars = *(u8 **)(moby + 0x68);
    for (i = 0; i < 2; i++) {
        func_003C2F58(*(s32 *)(pvars + 0x3EC), 2, &position);
        func_003C2EC0(*(void **)(pvars + 0x3EC), 2, joint_matrix);
        func_0038D028(&offset, D_L05_001DD6F0 + i * 0x10, joint_matrix);
        vec_add_ab(&position, &position, &offset);
        func_003C5458(&position, D_L05_001DD710[i], D_L05_001DD6E0[i], D_L05_001DD6D8[i]);
    }
}
/* localdecomp:end func_L05_0035B308 */

/* localdecomp:start func_L05_0035B3F0 */
extern u8 *D_L05_001EA6D8[];
extern u8 *D_L05_001DFC80_0035B3F0;
extern u8 *D_L05_0021ED80_0035B3F0[];
extern u8 D_L05_001D66B0[8];
__asm__(".extern D_L05_001D66B0, 16");
extern f32 D_L05_001DD720;
__asm__(".extern D_L05_001DD720, 4");
extern f32 D_L05_001DD724;
__asm__(".extern D_L05_001DD724, 4");
extern f32 D_L05_001DD728;
__asm__(".extern D_L05_001DD728, 4");
extern f32 D_L05_001DD72C;
__asm__(".extern D_L05_001DD72C, 4");
extern f32 D_L05_001DD730;
__asm__(".extern D_L05_001DD730, 4");
extern f32 D_L05_001DD734;
__asm__(".extern D_L05_001DD734, 4");
extern f32 D_L05_001DD738;
__asm__(".extern D_L05_001DD738, 4");
extern f32 D_L05_001DD73C;
__asm__(".extern D_L05_001DD73C, 4");
extern s32 D_L05_001DD744;
__asm__(".extern D_L05_001DD744, 4");
extern s32 D_L05_001DD748;
__asm__(".extern D_L05_001DD748, 4");
extern f32 D_L05_001DD7A0;
__asm__(".extern D_L05_001DD7A0, 4");
extern s32 func_L05_0035CE98(u8 *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern void func_L05_0035E820(void *);
extern s32 func_L01_00454370_0035B3F0(void *, void *);
extern void func_L05_0035D300(u8 *);
extern void func_L01_00315900(void *, s32, s32);
extern void func_003C2880(u8 *);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_004561B8_0035B3F0(void *);
extern f32 func_L01_004395E0_0035B3F0(void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045BD10_0035B3F0(void *, f32);
extern void func_003C41A0(void *, void *, f32, f32, f32, f32);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_0045BD78_0035B3F0(void *, f32, f32, f32, f32);
extern s32 func_L01_0045BE38(void *, void *);
extern void func_L01_0045C150_0035B3F0(void *, void *, s32, s32);
extern void func_L05_0035E148(void *, f32);
extern void func_L05_0035E5A8(void *);
extern void func_L01_0045A748_0035B3F0(void *, void *);
extern s32 func_L05_0035E6C8(void *);
extern s32 func_L05_0035E640(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_L05_00362E38(void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_003C2F58(s32, s32, void *);
extern s32 func_00382468(s32);
extern f32 func_L01_00447878(void *, void *, s32, f32, f32);
extern u8 *func_L05_0032B880(void *, void *, void *, f32);
extern void func_L01_004468C8(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L05_0035D388(u8 *);
extern void func_0038CAD0(void *);
extern s32 func_0038CAD0_0035B3F0(void *);
extern s32 func_0038CB00_0035B3F0(void *);

typedef struct {
    u8 pad0[0x340];
    u8 *pts[16]; /* 0x340: the points state 5 picks the nearest of; their count is at 0x380 */
    u8 pad380[0x40];
    s32 ids[5]; /* 0x3C0: indexed by the s32 at 0x3D4 in state 12 */
} V_35B3F0;

/* Per-frame update of the Sharpshooter: reacts to alerts and hits, then runs its states (patrol
   a path, move to a cuboid or the target, leap a gap, fire, lob a projectile) and finishes the
   frame. */
void func_L05_0035B3F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 previous_position;
    vu0_v4 point;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 joint_matrix[4];
    f32 fr;
    s32 result;
    s32 i;
    u8 *e;
    u8 *position;

    if (func_L05_0035CE98(moby) != 0) {
        return;
    }
    position = moby + 0x10;
    previous_position = *(vu0_v4 *)position;
    /* Sub-state: alert posture, run alongside the state below. */
    switch (moby[0x95]) {
    case 0:
        if (*(s16 *)(pvars + 0x234) == 1) {
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
            func_L01_004450F0(moby, 6, 2);
            if (*(s32 *)(pvars + 0x3C0) != -1) {
                func_L05_0035E820(moby);
                func_L01_004450F0(moby, 0xC, -1);
            }
        } else if (*(s32 *)(pvars + 0x2D8) != 0) {
            if (func_0038CB00_0035B3F0(pvars + 0x2D6) != 0) {
                func_L01_004450F0(moby, 4, 1);
            }
        }
        break;
    case 1:
        if (*(s16 *)(pvars + 0x234) == 1) {
            func_L01_004450F0(moby, 8, 2);
        } else if (*(s32 *)(pvars + 0x2D0) == 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (*(s16 *)(pvars + 0x234) != 1) {
            func_L01_004450F0(moby, 4, 1);
        }
        break;
    case 3:
        result = func_L01_00454370_0035B3F0(moby, pvars + 0x160);
        if (result & 1) {
            func_L05_0035D300(moby);
            func_L01_00315900(moby, 0, 0);
            func_003C2880(moby);
            return;
        }
        if (result & 2) {
            if (*(s16 *)(pvars + 0x234) == 1) {
                func_L01_004450F0(moby, 8, 2);
                if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
                    if (moby[0x43] != 9) {
                        func_003C3A10(moby, 9, 5, 2);
                    }
                    func_L01_004450F0(moby, 0xB, -1);
                }
            } else {
                func_L01_004450F0(moby, 4, 1);
                *(s32 *)(pvars + 0x2D0) = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }

    /* Main state. */
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8_0035B3F0(moby) != 0 && moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 8);
        }
        break;
    case 4:
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            *(s32 *)(pvars + 0x2D8) = 0;
            if (*(s32 *)(pvars + 0x2D0) < 250) {
                *(s32 *)(pvars + 0x2D0) = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 14:
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            *(f32 *)(pvars + 0x3B8) = *(f32 *)(moby + 0x18);
        }
        if (moby[0x42] == 2) {
            f32 fr = func_L01_004395E0_0035B3F0(moby);
            if (7.0f < fr && fr < 19.0f) {
                func_0038CF68(&b, moby + 0xC0, 0.125f);
                vec_add_ba(&point, moby + 0x10, &b);
                func_L01_0045BD10_0035B3F0(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                                   *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
            }
            if (7.0f < fr && fr < 13.0f) {
                if (*(f32 *)(pvars + 0x3AC) < *(f32 *)(pvars + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(pvars + 0x3AC) - *(f32 *)(pvars + 0x3B8))) {
                    func_003C41A0(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC) + 3.0f + 1.0f, 0.05f, 0.23809525f, 0.5f);
                } else {
                    func_003C41A0(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC) + 3.0f, 0.05f, 0.23809525f, 0.5f);
                }
            }
            if (fr == 13.0f) {
                *(s32 *)(pvars + 0x3A8) = 0;
            }
            if (13.0f < fr && fr < 19.0f) {
                if (*(f32 *)(pvars + 0x3AC) < *(f32 *)(pvars + 0x3B8) &&
                    1.0f < fabs_asm(*(f32 *)(pvars + 0x3AC) - *(f32 *)(pvars + 0x3B8))) {
                    func_003C41A0(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC), 0.071428575f, 0.25f, 0.6f);
                } else {
                    func_003C41A0(&point.z, pvars + 0x3A8, *(f32 *)(pvars + 0x3AC), 0.05f, 0.25f, 0.5f);
                }
            }
            if (7.0f < fr && fr < 19.0f) {
                vec_sub_ab(&a, &point, moby + 0x10);
                func_L01_0045AA30(moby, &a);
            }
            if (moby[0x60] & 2) {
                if (moby[0x43] != 4) {
                    func_003C3A10(moby, 4, 0, 8);
                }
                func_L01_004450F0(moby, 6, 2);
            }
        }
        break;
    case 2:
        func_L01_0045BD78_0035B3F0(moby, 0.0042000003f, 0.060000002f, 0.010053097f, 0.25132743f);
        if (func_L01_0045BE38(moby, D_L05_0021ED80_0035B3F0[*(s32 *)(pvars + 0x3A0)]) != 0) {
            func_L01_004450F0(moby, 3, -1);
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 0x11);
            }
        }
        break;
    case 3:
        if (moby[0x60] & 2) {
            u8 *path = D_L05_0021ED80_0035B3F0[*(s32 *)(pvars + 0x3A0)];
            fr = func_0038CF38(moby + 0x10, path + 0x10);
            if (func_0038CF38(moby + 0x10, path + *(s32 *)path * 16) < fr) {
                func_L01_0045C150_0035B3F0(moby, D_L05_0021ED80_0035B3F0[*(s32 *)(pvars + 0x3A0)], 0, *(s32 *)path - 1);
            } else {
                func_L01_0045C150_0035B3F0(moby, D_L05_0021ED80_0035B3F0[*(s32 *)(pvars + 0x3A0)], *(s32 *)path - 1, 0);
            }
            func_L01_004450F0(moby, 2, -1);
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 0x11);
            }
        }
        break;
    case 5:
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            func_L01_0045BD78_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x390) = *(vu0_v4 *)(((V_35B3F0 *)pvars)->pts[0] + 0x10);
            for (i = 0; i < *(s32 *)(pvars + 0x380); i++) {
                fr = func_0038CF38(moby + 0x10, ((V_35B3F0 *)pvars)->pts[i] + 0x10);
                if (fr < func_0038CF38(moby + 0x10, pvars + 0x390)) {
                    *(vu0_v4 *)(pvars + 0x390) = *(vu0_v4 *)(((V_35B3F0 *)pvars)->pts[i] + 0x10);
                }
            }
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x390);
            func_L05_0035E148(moby, 4.0f);
        }
        func_L05_0035E5A8(moby);
        point = *(vu0_v4 *)(pvars + 0x390);
        if (1.0f < func_0038CF38(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x390);
            func_L05_0035E148(moby, 4.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x390);
        if (*(s32 *)(pvars + 0x2E4) >= 5 || func_0038CF38(moby + 0x10, pvars + 0x2F0) <= *(f32 *)(pvars + 0xA4)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x390);
            func_L05_0035E148(moby, 4.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        func_L01_0045A748_0035B3F0(moby, pvars + 0x2F0);
        if (func_0038CF38(moby + 0x10, pvars + 0x390) <= *(f32 *)(pvars + 0xA4)) {
            if (*(s16 *)(pvars + 0x3D2) != 0) {
                *(s32 *)(pvars + 0x384) = 1;
                if (moby[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 7, -1);
            } else {
                *(s32 *)(pvars + 0x384) = 1;
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 9, -1);
            }
        }
        break;
    case 6:
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            *(s32 *)(pvars + 0x384) = 0;
            func_L01_0045BD78_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x220);
            func_L05_0035E148(moby, 15.0f);
        }
        func_L05_0035E5A8(moby);
        point = *(vu0_v4 *)(pvars + 0x220);
        if (1.0f < func_0038CF38(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x220);
            func_L05_0035E148(moby, 15.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(pvars + 0x220);
        if (*(s32 *)(pvars + 0x2E4) >= 3) {
            result = func_L05_0035E6C8(moby);
            if (result == 1) {
                func_L01_004450F0(moby, 0xE, -1);
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(pvars + 0x220);
                func_L05_0035E148(moby, 15.0f);
                *(s32 *)(pvars + 0x2E4) = 0;
            }
        }
        func_L01_0045A748_0035B3F0(moby, pvars + 0x2F0);
        if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 8.0f && func_L05_0035E640(moby) != 0 &&
            *(s16 *)(pvars + 0x3D0) == 0) {
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
            func_L01_004450F0(moby, 7, -1);
            a = *(vu0_v4 *)(moby + 0x10);
            b = *(vu0_v4 *)(pvars + 0x220);
            a.z += *(f32 *)(pvars + 0x78);
            if (func_003D3CB0(&a, &b, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 9, -1);
            }
        }
        if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 12:
        e = D_L05_001DFC80_0035B3F0 + ((V_35B3F0 *)pvars)->ids[*(s32 *)(pvars + 0x3D4)] * 0x80;
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            *(s32 *)(pvars + 0x384) = 0;
            func_L01_0045BD78_0035B3F0(moby, 0.0096f, 0.15f, 0.010053097f, 0.25132743f);
            *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
            func_L05_0035E148(moby, 15.0f);
        }
        func_L05_0035E5A8(moby);
        point = *(vu0_v4 *)(pvars + 0x220);
        if (1.0f < func_0038CF38(pvars + 0x310, &point)) {
            *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
            *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
            func_L05_0035E148(moby, 15.0f);
            *(s32 *)(pvars + 0x2E4) = 0;
        }
        *(vu0_v4 *)(pvars + 0x300) = *(vu0_v4 *)(e + 0x30);
        if (*(s32 *)(pvars + 0x2E4) >= 3) {
            result = func_L05_0035E6C8(moby);
            if (result == 1) {
                func_L01_004450F0(moby, 0xE, -1);
                if (moby[0x43] != 2) {
                    func_003C3A10(moby, 2, 0, 4);
                }
            } else if (result != 2) {
                *(vu0_v4 *)(pvars + 0x2F0) = *(vu0_v4 *)(e + 0x30);
                *(vu0_v4 *)(pvars + 0x310) = *(vu0_v4 *)(e + 0x30);
                func_L05_0035E148(moby, 15.0f);
                *(s32 *)(pvars + 0x2E4) = 0;
            }
        }
        func_L01_0045A748_0035B3F0(moby, pvars + 0x2F0);
        if (func_0038CF38(moby + 0x10, e + 0x30) < 0.5f) {
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
            func_L01_004450F0(moby, 7, -1);
            a = *(vu0_v4 *)(moby + 0x10);
            b = *(vu0_v4 *)(pvars + 0x220);
            a.z += *(f32 *)(pvars + 0x78);
            if (func_003D3CB0(&a, &b, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 9, -1);
            }
        }
        if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        break;
    case 7:
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            f32 n;
            f32 w;
            func_L01_00443B88(pvars + 0x330, -D_L05_001DD734, D_L05_001DD734);
            n = (D_L05_001DD728 + D_L05_001DD72C) * 5.0f + 2.0f;
            w = D_L05_001DD730;
            *(f32 *)(pvars + 0x338) = -D_L05_001DD738;
            *(s32 *)(pvars + 0x2E0) = n / 6.0f;
            *(f32 *)(moby + 0x48) = w;
        }
        func_L01_0045AA10(moby, func_0038D160(*(f32 *)(*(u8 **)(pvars + 0x230) + 0x10) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(*(u8 **)(pvars + 0x230) + 0x14) - *(f32 *)(moby + 0x14)));
        if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 3.0f) {
            if (moby[0x43] != 9) {
                func_003C3A10(moby, 9, 0, 8);
            }
            func_L01_004450F0(moby, 0xB, -1);
        }
        if (*(s32 *)(pvars + 0x3DC) == *(s32 *)(pvars + 0x230)) {
            f32 q = (D_L05_001DD72C * 5.0f + 2.0f) / 6.0f;
            if (q < (f32)*(s32 *)(pvars + 0x2E0)) {
                *(s32 *)(pvars + 0x2E0) = q;
            }
        }
        if (func_0038CAD0_0035B3F0(pvars + 0x2E0) != 0) {
            if (moby[0x43] != 6) {
                func_003C3A10(moby, 6, 0, 3);
            }
            func_L01_004450F0(moby, 8, -1);
        }
        break;
    case 8:
        if (func_L01_0044E1B8(moby, 2.5f) != 0) {
            f32 k;
            func_003C2EC0(moby, 0, joint_matrix);
            func_0038D028(&point, &D_L05_001DD7A0, joint_matrix);
            vec_add_ba(&point, &joint_matrix[3], &point);
            vec_sub_ba(&a, pvars + 0x220, &point);
            func_L05_00362E38(moby, &point, &a, (f32)pvars[0x44]);
            k = func_003824E0(8.0f, 10.0f);
            func_L01_0046B458(&point, 0x19, k * 0.3f, k, 0xAF40DF20, 0, 10, D_L05_001D66B0, 0.0f, 0);
            func_L01_0046B458(&point, 0x19, k * 0.04f, k * 0.4f, 0x20FFFFFF, 1, -10, D_L05_001D66B0, 0.0f, 0);
        }
        if (moby[0x60] & 2) {
            func_003C2F58((s32)moby, 6, &point);
            if (func_003D3CB0(&point, pvars + 0x220, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230) &&
                *(s16 *)(pvars + 0x3D2) == 0) {
                if (moby[0x43] != 8) {
                    func_003C3A10(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 9, -1);
            } else if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 13.0f && func_L05_0035E640(moby) != 0) {
                if (moby[0x43] != 5) {
                    func_003C3A10(moby, 5, 0, 8);
                }
                func_L01_004450F0(moby, 7, -1);
                a = *(vu0_v4 *)(moby + 0x10);
                b = *(vu0_v4 *)(pvars + 0x220);
                a.z += *(f32 *)(pvars + 0x78);
                if (func_003D3CB0(&a, &b, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230) &&
                    *(s32 *)(pvars + 0x340) != 0) {
                    if (moby[0x43] != 4) {
                        func_003C3A10(moby, 4, 0, 8);
                    }
                    func_L01_004450F0(moby, 5, -1);
                }
            } else if (*(s32 *)(pvars + 0x3C0) == -1) {
                if (moby[0x43] != 4) {
                    func_003C3A10(moby, 4, 0, 8);
                }
                func_L01_004450F0(moby, 6, -1);
            }
            if (*(s32 *)(pvars + 0x3C0) != -1) {
                if (func_0038CF38(moby + 0x10, pvars + 0x220) < 13.0f) {
                    func_L05_0035E820(moby);
                    if (moby[0x43] != 4) {
                        func_003C3A10(moby, 4, 0, 8);
                    }
                    func_L01_004450F0(moby, 0xC, -1);
                } else {
                    func_L01_004450F0(moby, 7, -1);
                    if (moby[0x43] != 5) {
                        func_003C3A10(moby, 5, 0, 8);
                    }
                }
            }
            if (func_00382468(3) != 0 || *(s16 *)(pvars + 0x3D2) != 0) {
                if (moby[0x43] != 7) {
                    func_003C3A10(moby, 7, 0, 5);
                }
                *(s32 *)(pvars + 0x2D0) = func_00382468(200) + 200;
                func_L01_004450F0(moby, 0xA, -1);
            }
            if (func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 2.0f) {
                if (moby[0x43] != 9) {
                    func_003C3A10(moby, 9, 0, 8);
                }
                func_L01_004450F0(moby, 0xB, -1);
            }
        }
        break;
    case 11: {
        f32 fr;
        if (func_L01_004561B8_0035B3F0(moby) != 0) {
            func_L01_0045BD78_0035B3F0(moby, D_L05_001DD724 * 0.00040000002f, D_L05_001DD720 * 0.020000001f, 0.010053097f,
                              0.25132743f);
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 6, -1);
            if (moby[0x43] != 4) {
                func_003C3A10(moby, 4, 0, 8);
            }
        }
        fr = func_L01_004395E0_0035B3F0(moby);
        if (fr < (f32)D_L05_001DD744) {
            func_L01_0045AA10(moby, func_0038D160(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10),
                                               *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14)));
        } else if (fr < (f32)D_L05_001DD748) {
            point = *(vu0_v4 *)(moby + 0xC0);
            vec_add_ba(&point, &point, moby + 0x10);
            func_L01_0045A748_0035B3F0(moby, &point);
        }
        if (16.0f < fr && fr < 22.0f) {
            func_L01_004468C8(moby, 7, pvars[0x5F] ? 0x10001 : 1, 0, 1, 0, 0.6f, (f32)pvars[0x45], D_L05_001DD73C);
        }
        break;
    }
    case 9:
        func_L01_0045AA10(moby, func_0038D160(*(f32 *)(*(u8 **)(pvars + 0x230) + 0x10) - *(f32 *)(moby + 0x10),
                                           *(f32 *)(*(u8 **)(pvars + 0x230) + 0x14) - *(f32 *)(moby + 0x14)));
        if (func_L01_0044E1B8(moby, 16.0f) != 0) {
            u8 *q;
            func_003C2F58((s32)moby, 5, &point);
            func_0038CF68(&a, moby + 0xC0, func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) / 1.3f * 0.020000001f);
            a.z = func_L01_00447878(&point, pvars + 0x220, 0,
                                    func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) * 0.020000001f, -0.0044f);
            q = func_L05_0032B880(&point, &a, moby, (f32)pvars[0x46]);
            *(f32 *)(q + 0x2C) = *(f32 *)(q + 0x2C) * 1.5f;
        }
        if (moby[0x60] & 2) {
            func_L01_004450F0(moby, 7, -1);
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
        }
        break;
    case 10:
        if (moby[0x42] == 0 || func_L01_0044E1B8(moby, 35.0f) != 0) {
            if (*(s16 *)(pvars + 0x3D2) == 0 || *(s32 *)(pvars + 0x2D0) < *(u16 *)(moby + 0x96)) {
                func_003C2F58((s32)moby, 6, &point);
                if (func_003D3CB0(&point, pvars + 0x220, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230)) {
                    if (func_0038CF38(moby + 0x10, pvars + 0x220) < 13.0f && *(s16 *)(pvars + 0x3D2) != 0) {
                        if (moby[0x43] != 8) {
                            func_003C3A10(moby, 8, 0, 5);
                        }
                        func_L01_004450F0(moby, 9, -1);
                    } else if (*(s32 *)(pvars + 0x3C0) != -1) {
                        func_L05_0035E820(moby);
                        if (moby[0x43] != 4) {
                            func_003C3A10(moby, 4, 0, 8);
                        }
                        func_L01_004450F0(moby, 0xC, -1);
                    }
                } else if ((*(s16 *)(pvars + 0x3D2) != 0 ||
                            func_0038CF38(moby + 0x10, *(u8 **)(pvars + 0x230) + 0x10) < 8.0f) &&
                           func_L05_0035E640(moby) != 0 && *(s16 *)(pvars + 0x3D0) == 0) {
                    if (moby[0x43] != 5) {
                        func_003C3A10(moby, 5, 0, 8);
                    }
                    func_L01_004450F0(moby, 7, -1);
                    a = *(vu0_v4 *)(moby + 0x10);
                    b = *(vu0_v4 *)(pvars + 0x220);
                    a.z += *(f32 *)(pvars + 0x78);
                    if (func_003D3CB0(&a, &b, 0, moby, 0) != 0 && D_L05_001EA6D8[0] != *(u8 **)(pvars + 0x230) &&
                        *(s32 *)(pvars + 0x340) != 0) {
                        if (moby[0x43] != 4) {
                            func_003C3A10(moby, 4, 0, 8);
                        }
                        func_L01_004450F0(moby, 5, -1);
                    }
                } else if (*(s32 *)(pvars + 0x3C0) == -1) {
                    if (moby[0x43] != 4) {
                        func_003C3A10(moby, 4, 0, 8);
                    }
                    func_L01_004450F0(moby, 6, -1);
                }
            }
            if (moby[0x20] == 10 && moby[0x42] == 7 && moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
        }
        break;
    }

    vec_sub_ba(&point, moby + 0x10, &previous_position);
    if (func_0038CED8(&point) < 0.060000002f && (u8)(moby[0x20] - 5) < 2) {
        (*(s32 *)(pvars + 0x2E4))++;
    } else {
        func_0038CAD0(pvars + 0x2E4);
    }
    func_L05_0035D388(moby);
}
/* localdecomp:end func_L05_0035B3F0 */

/* localdecomp:start func_L05_0035CE98 */
extern s32 func_L05_0035D078(u8 *);
extern void func_L05_0035D300(u8 *);
extern void func_003C2880(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L01_003A6BB0(void *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Sharpshooter update: first-frame setup, removal on death, hit reaction,
   infection, team listing and target search. Returns 1 when the caller should stop. */
s32 func_L05_0035CE98(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L05_0035D078(moby) != 0) return 1;
    }
    if (pvars[0x5E] != 0) {
        func_L05_0035D300(moby);
        func_003C2880(moby);
        return 1;
    }
    if (pvars[0x3E] == 2) {
        func_L05_0035D300(moby);
        return 1;
    }
    if (func_L01_00452FB0(moby, pvars + 0x160, 0, 0, 0) != 0) func_L01_003A6BB0(moby);
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        func_L01_00456BD0(moby, 3);
        if (moby[0x95] == 0) {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C0), *(f32 *)(pvars + 0x2C4), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            func_L01_00456C98(moby, *(s32 *)(pvars + 0x2C8), *(f32 *)(pvars + 0x2CC), 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L05_0035CE98 */

/* localdecomp:start func_L05_0035D078 */
typedef int Q_35D078 __attribute__((mode(TI)));
typedef struct {
 u8 pad000[0x30];
 float f030;
 s16 f034;
 u8 pad036[0x3];
 u8 f039;
 u8 pad03a[0x4];
 u8 f03e;
 u8 f03f;
 float f040;
 u8 pad044[0x14];
 u8 f058;
 u8 pad059[0x1];
 u8 f05a;
 u8 pad05b[0x15];
 float f070;
 float f074;
 float f078;
 float f07c;
 float f080;
 u8 pad084[0x18];
 float f09c;
 float f0a0;
 u8 pad0a4[0xcc];
 u8 f170;
 u8 f171;
 u8 f172;
 u8 pad173[0x3];
 u8 f176;
 u8 pad177[0x5];
 float f17c;
 float f180;
 float f184;
 float f188;
 float f18c;
 float f190;
 float f194;
 s16 f198;
 u8 pad19a[0x2];
 float f19c;
 u8 pad1a0[0x8];
 u8 f1a8;
 u8 f1a9;
 u8 pad1aa[0xe];
 float f1b8;
 float f1bc;
 u8 pad1c0[0xc];
 u8 f1cc;
 u8 f1cd;
 u8 f1ce;
 u8 f1cf;
 u8 pad1d0[0x2];
 u8 f1d2;
 u8 f1d3;
 u8 pad1d4[0x3];
 u8 f1d7;
 u8 f1d8;
 u8 f1d9;
 u8 f1da;
 u8 f1db;
 u8 pad1dc[0x1c4];
 s32 f3a0;
 u8 pad3a4[0xc];
 Q_35D078 f3b0;
} Data_35D078;
extern float D_L05_001DD7B0;
__asm__(".extern D_L05_001DD7B0, 4");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
/* First-frame setup of the Sharpshooter: fills its pvars, scales the moby and picks state 1, or
   state 2 when a path is set (pvars +0x3A0). Always returns 0. */
s32 func_L05_0035D078(u8 *moby) {
 float half_time=0.5f;
 float long_time=0.4000000059604645f;
 float short_time=0.20000000298023224f;
 Data_35D078 *pvars=*(Data_35D078 **)(moby+0x68);
 pvars->f170=13;
 pvars->f171=10;
 pvars->f172=11;
 pvars->f1a8=3;
 pvars->f176=12;
 pvars->f17c=0.32000002f;
 pvars->f180=0.120000005f;
 pvars->f184=0.0088f;
 pvars->f190=half_time;
 pvars->f188=0.014800001f;
 pvars->f19c=long_time;
 pvars->f18c=0.016f;
 pvars->f1cc=6;
 pvars->f1cd=12;
 pvars->f194=half_time;
 pvars->f1ce=6;
 pvars->f1d2=8;
 pvars->f1d3=15;
 pvars->f1cf=12;
 pvars->f1da=2;
 pvars->f1d7=0;
 pvars->f1db=17;
 pvars->f198=0;
 pvars->f1d8=3;
 pvars->f1bc=long_time;
 pvars->f1a9=1;
 pvars->f070=0.699999988079071f;
 pvars->f1b8=short_time;
 pvars->f1d9=3;
 pvars->f074=short_time;
 pvars->f078=0.75f;

 pvars->f07c=1.0f;
 pvars->f080=1.483529806137085f;
 pvars->f0a0=0.3490658402442932f;
 pvars->f09c=0.00392f;
 func_L01_0045BD78(moby,0.0096f,0.15f,0.010053097f,0.25132743f);
 pvars->f058=20; pvars->f05a=14;
 pvars->f3b0=*(Q_35D078 *)(moby+0x10);
 if(pvars->f034==0) { pvars->f034=8; pvars->f030=8.0f; }
 pvars->f039=1; pvars->f03e=1; pvars->f03f=0; pvars->f040=1.0f;
 *(float *)(moby+0x2c)*=D_L05_001DD7B0;
 func_L01_004450F0(moby,1,0);
 if(moby[0x43]) func_003C3A10(moby,0,0,0);
 if(pvars->f3a0!=-1) {
  func_L01_004450F0(moby,2,-1);
  if(moby[0x43]!=3) func_003C3A10(moby,3,0,0);
 }
 return 0;
}
/* localdecomp:end func_L05_0035D078 */

/* localdecomp:start func_L05_0035D300 */
extern u8 D_001A30B0[];
extern void func_003A4F28(s32);
extern void func_L01_004443E8(u8 *, s32, s32);
extern void func_003C2880(u8 *);

/* Removes the Sharpshooter: stops its looping sound if the slot is still its own, counts the
   kill and frees the moby. */
void func_L05_0035D300(u8 *moby)
{
    u8 *pvars;
    s32 sound_slot;
    u8 *slot;

    pvars = *(u8 **)(moby + 104);
    sound_slot = *(s32 *)(pvars + 748);
    if (sound_slot != -1) {
        slot = D_001A30B0 + (sound_slot << 7);
        if (*(u8 **)(slot + 220) == moby && slot[208] != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(pvars + 748) = -1;
    func_L01_004443E8(moby, 0, 3);
    func_003C2880(moby);
}
/* localdecomp:end func_L05_0035D300 */

/* localdecomp:start func_L05_0035D388 */
extern u8 D_001A30B0[];
extern void func_L05_0035D560(s32);
extern void func_L05_0035D590(u8 *);

/* End of the Sharpshooter's frame: ticks timers, aims the joint layer, probes the ground when
   near, restarts its looping sound if the slot was lost and queues its glow and beam draws. */
void func_L05_0035D388(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    func_0038CAD0(pvars + 0x2D0);
    func_0038CB00(pvars + 0x2D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    func_L01_00451DF8(moby, pvars + 0x240, 6, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L05_001E2700, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    sound_slot = *(s32 *)(pvars + 0x2EC);
    if (sound_slot == -1 || (slot = D_001A30B0 + (sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
        *(s32 *)(pvars + 0x2EC) = func_003A52A0(1, 4, moby);
    }
    func_L01_00404808(func_L05_0035D560, moby);
    func_L01_00404808(func_L05_0035D590, moby);
}
/* localdecomp:end func_L05_0035D388 */
