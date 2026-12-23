#include "common.h"
#include "vu0.h"

typedef struct { u8 pad[0x3EC]; void *x3EC; u8 pad2[4]; s16 x3F4; } V_35EE8;
typedef struct { u8 pad[0x68]; V_35EE8 *x68; } O_35EE8;

/* localdecomp:start func_L05_00355DD8 */
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045AA10(void *, f32);
extern void func_L01_0045D218(void *, void *);

/* Keeps the bot where it stands while turning it towards the point; with pvars +0x3DA set it
   only holds its position through the walker. */
void func_L05_00355DD8(u8 *moby, vu0_v4 *point) {
    vu0_v4 point_copy = *point;
    vu0_v4 offset;
    if (*(s16 *)(*(u8 **)(moby + 0x68) + 0x3DA) == 0) {
        f32 x = point_copy.x;
        f32 y = point_copy.y;
        func_L01_0045AA10(moby, func_0038D160(x - *(f32 *)(moby + 0x10), y - *(f32 *)(moby + 0x14)));
    } else {
        vec_sub_ab(&offset, &point_copy, moby + 0x10);
        func_L01_0045D218(moby, moby + 0x10);
    }
}
/* localdecomp:end func_L05_00355DD8 */

/* localdecomp:start func_L05_00355E58 */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;
extern f32 func_L05_00355D00(u8 *, Vec4 *);
extern s32 func_L02_003E6F38(f32, f32, f32);
/* Returns 1 when the point is under 3 units away and about level with 1 unit above the moby
   (tolerance 1.5): probably melee range. */
s32 func_L05_00355E58(u8 *moby, Vec4 *point) {
    s32 result = 0;
    Vec4 point_copy;
    point_copy = *point;
    if (func_L05_00355D00(moby, &point_copy) < 3.0f) {
        result = func_L02_003E6F38(*(f32 *)(moby + 24) + 1.0f, point->f[2], 1.5f) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355E58 */

/* localdecomp:start func_L05_00355EE8 */
extern s32 func_L05_00355B30(u8 *a0);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L05_0035AA68();

/* Starts the bot's moving animation: on torso only (sequence 5) when flying, otherwise on legs
   and torso, sequence 5 or 6 by pvars +0x3F4. */
void func_L05_00355EE8(O_35EE8 *moby) {
    V_35EE8 *pvars = moby->x68;
    if (func_L05_00355B30((u8 *)moby) == 0) {
        if (pvars->x3F4 != 0) {
            func_L05_0035AA68(moby, 5, 0, 8);
        } else {
            func_L05_0035AA68(moby, 6, 0, 8);
        }
    } else {
        func_003C3A10(pvars->x3EC, 5, 0, 8);
    }
}
/* localdecomp:end func_L05_00355EE8 */

/* localdecomp:start func_L05_00355F60 */
extern s32 func_L05_0035AC08(u8 *);
extern s32 func_L05_0035ACD8(u8 *);

/* Returns whether the bot may fire: with pvars byte +0x5F set (infected) it needs a line of
   fire; otherwise it needs its group's firing turn (+0xBC zero) and no other Soldier Bot in the
   way. */
s32 func_L05_00355F60(u8 *moby) {
    s32 result;
    if ((*(u8 **)(moby + 104))[95] != 0) {
        return func_L05_0035AC08(moby);
    }
    result = 0;
    if (moby[188] == 0) {
        result = func_L05_0035ACD8(moby) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_00355F60 */

/* localdecomp:start func_L05_00355FB0 */
extern s32 D_L05_001DFBD8;
extern void *D_L05_0021DAE0[];
extern void func_L01_00445BE0(s32, s32);
/* Takes the firing turn for the moby's group: if the moby's byte +0xBC is 0, sets it to 1 on
   every group member and back to 0 on the moby itself. */
void func_L05_00355FB0(u8 *moby) {
    if (moby[188] == 0) {
        s32 group = moby[33];
        if (group < D_L05_001DFBD8 && D_L05_0021DAE0[group] != 0) {
            func_L01_00445BE0(group, 1);
            moby[188] = 0;
        }
    }
}
/* localdecomp:end func_L05_00355FB0 */

/* localdecomp:start func_L05_00356018 */
extern void *D_L05_0021DAE0[];
extern s32 D_L05_001DFBD8;
extern void func_L01_00445BE0(s32, s32);
/* Gives up the firing turn: if the moby holds it (byte +0xBC is 0), clears that byte on every
   member of its group. */
void func_L05_00356018(u8 *moby) {
    if (moby[188] == 0) {
        u8 group = moby[33];
        if (group < D_L05_001DFBD8 && ((s32 *)&D_L05_0021DAE0)[group] != 0) {
            func_L01_00445BE0(group, 0);
        }
    }
}
/* localdecomp:end func_L05_00356018 */

/* localdecomp:start func_L05_00356070 */
extern f32 D_L05_001DF6CC;
extern f32 D_L05_001DF6D0;

/* Returns 1 when both floats D_L05_001DF6D0 and D_L05_001DF6CC are below the limit. */
s32 func_L05_00356070(f32 limit) {
    s32 result;

    result = 0;
    if ((D_L05_001DF6D0 < limit) && (D_L05_001DF6CC < limit)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_00356070 */

/* localdecomp:start func_L05_003560A8 */
__asm__(".extern D_L05_001DD600, 8");
extern u8 D_L05_001DD600[8];
/* When a1 is 2, stores 12 through a2 and returns the data at D_L05_001DD600; otherwise returns
   0. */
u8 *func_L05_003560A8(s32 a0, s32 a1, s32 *a2) {
    if (a1 == 2) {
        *a2 = 12;
        return D_L05_001DD600;
    }
    return 0;
}
/* localdecomp:end func_L05_003560A8 */

/* localdecomp:start func_L05_003560C8 */
typedef union Mo_60C8_ { u8 b[0x100]; s8 c[0x100]; s16 h[0x80]; u16 uh[0x80]; s32 i[0x40]; u32 u[0x40]; f32 f[0x40]; void *p[0x40]; union Pv_60C8_ *pv[0x40]; union Mo_60C8_ *mp[0x40]; u128_t q[0x10]; } Mo_60C8;
typedef union Pv_60C8_ { u8 b[0x420]; s8 c[0x420]; s16 h[0x210]; u16 uh[0x210]; s32 i[0x108]; u32 u[0x108]; f32 f[0x108]; void *p[0x108]; Mo_60C8 *mp[0x108]; u128_t q[0x42]; } Pv_60C8;
typedef struct { s32 n; s32 pad[3]; u128_t pt[1]; } Path_60C8;
typedef struct { u8 x0[2]; s16 n; u8 x4[0xC]; s32 *list; u8 x14[0x1C]; } Area_60C8;
typedef struct { u8 x0[0x30]; Area_60C8 a[1]; } Zones_60C8;
typedef struct { u8 x0[0x30]; u128_t pos; u8 x40[0x40]; } Spot_60C8;

extern s32 D_L05_001DFBD8;
extern void *D_L05_0021DAE0[];
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0045D218(void *, void *);
extern s32 func_L05_00355B30(u8 *);
extern f32 func_L05_00355D00(u8 *, Vec4 *);
extern s32 func_L05_00355E58(u8 *, Vec4 *);
extern s32 func_L05_00355F60(u8 *);
extern void func_L05_00355FB0(u8 *);
extern void func_L05_00356018(u8 *);
extern void func_L05_0035AA68();
extern s32 func_L05_0035ACD8(u8 *);
extern void func_L05_00355EE8(O_35EE8 *);
extern s32 func_L05_00359878(u8 *);
extern void func_L01_004AA7E8(Mo_60C8 *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L05_0035A568(u8 *, s32);
extern void func_003C2880(u8 *);
extern s32 func_L01_004561E0(Mo_60C8 *);
extern s32 func_00382498(s32, s32);
extern s32 func_0038CB00_003560C8(void *);
extern s32 func_0038CAD0_003560C8(void *);
extern s32 func_L01_0045D218_003560C8(void *, void *);
extern s32 func_L05_00355DD8_003560C8(u8 *, vu0_v4 *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00409598(Mo_60C8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_00454370(Mo_60C8 *, u8 *);
extern s32 func_L01_004561B8(Mo_60C8 *);
extern void func_L01_0045BD78(Mo_60C8 *, f32, f32, f32, f32);
extern void func_L01_0045C150(Mo_60C8 *, Path_60C8 *, s32, s32);
extern s32 func_L03_00449C30(Mo_60C8 *, s32);
extern s32 func_L01_0045BDE8(Mo_60C8 *, s32);
extern s32 func_L05_00454940(Mo_60C8 *, void *);
extern void func_L05_00454970(Mo_60C8 *, void *);
extern s32 func_00382468(s32);
extern f32 *func_00382348(Mo_60C8 *);
extern s32 func_L01_00445AD0(s32, s32, s32);
extern s32 func_L01_0045C2A0(Mo_60C8 *, f32, f32, f32);
extern f32 func_L01_004395E0(Mo_60C8 *);
extern void func_L01_0045A9F0(Mo_60C8 *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L01_0045A748(Mo_60C8 *, void *);
extern void func_L01_0045A898(Mo_60C8 *, void *, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_L01_0045BD10(Mo_60C8 *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00459188(Mo_60C8 *, Mo_60C8 *, u8 *);
extern void func_L01_00458F78(Mo_60C8 *, u8 *, s32, s32);
extern void func_L01_0045A7A8(Mo_60C8 *, u8 *, f32);
extern s32 func_L05_0035AAC8();
extern s32 func_L05_00355C70(Mo_60C8 *);
extern s32 func_L05_00355C48(Mo_60C8 *);
extern s32 func_L05_00355AE8(void *);
extern void func_L01_004591B8(Mo_60C8 *, Vec4 *, u8 *);
extern f32 func_L01_0040E570(void *, void *);
extern void func_L05_0035AEC8();
extern f32 func_L05_00355C98(Mo_60C8 *, Vec4 *, Vec4 *);
extern void func_L05_0035AD60(u8 *);
extern s32 func_L05_00355BD8();
extern s32 func_L05_00355B80(void *);
extern s32 func_L01_003EBED0(Mo_60C8 *);
extern f32 func_L05_00355D60(Mo_60C8 *, Mo_60C8 *);
extern void func_003C2F58(s32, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00446780(Mo_60C8 *, f32, Vec4 *, s32, f32, f32, s32, s32, s32);
extern void func_L05_00358FF8();
extern void func_L05_0035A880(u8 *);

extern s32 D_L05_001D6694;
extern s32 D_001D545C;
extern s32 D_L05_001DBBE0;
extern s32 D_L05_001DF6C0;
extern u8 *D_L05_001DFB9C;
extern Path_60C8 *D_L05_0021ED80[];
extern u8 *D_L05_001DF7CC;
extern Spot_60C8 *D_L05_001DFC80;

/* Per-frame update of the Soldier Bot: its legs (this moby) and torso (pvars +0x3EC). Handles
   hiding and damage, alerting and shooting, the state machine that walks or flies it along paths
   and cuboids, then places the torso. */
void func_L05_003560C8(Mo_60C8 *moby) {
    Pv_60C8 *pvars;
    s32 anim_done;
    Vec4 sp10;
    Vec4 sp20;
    Vec4 sp30;
    Vec4 sp40;
    Vec4 sp50;
    Vec4 sp60;

    pvars = moby->pv[0x68/4];
    if ((pvars->i[0x3A0/4] != 0) && ((moby->b[0x34] ^ 1) & 1)) {
        moby->i[0x98/4] = 0;
        moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
        if ((pvars != 0) && (pvars->mp[0x3EC/4] != 0)) {
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            func_L01_004AA7E8(pvars->mp[0x3EC/4], 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
        }
    }
    if (func_L05_00359878(moby->b) != 0) {
        return;
    }
    if (D_L05_001D6694 == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98/4] = 0;
            moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            func_L01_004AA7E8(pvars->mp[0x3EC/4], 1);
            pvars->i[0x400/4] = 1;
        }
        return;
    }
    if (pvars->i[0x400/4] != 0) {
        moby->uh[0x34/2] &= 0xFFBE;
        moby->uh[0x34/2] |= moby->mp[0x24/4]->uh[0x44/2] & 0x1000;
        moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
        pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
        pvars->mp[0x3EC/4]->uh[0x34/2] |= pvars->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
        pvars->mp[0x3EC/4]->i[0x98/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
        pvars->i[0x400/4] = 0;
    }
    if (pvars->h[0x3DA/2] != 0) {
        moby->uh[0x34/2] |= 0x100;
    }
    if (pvars->f[0x30/4] <= 0.0f) {
        func_003A52A0(5, 0, moby);
        func_L05_0035A568(moby->b, 0);
        func_003C2880(moby->b);
        return;
    }
    if ((moby->b[0x34] ^ 1) & 1) {
        D_L05_001DBBE0 |= 1;
        if (moby->i[0x98/4] == 0) {
            moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
            moby->uh[0x34/2] |= 0x1000;
        }
    }
    /* Sub-state: the alert and shooting posture, run alongside the state below. */
    switch (moby->b[0x95]) {
    case 0:
        if ((func_L01_004561E0(moby) != 0) && (pvars->h[0x3D6/2] == 0)) {
            if (!((pvars->i[0x3A0/4] != 0) && (pvars->i[0x3C4/4] < 0))) {
                pvars->h[0x3D6/2] = (func_00382498(0, 0x1E) * 5 + 2) / 6;
            }
            if (D_001D545C != 0x11) {
                pvars->i[0x3C4/4] = 0;
            }
        }
        if ((pvars->h[0x234/2] == 1) && (func_0038CB00_003560C8(pvars->b + 0x3D6) != 0)) {
            if (pvars->i[0x3A0/4] != 0) {
                if (pvars->i[0x3C4/4] >= 0) {
                    moby->b[0x95] = 1;
                    break;
                }
                moby->uh[0x34/2] &= 0xFFBE;
                moby->uh[0x34/2] |= moby->mp[0x24/4]->uh[0x44/2] & 0x1000;
                moby->i[0x98/4] = moby->mp[0x24/4]->i[0x10/4];
                pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBE;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= pvars->mp[0x3EC/4]->mp[0x24/4]->uh[0x44/2] & 0x1000;
                pvars->mp[0x3EC/4]->i[0x98/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->i[0x10/4];
                pvars->i[0x3A0/4] = 0;
            }
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            func_L01_004450F0(moby, 0xA, 2);
        }
        break;
    case 1:
        if (pvars->i[0x3A0/4] != 0) {
            if (func_0038CAD0_003560C8(pvars->b + 0x3C4) != 0) {
                func_L01_00409598(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                func_L01_00409598(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->i[0x3A0/4] = 0;
                func_L01_004450F0(moby, 0xA, 2);
            }
        } else if (pvars->h[0x234/2] == 1) {
            func_L01_004450F0(moby, 0xA, 2);
        } else if (func_0038CAD0_003560C8(pvars->b + 0x3D0) != 0) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFD;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFB;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFFE;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xFFBF;
            moby->uh[0x34/2] &= 0xFFBA;
        } else if ((pvars->h[0x234/2] != 1) && (pvars->i[0x3E0/4] != 2)) {
            func_L01_004450F0(moby, 1, 1);
            func_L05_0035AA68(moby, 8, 0, 8);
            pvars->i[0x3D0/4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            func_L05_00356018(moby->b);
        }
        break;
    case 3:
        if (func_L01_004561E0(moby) != 0) {
            func_L05_00356018(moby->b);
            if ((moby->b[0x42] == 0x10) || (moby->b[0x43] == 0x10)) {
                moby->f[0x48/4] = 2.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
            func_003A52A0(7, 0, moby);
        }
        {
            s32 r = func_L01_00454370(moby, pvars->b + 0x160);
            if (pvars->f[0x30/4] <= 0.0f) {
                func_L05_0035A568(moby->b, 0);
                func_003A52A0(5, 0, moby);
                func_003C2880(moby->b);
                return;
            }
            if (r & 2) {
                moby->f[0x48/4] = 1.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                func_L01_004450F0(moby, 0xA, 2);
                if ((func_L05_00355B30(moby->b) == 0) && (func_L05_00355E58(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
                    func_L01_004450F0(moby, 0x10, -1);
                    func_L05_0035AA68(moby, 0xF, 3, 2);
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    /* Main state. */
    switch (moby->b[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            u8 a;
            u8 b;
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            func_L01_0045BD78(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            a = 0;
            b = 0;
            if ((pvars->i[0x390/4] != -1) && (moby->b[0x95] == 0)) {
                Path_60C8 *p;
                f32 d;
                u8 c;
                if (pvars->i[0x3FC/4] != 0) {
                    a = 0x13;
                    b = 2;
                    pvars->i[0xA8/4] |= 0x414;
                } else {
                    a = 4;
                    b = 4;
                }
                p = D_L05_0021ED80[pvars->i[0x390/4]];
                sp10.q = p->pt[0];
                d = func_L05_00355D00(moby->b, &sp10);
                sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                {
                    s32 t = func_L05_00355D00(moby->b, &sp20) < d;
                    c = t;
                }
                if (c) {
                    func_L01_0045C150(moby, p, 0, p->n - 1);
                } else {
                    func_L01_0045C150(moby, p, p->n - 1, 0);
                }
            } else {
                if (moby->b[0x95] != 0) {
                    a = 2;
                    b = 2;
                }
                if (pvars->i[0x3FC/4] != 0) {
                    b = 2;
                }
                if (moby->b[0x42] == 9) {
                    b = 8;
                    a = 8;
                } else if (moby->b[0x42] == 0xD) {
                    b = 0xC;
                    a = 0xC;
                } else if (pvars->mp[0x3EC/4]->b[0x42] == 9) {
                    a = 8;
                    b = 8;
                } else if (((pvars->mp[0x3EC/4]->b[0x42] == 8) || (pvars->mp[0x3EC/4]->b[0x42] == 0xC)) && (moby->b[0x42] != 0xFF)) {
                    b = pvars->mp[0x3EC/4]->b[0x42];
                    a = moby->b[0x42];
                }
                if (pvars->i[0x3FC/4] != 0) {
                    pvars->i[0xA8/4] |= 0x414;
                    a = 0x13;
                }
            }
            if ((b == 8) || (b == 0xC)) {
                pvars->mp[0x3EC/4]->b[0x20] = 0;
            }
            if (moby->b[0x43] != a) {
                func_003C3A10(moby, a, 0, 8);
            }
            if (pvars->mp[0x3EC/4]->b[0x43] != b) {
                func_003C3A10(pvars->mp[0x3EC/4], b, 0, 8);
            }
        }
        if ((pvars->i[0x390/4] != -1) && (moby->b[0x95] == 0)) {
            s32 r;
            if (pvars->h[0x3DA/2] != 0) {
                r = func_L03_00449C30(moby, pvars->i[0x390/4]);
            } else {
                r = func_L01_0045BDE8(moby, pvars->i[0x390/4]);
            }
            if (r != 0) {
                func_L01_004450F0(moby, 1, -1);
            } else if (func_L05_00355B30(moby->b) != 0) {
                func_L05_00454940(moby, &D_L05_0021ED80[pvars->i[0x390/4]]->pt[pvars->h[0x138/2]]);
            }
        } else if (func_00382468(0xFA) == 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            if (func_L05_00355B30(moby->b) != 0) {
                func_003C3A10(pvars->mp[0x3EC/4], 3, 0, 0xC);
            } else if (moby->b[0x95] == 0) {
                func_L05_0035AA68(moby, 1, 0, 8);
            } else {
                func_L05_0035AA68(moby, 3, 0, 8);
            }
        }
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            func_L01_004450F0(moby, moby->b[0x94], -1);
        }
        break;
    case 3:
        if ((pvars->i[0x3A0/4] != 0) && ((moby->b[0x34] ^ 1) & 1)) {
            moby->i[0x98/4] = 0;
            moby->uh[0x34/2] = (moby->uh[0x34/2] | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 0x41;
            pvars->mp[0x3EC/4]->uh[0x34/2] &= 0xEFFF;
            pvars->mp[0x3EC/4]->i[0x98/4] = 0;
            func_L01_004AA7E8(pvars->mp[0x3EC/4], 1);
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
            pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
        }
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if (D_L05_001DF6C0 >= 3) {
            Mo_60C8 *t = (Mo_60C8 *)(D_L05_001DFB9C + pvars->i[0x3A4/4] * 0x100);
            f32 *hp = func_00382348(t);
            if ((t == 0) || (t->b[0x20] == 0xFE) || (t->b[0x20] == 0xFD) || ((hp != 0) && (*hp <= 0.0f))) {
                pvars->q[0x350/16] = ((Mo_60C8 *)(D_L05_001DFB9C + pvars->i[0x3A4/4] * 0x100))->q[1];
                if (func_0038CAD0_003560C8(pvars->b + 0x3C4) != 0) {
                    pvars->i[0x3A0/4] = 0;
                    pvars->i[0x3A4/4] = -1;
                    func_L01_004450F0(moby, 1, 0);
                    func_L01_00409598(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    func_L01_00409598(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                    pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                    pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
                }
            }
        }
        break;
    case 4:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if ((D_L05_001DF6C0 >= 3) && (func_L01_00445AD0(pvars->i[0x3A8/4], -1, 1) == 0)) {
            if (func_0038CAD0_003560C8(pvars->b + 0x3C4) != 0) {
                pvars->i[0x3A0/4] = 0;
                func_L01_004450F0(moby, 1, 0);
                func_L01_00409598(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                func_L01_00409598(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 5:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        if (func_L01_004561B8(moby) != 0) {
            pvars->i[0x3E4/4] = 0;
        }
        if (D_L05_001DF6C0 >= 3) {
            if (pvars->i[0x3E4/4] == 0) {
                if (pvars->i[0x39C/4] > 0) {
                    pvars->i[0x3E4/4] = 1;
                    if (moby->b[0x21] != 0xFF) {
                        s16 *q = ((s16 **)D_L05_0021DAE0)[moby->b[0x21]];
                        while ((moby->b[0x21] != 0xFF) && (moby->b[0x21] <= D_L05_001DFBD8) && (q != 0)
                               && ((q[-1] >= 0) || (q == ((s16 **)D_L05_0021DAE0)[moby->b[0x21]]))) {
                            Mo_60C8 *e = (Mo_60C8 *)(D_L05_001DFB9C + ((*q & 0x7FFF) << 8));
                            if (e == 0) {
                                break;
                            }
                            if ((e->h[0xAA/2] == 0x1625) && (e->pv[0x68/4] != 0)) {
                                e->pv[0x68/4]->i[0x39C/4]--;
                            }
                            q++;
                        }
                    }
                }
                if (pvars->i[0x3E4/4] == 0) {
                    break;
                }
            }
            if (func_0038CAD0_003560C8(pvars->b + 0x3C4) != 0) {
                pvars->i[0x3A0/4] = 0;
                func_L01_004450F0(moby, 1, 0);
                func_L01_00409598(moby, moby->b + 0x10, moby->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                func_L01_00409598(pvars->mp[0x3EC/4], pvars->mp[0x3EC/4]->b + 0x10, pvars->mp[0x3EC/4]->b + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 2;
                pvars->mp[0x3EC/4]->uh[0x34/2] |= 4;
            }
        }
        break;
    case 7:
        pvars->mp[0x3EC/4]->b[0x20] = 0x10;
        break;
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x1B8/4] = 2.0f;
            pvars->f[0x1BC/4] = 2.0f;
        }
        if (pvars->f[0x3B0/4] < 1.0f) {
            pvars->f[0x3B0/4] += 0.018000001f;
            if (pvars->f[0x3B0/4] > 1.0f) {
                pvars->f[0x3B0/4] = 1.0f;
            }
            moby->f[0x2C/4] = moby->mp[0x24/4]->f[0x24/4] * pvars->f[0x3B0/4];
            pvars->mp[0x3EC/4]->f[0x2C/4] = pvars->mp[0x3EC/4]->mp[0x24/4]->f[0x24/4] * pvars->f[0x3B0/4];
        }
        if (pvars->mp[0x3F0/4] != 0) {
            pvars->mp[0x3F0/4]->i[0x98/4] = 0;
        }
        if ((func_L01_0045C2A0(moby, 1.0f, 5.0f, 11.0f) != 0) || (func_L01_004395E0(moby) > 20.0f)) {
            moby->f[0x48/4] = 1.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            func_L01_0045A9F0(moby);
            pvars->f[0x1BC/4] = 0.5f;
            pvars->f[0x1B8/4] = 0.2f;
            if (pvars->h[0x3BA/2] != 0) {
                func_L01_004450F0(moby, 9, 5);
                func_L05_0035AA68(moby, 4, 0, 8);
            } else {
                func_L01_004450F0(moby, 1, 0);
                func_L05_0035AA68(moby, 0, 0, 8);
            }
        } else if (pvars->mp[0x3EC/4] != 0) {
            pvars->mp[0x3EC/4]->f[0x48/4] = moby->f[0x48/4];
        }
        if (pvars->mp[0x3F0/4] != 0) {
            pvars->mp[0x3F0/4]->i[0x98/4] = pvars->mp[0x3F0/4]->mp[0x24/4]->i[0x10/4];
        }
        break;
    case 9:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
        }
        if (func_0038CF38(moby->b + 0x10, pvars->b + 0x360) > 0.5f) {
            func_L01_0045A748(moby, pvars->b + 0x360);
        } else {
            func_L01_0045A898(moby, pvars->b + 0x360, pvars->f[0x3B4/4]);
        }
        if (pvars->h[0x234/2] == 1) {
            func_L01_004450F0(moby, 0xA, 2);
        } else if (func_0038CF38(moby->b + 0x10, pvars->b + 0x360) <= pvars->f[0xA4/4]) {
            if (pvars->f[0xA0/4] < fabs_asm(func_0038DBA0(moby->f[0xF8/4], pvars->f[0x3B4/4]))) {
                func_L01_0045BD10(moby, pvars->f[0x3B4/4]);
            } else {
                func_L01_0045BD78(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                func_L01_004450F0(moby, 1, 0);
                func_L05_0035AA68(moby, 0, 0, 8);
            }
        }
        break;
    case 10:
        if (func_L01_004561B8(moby) != 0) {
            f32 a;
            moby->b[0xBE] &= 0xFE;
            if (pvars->h[0x3F4/2] != 0) {
                func_L01_0045BD78(moby, 0.012f, 0.052f, 0.020943953f, 0.17453294f);
            } else if (func_L05_00355B30(moby->b) != 0) {
                func_L01_0045BD78(moby, 0.012f, 0.15f, 0.0069813174f, 0.17453294f);
            } else {
                func_L01_0045BD78(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            }
            pvars->i[0x3E4/4] = 0;
            a = func_003824E0(5.0f, 10.0f) * 0.017453292f;
            if (func_00382468(2) != 0) {
                a = -a;
            }
            pvars->f[0x3E8/4] = a;
        }
        /* Movement mode chosen by func_L05_0035AEC8. */
        switch (pvars->u[0x3E0/4]) {
        case 0:
            {
                if (func_L01_004561B8(moby) != 0) {
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    func_L05_00355EE8((O_35EE8 *)moby);
                    func_L01_00459188(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    func_L01_00459188(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
                func_L01_00458F78(moby, pvars->b + 0x250, 0, 0);
                func_L01_0045A7A8(moby, pvars->b + 0x250, pvars->f[0x3E8/4]);
                if ((func_L05_0035AAC8(moby) != 0) && (moby->uh[0x96/2] >= 0x33)
                    && ((moby->uh[0x96/2] >= 0x65) || (func_00382468(0x32) == 0)) && (func_L05_00355C70(moby) != 0)) {
                    if (func_L05_0035ACD8(moby->b) != 0) {
                        func_L01_004450F0(moby, 0xB, -1);
                    }
                }
            }
            break;
        case 1:
            if (func_L01_004561B8(moby) != 0) {
                s16 s;
                pvars->mp[0x3EC/4]->b[0x20] = 4;
                s = pvars->h[0x3F4/2];
                pvars->h[0x3F4/2] = 0;
                func_L01_0045BD78(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
                func_L05_00355EE8((O_35EE8 *)moby);
                pvars->h[0x3F4/2] = s;
                if (pvars->h[0x3DA/2] == 0) {
                    func_L01_00459188(moby, pvars->mp[0x230/4], pvars->b + 0x250);
                }
            }
            if (pvars->h[0x3DA/2] != 0) {
                func_L01_0045D218(moby, pvars->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pvars->b + 0x250;
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    func_L01_00459188(moby, pvars->mp[0x230/4], r);
                }
                func_L01_00458F78(moby, r, 0, 0);
                func_L01_0045A7A8(moby, r, pvars->f[0x3E8/4]);
            }
            break;
        case 4:
            sp10.q = pvars->q[0x350/16];
            if (func_L05_00355D00(moby->b, &sp10) < 0.75f) {
                pvars->mp[0x3EC/4]->b[0x20] = 1;
                if ((func_L05_00355B30(moby->b) == 0) && (func_L05_00355C48(moby) == 0)) {
                    func_L01_004450F0(moby, 0xD, -1);
                } else {
                    func_L01_004450F0(moby, 0xB, -1);
                }
                if (func_L05_00355B30(moby->b) == 0) {
                    moby->i[0x48/4] = 0;
                }
                pvars->mp[0x3EC/4]->i[0x48/4] = 0;
                pvars->i[0x3DC/4] = 0;
            } else {
                s32 r;
                if (func_L01_004561B8(moby) != 0) {
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    func_L05_00355EE8((O_35EE8 *)moby);
                    if (pvars->h[0x3DA/2] == 0) {
                        sp20.q = pvars->q[0x350/16];
                        func_L01_004591B8(moby, &sp20, pvars->b + 0x250);
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = func_L01_0045D218_003560C8(moby, pvars->b + 0x350);
                } else {
                    func_L01_00458F78(moby, pvars->b + 0x250, 0, 0);
                    r = func_L01_0045A748(moby, pvars->b + 0x250);
                    if (func_L05_00355B30(moby->b) != 0) {
                        if (pvars->i[0x3E4/4] != 0) {
                            func_L05_00454940(moby, pvars->b + 0x220);
                        } else if (func_L01_0040E570(moby->b + 0x10, pvars->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp20, pvars->b + 0x220, pvars->b + 0x350);
                            func_L05_00454970(moby, &sp20);
                        } else {
                            func_L05_00454940(moby, pvars->b + 0x350);
                        }
                    }
                }
                if (r & 3) {
                    pvars->i[0xF0/4]++;
                }
                if (pvars->i[0xF0/4] > 0x32) {
                    pvars->q[0x350/16] = moby->q[1];
                }
            }
            break;
        case 3:
            {
                s32 r;
                if (func_L01_004561B8(moby) != 0) {
                    Path_60C8 *p;
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    func_L05_00355EE8((O_35EE8 *)moby);
                    p = D_L05_0021ED80[pvars->i[0x380/4]];
                    if (pvars->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = func_L05_00355D00(moby->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = func_L05_00355D00(moby->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            func_L01_0045C150(moby, D_L05_0021ED80[pvars->i[0x380/4]], 0, p->n - 1);
                        } else {
                            func_L01_0045C150(moby, D_L05_0021ED80[pvars->i[0x380/4]], p->n - 1, 0);
                        }
                        pvars->h[0x3F6/2] = 0;
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = func_L03_00449C30(moby, pvars->i[0x380/4]);
                } else {
                    r = func_L01_0045BDE8(moby, pvars->i[0x380/4]);
                }
                if (func_L05_00355B30(moby->b) != 0) {
                    u8 *pf = pvars->b + 0x70;
                    if (pvars->i[0x3E4/4] != 0) {
                        func_L05_00454940(moby, pvars->b + 0x220);
                    } else if (func_L01_0040E570(moby->b + 0x10, &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pvars->b + 0x220, &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        func_L05_00454970(moby, &sp10);
                    } else {
                        func_L05_00454940(moby, &D_L05_0021ED80[pvars->i[0x380/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pvars->i[0x3DC/4] = 0;
                    pvars->h[0x3F6/2] = 1;
                    if (func_L05_00355C70(moby) != 0) {
                        if ((func_L05_00355B30(moby->b) == 0) && (func_L05_00355C48(moby) == 0)) {
                            func_L01_004450F0(moby, 0xD, -1);
                        } else {
                            func_L01_004450F0(moby, 0xB, -1);
                        }
                    } else {
                        func_L01_004450F0(moby, 0xA, -1);
                    }
                }
            }
            break;
        case 2:
            {
                s32 r;
                if (func_L01_004561B8(moby) != 0) {
                    Path_60C8 *p;
                    pvars->mp[0x3EC/4]->b[0x20] = 4;
                    if ((pvars->i[0x3F8/4] != 0) && (func_L05_00355B30(moby->b) == 0) && (pvars->i[0x3FC/4] == 0)) {
                        func_L01_004450F0(moby, 0x11, -1);
                    } else {
                        func_L05_00355EE8((O_35EE8 *)moby);
                    }
                    p = D_L05_0021ED80[pvars->i[0x384/4]];
                    if (func_L05_00355B30(moby->b) != 0) {
                        func_L01_0045BD78(moby, 0.012f, pvars->f[0x3BC/4] * 0.020000001f, 0.0069813174f, 0.17453294f);
                    }
                    if (pvars->h[0x3F6/2] != 0) {
                        f32 d;
                        u8 c;
                        sp10.q = p->pt[0];
                        d = func_L05_00355D00(moby->b, &sp10);
                        sp20.q = *(u128_t *)((u8 *)p + p->n * 16);
                        {
                            s32 t = func_L05_00355D00(moby->b, &sp20) < d;
                            c = t;
                        }
                        if (c) {
                            func_L01_0045C150(moby, D_L05_0021ED80[pvars->i[0x384/4]], 0, p->n - 1);
                        } else {
                            func_L01_0045C150(moby, D_L05_0021ED80[pvars->i[0x384/4]], p->n - 1, 0);
                        }
                        pvars->h[0x3F6/2] = 0;
                    }
                }
                if (pvars->h[0x3DA/2] != 0) {
                    r = func_L03_00449C30(moby, pvars->i[0x384/4]);
                } else {
                    r = func_L01_0045BDE8(moby, pvars->i[0x384/4]);
                }
                if (func_L05_00355B30(moby->b) != 0) {
                    u8 *pf = pvars->b + 0x70;
                    if (pvars->i[0x3E4/4] != 0) {
                        func_L05_00454940(moby, pvars->b + 0x220);
                    } else if (func_L01_0040E570(moby->b + 0x10, &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]) < 25.0f) {
                        if (*(s16 *)(pf + 0xC8) > *(s16 *)(pf + 0xCA)) {
                            vec_sub_ab(&sp10, &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) - 1], &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else if (*(s16 *)(pf + 0xCA) > *(s16 *)(pf + 0xC8)) {
                            vec_sub_ab(&sp10, &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8) + 1], &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        } else {
                            vec_sub_ab(&sp10, pvars->b + 0x220, &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                        }
                        func_L05_00454970(moby, &sp10);
                    } else {
                        func_L05_00454940(moby, &D_L05_0021ED80[pvars->i[0x384/4]]->pt[*(s16 *)(pf + 0xC8)]);
                    }
                }
                if (r != 0) {
                    pvars->h[0x3F6/2] = 1;
                    pvars->i[0x384/4] = -1;
                    if (pvars->h[0x40C/2] != 0) {
                        pvars->h[0x3F4/2] = 0;
                    }
                    func_L05_0035AEC8(moby);
                    func_L01_004450F0(moby, 0xA, 2);
                    if ((pvars->i[0x3F8/4] != 0) && (pvars->i[0x3FC/4] == 0)) {
                        func_L01_004450F0(moby, 0x12, -1);
                    }
                }
            }
            break;
        case 5:
            if (func_L01_004561B8(moby) != 0) {
                pvars->mp[0x3EC/4]->b[0x20] = 4;
                func_L05_00355EE8((O_35EE8 *)moby);
                if (pvars->i[0x38C/4] != -1) {
                    if ((((Zones_60C8 *)D_L05_001DF7CC)->a[pvars->i[0x38C/4]].n != 0) && (pvars->h[0x3F6/2] != 0)) {
                        s32 k;
                        pvars->h[0x3F6/2] = 0;
                        *(u128_t *)(pvars->b + 0x350) = *(u128_t *)((u8 *)D_L05_001DFC80 + (**(s32 **)(D_L05_001DF7CC + pvars->i[0x38C/4] * 0x30 + 0x40) << 7) + 0x30);
                        for (k = 0; k < ((Zones_60C8 *)D_L05_001DF7CC)->a[pvars->i[0x38C/4]].n; k++) {
                            Spot_60C8 *s = &D_L05_001DFC80[(*(s32 **)(D_L05_001DF7CC + pvars->i[0x38C/4] * 0x30 + 0x40))[k]];
                            f32 d;
                            u8 c;
                            sp10.q = s->pos;
                            sp20.q = pvars->q[0x220/16];
                            d = func_L05_00355C98(moby, &sp10, &sp20);
                            sp30.q = pvars->q[0x350/16];
                            sp40.q = *(u128_t *)(pvars->b + 0x220);
                            {
                                s32 r = (func_L05_00355C98(moby, &sp30, &sp40) < d)
                                    || (sp50.q = pvars->q[0x350/16], func_L05_00355D00(moby->b, &sp50) < 2.0f);
                                c = r;
                            }
                            if (c) {
                                sp60.q = s->pos;
                                if (func_L05_00355D00(moby->b, &sp60) > 2.0f) {
                                    pvars->q[0x350/16] = s->pos;
                                }
                            }
                        }
                    }
                }
            }
            if (func_L05_00355B30(moby->b) != 0) {
                if (func_0038CF00(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
                    pvars->i[0x3DC/4] = 0;
                    pvars->h[0x3F6/2] = 1;
                    if (func_L05_00355C70(moby) != 0) {
                        func_L01_004450F0(moby, 0xB, -1);
                    } else {
                        func_L01_004450F0(moby, 0xA, -1);
                    }
                } else {
                    func_L01_0045A748(moby, pvars->b + 0x350);
                    if (func_L05_00355B30(moby->b) != 0) {
                        if (pvars->i[0x3E4/4] != 0) {
                            func_L05_00454940(moby, pvars->b + 0x220);
                        } else if (func_L01_0040E570(moby->b + 0x10, pvars->b + 0x350) < 25.0f) {
                            vec_sub_ab(&sp10, pvars->b + 0x220, pvars->b + 0x350);
                            func_L05_00454970(moby, &sp10);
                        } else {
                            func_L05_00454940(moby, pvars->b + 0x350);
                        }
                    }
                }
            } else if (func_0038CF38(moby->b + 0x10, pvars->b + 0x350) < 1.0f) {
                pvars->i[0x3DC/4] = 0;
                pvars->h[0x3F6/2] = 1;
                if (func_L05_00355C70(moby) != 0) {
                    if (func_L05_00355C48(moby) == 0) {
                        func_L01_004450F0(moby, 0xD, -1);
                    } else {
                        func_L01_004450F0(moby, 0xB, -1);
                    }
                } else {
                    func_L01_004450F0(moby, 0xA, -1);
                }
            } else if (pvars->h[0x3DA/2] != 0) {
                func_L01_0045D218(moby, pvars->b + 0x350);
            } else {
                func_L01_0045A748(moby, pvars->b + 0x350);
            }
            break;
        }
        if (pvars->i[0x394/4] != 0) {
            if ((pvars->mp[0x3EC/4]->b[0x60] & 2) && (pvars->i[0x3E4/4] == 0) && (func_L05_0035AAC8(moby) != 0)) {
                if ((func_L05_00355F60(moby->b) != 0) && (func_L05_00355C70(moby) != 0)) {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    func_L05_00355FB0(moby->b);
                    func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 4);
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pvars->i[0x3E4/4] = 1;
                    pvars->i[0x3DC/4] = 0;
                }
            } else if ((pvars->i[0x3E4/4] == 1) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 0);
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                    pvars->i[0x3E4/4] = 2;
                    func_L05_0035AD60(moby->b);
                }
            } else if ((pvars->i[0x3E4/4] == 2) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->mp[0x3EC/4]->b[0x20] = 3;
                    pvars->i[0x3DC/4]++;
                    if (pvars->i[0x3DC/4] >= 3) {
                        pvars->mp[0x3EC/4]->b[0x20] = 4;
                        pvars->i[0x3DC/4] = 0;
                        if (func_L05_00355B30(moby->b) != 0) {
                            func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 0xC);
                        } else if (pvars->h[0x3F4/2] != 0) {
                            func_003C3A10(pvars->mp[0x3EC/4], 5, 0, 0xC);
                        } else {
                            func_003C3A10(pvars->mp[0x3EC/4], 6, 0, 0xC);
                        }
                        pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
                        pvars->i[0x3E4/4] = 3;
                    } else {
                        func_L05_0035AD60(moby->b);
                    }
                }
            } else if ((pvars->i[0x3E4/4] == 3) && (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                {
                    pvars->i[0x3E4/4] = 0;
                    func_L05_00356018(moby->b);
                }
            }
        }
        if ((func_L05_00355B30(moby->b) == 0) && (func_L05_00355E58(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
            func_L01_004450F0(moby, 0x10, -1);
        }
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            if (func_L05_00355B30(moby->b) != 0) {
                func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 0x11);
            } else if ((pvars->mp[0x3EC/4]->b[0x42] != 8) && (pvars->mp[0x3EC/4]->b[0x42] != 0xC)
                       && (func_L05_00355BD8(moby, pvars->b + 0x220) == 0)) {
                if (func_L05_00355AE8(moby) != 0) {
                    func_L05_0035AA68(moby, 0xE, 0, 8);
                } else if (func_L05_00355C48(moby) != 0) {
                    func_L05_0035AA68(moby, 0xB, 0, 8);
                } else {
                    func_L01_004450F0(moby, 0xD, -1);
                    break;
                }
            } else {
                if (((func_L05_00355D60(moby, pvars->mp[0x230/4]) < 8.0f) || (func_00382468(2) != 0)) && (func_L05_00355C48(moby) != 0)) {
                    if (func_L05_00355AE8(moby) == 0) {
                        func_L05_0035AA68(moby, 0xB, 0, 8);
                    } else {
                        if ((pvars->mp[0x3EC/4]->b[0x42] != 8) && (pvars->mp[0x3EC/4]->b[0x42] != 0xC)) {
                            func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                        } else {
                            func_003C3A10(pvars->mp[0x3EC/4], 0xC, 0, 8);
                        }
                        func_003C3A10(moby, 0xC, 0, 8);
                    }
                } else if (func_L05_00355AE8(moby) != 0) {
                    func_L05_0035AA68(moby, 0xE, 0, 8);
                } else {
                    u8 c = pvars->mp[0x3EC/4]->b[0x42];
                    if (c != 8) {
                        func_L05_0035AA68(moby, 7, 0, 8);
                    } else {
                        func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 8);
                        if (moby->b[0x42] != c) {
                            func_003C3A10(moby, 7, 0, 8);
                        } else {
                            func_003C3A10(moby, 8, 0, 8);
                        }
                    }
                }
            }
        }
        if (func_L05_00355B30(moby->b) != 0) {
            func_L05_00454940(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 2;
        }
        if (func_L05_00355B80(moby) != 0) {
            sp10.q = pvars->q[0x220/16];
            func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            func_L01_003EBED0(moby);
            pvars->mp[0x3EC/4]->b[0x20] = 1;
        }
        if (func_L05_00355B30(moby->b) != 0) {
            anim_done = pvars->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            anim_done = moby->b[0x60] & 2;
        }
        if (anim_done != 0) {
            if (func_L05_00355AE8(moby) != 0) {
                func_L05_0035AA68(moby, 0xC, 0, 0);
            } else {
                func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 0);
                if (func_L05_00355B30(moby->b) == 0) {
                    func_003C3A10(moby, 8, 0, 0);
                }
            }
            func_L01_004450F0(moby, 0xC, -1);
        }
        break;
    case 12:
        {
            pvars->mp[0x3EC/4]->b[0x20] = 3;
            pvars->i[0x3DC/4] = 0;
            if (func_L05_00355B30(moby->b) != 0) {
                func_L05_00454940(moby, pvars->b + 0x220);
            }
            if (func_L05_00355BD8(moby, pvars->b + 0x220) == 0) {
                sp10.q = pvars->q[0x220/16];
                func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
            } else {
                func_L01_003EBED0(moby);
            }
            if ((func_L05_00355B30(moby->b) == 0) && (func_L05_00355E58(moby->b, (Vec4 *)(pvars->b + 0x220)) != 0)) {
                func_L01_004450F0(moby, 0x10, -1);
                break;
            }
            if ((moby->uh[0x96/2] >= 0x3F) && (func_L05_00355F60(moby->b) != 0)) {
                func_L01_004450F0(moby, 0xE, -1);
                func_L05_00355FB0(moby->b);
                break;
            }
            if ((moby->uh[0x96/2] < 0xFB) && (func_L05_0035AAC8(moby) != 0)) {
                break;
            }
            if (pvars->i[0x3E0/4] == 4) {
                sp10.q = pvars->q[0x350/16];
                if (0.75f < func_L05_00355D00(moby->b, &sp10)) {
                    func_L01_004450F0(moby, 0xA, -1);
                } else {
                    func_L01_004450F0(moby, 0xB, -1);
                }
            } else {
                func_L01_004450F0(moby, 0xA, -1);
            }
            pvars->h[0x3D8/2] = 0;
            func_L05_00356018(moby->b);
        }
        break;
    case 13:
        if (func_L01_004561B8(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            if (func_L05_00355AE8(moby) == 0) {
                pvars->i[0x3E4/4] = 0;
                func_003C3A10(moby, 0xB, 0, 8);
                func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            } else {
                pvars->i[0x3E4/4] = 1;
                func_003C3A10(moby, 0xC, 0, 8);
                func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            }
        }
        if ((func_L05_00355B80(moby) != 0) || (func_L05_00355BD8(moby, pvars->b + 0x220) == 0)) {
            sp10.q = pvars->q[0x220/16];
            func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
        } else {
            func_L01_003EBED0(moby);
        }
        if ((pvars->i[0x3E4/4] == 0) && (moby->b[0x60] & 2)) {
            pvars->i[0x3E4/4] = 1;
            func_003C3A10(moby, 0xC, 0, 8);
            func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
        } else if ((pvars->i[0x3E4/4] == 1) && (moby->uh[0x96/2] >= 0x65)) {
            if ((pvars->b[0x5F] != 0) || ((moby->b[0xBC] == 0) && (func_L05_0035ACD8(moby->b) != 0))) {
                func_L05_00355FB0(moby->b);
                if ((func_L05_00355C48(moby) != 0)
                    && ((func_0038CF38(moby->b + 0x10, pvars->mp[0x230/4]->b + 0x10) < 8.0f) || (func_00382468(3) == 0))) {
                    func_003C3A10(moby, 0xC, 0, 8);
                    func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                } else {
                    func_003C3A10(moby, 0xE, 0, 8);
                    func_003C3A10(pvars->mp[0x3EC/4], 7, 0, 8);
                    pvars->i[0x3E4/4] = 3;
                }
            }
        } else if ((pvars->i[0x3E4/4] == 2) && (moby->b[0x60] & 2)) {
            {
                func_L05_0035AA68(moby, 8, 0, 8);
                pvars->i[0x3E4/4] = 3;
                moby->f[0x48/4] = 1.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 1.0f;
            }
        } else if (pvars->i[0x3E4/4] == 3) {
            if ((moby->b[0x60] & 2) || (pvars->mp[0x3EC/4]->b[0x60] & 2)) {
                if (func_L05_00355AE8(moby) != 0) {
                    func_L05_0035AA68(moby, 0xC, 0, 0);
                } else {
                    func_L05_0035AA68(moby, 8, 0, 8);
                }
                func_L01_004450F0(moby, 0xC, -1);
            }
        }
        break;
    case 14:
        if (func_L01_004561B8(moby) != 0) {
            pvars->i[0x3DC/4]++;
            func_L05_0035AD60(moby->b);
            if (func_L05_00355B30(moby->b) == 0) {
                if (func_L05_00355AE8(moby) != 0) {
                    if (moby->b[0x43] != 0xD) {
                        func_003C3A10(moby, 0xD, 0, 0);
                    }
                } else if (moby->b[0x43] != 9) {
                    func_003C3A10(moby, 9, 0, 0);
                }
            }
            pvars->mp[0x3EC/4]->f[0x48/4] = 12.0f;
            moby->f[0x48/4] = 12.0f;
            if (pvars->i[0x3DC/4] == 5) {
                func_003C3A10(pvars->mp[0x3EC/4], 9, 0, 0);
                pvars->mp[0x3EC/4]->f[0x48/4] = moby->f[0x48/4] = 1.0f;
            }
        }
        if (func_L05_00355B30(moby->b) != 0) {
            func_L05_00454940(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else {
            func_L01_003EBED0(moby);
        }
        if (func_L05_00355B30(moby->b) != 0) {
            anim_done = pvars->mp[0x3EC/4]->b[0x60] & 2;
        } else {
            anim_done = moby->b[0x60] & 2;
        }
        if (anim_done != 0) {
            if (pvars->i[0x3DC/4] < 5) {
                func_L01_004450F0(moby, 0xE, -1);
                break;
            }
            func_L05_00356018(moby->b);
            pvars->i[0x3DC/4] = 0;
            pvars->h[0x3D8/2] = 0;
            if (pvars->i[0x3E0/4] == 4) {
                if (func_L05_00355B30(moby->b) != 0) {
                    func_L01_004450F0(moby, 0xC, -1);
                    func_003C3A10(pvars->mp[0x3EC/4], 8, 0, 2);
                } else if (func_L05_00355AE8(moby) != 0) {
                    func_L01_004450F0(moby, 0xC, -1);
                    func_L05_0035AA68(moby, 0xC, 0, 2);
                    break;
                } else {
                    func_L05_0035AA68(moby, 8, 0, 2);
                    if (func_L05_00355C48(moby) == 0) {
                        func_L01_004450F0(moby, 0xD, -1);
                    } else {
                        func_L01_004450F0(moby, 0xC, -1);
                    }
                    break;
                }
            } else if (func_L05_00355B30(moby->b) != 0) {
                func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 0x11);
            } else if (func_L05_00355AE8(moby) != 0) {
                func_L05_0035AA68(moby, 0xE, 0, 0);
            } else {
                func_L05_0035AA68(moby, 0xA, 0, 0);
            }
            func_L01_004450F0(moby, 0xF, -1);
        }
        break;
    case 15:
        if (func_L05_00355B30(moby->b) != 0) {
            func_L05_00454940(moby, pvars->b + 0x220);
            pvars->mp[0x3EC/4]->b[0x20] = 0;
        } else if (func_L05_00355B80(moby) != 0) {
            sp10.q = pvars->q[0x220/16];
            func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
        } else {
            func_L01_003EBED0(moby);
        }
        if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
            func_L01_004450F0(moby, 0xA, 2);
            if (func_L05_00355B30(moby->b) == 0) {
                moby->i[0x48/4] = 0;
            }
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    case 16:
        if (func_L01_004561B8(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 0;
            func_L01_0045BD78(moby, 0.012f, 0.15f, 0.020943953f, 0.17453294f);
            func_L01_00459188(moby, pvars->mp[0x230/4], pvars->b + 0x250);
            pvars->i[0x3E4/4] = 2;
            if ((moby->b[0x42] != 0xF) && (moby->b[0x43] != 0xF)) {
                func_L05_0035AA68(moby, 0xF, 0, 2);
            }
            moby->f[0x48/4] = 2.0f;
            pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
        }
        if (pvars->i[0x3E4/4] == 0) {
            sp10.q = pvars->q[0x220/16];
            func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
            if (moby->b[0x60] & 2) {
                sp10.q = pvars->q[0x220/16];
                if (func_L05_00355D00(moby->b, &sp10) <= 2.5f) {
                    pvars->i[0x3E4/4] = 2;
                    func_L05_0035AA68(moby, 0xF, 0, 0);
                    moby->f[0x48/4] = 2.0f;
                    pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
                } else {
                    pvars->i[0x3E4/4] = 1;
                    func_L05_0035AA68(moby, 6, 0, 0);
                }
            }
        } else if (pvars->i[0x3E4/4] == 1) {
            if (pvars->h[0x3DA/2] != 0) {
                func_L01_0045D218(moby, pvars->mp[0x230/4]->b + 0x10);
            } else {
                u8 *r = pvars->b + 0x250;
                if (pvars->mp[0x230/4] != pvars->mp[0x2A0/4]) {
                    func_L01_00459188(moby, pvars->mp[0x230/4], r);
                }
                func_L01_00458F78(moby, r, 0, 0);
                func_L01_0045A748(moby, r);
            }
            sp10.q = pvars->q[0x220/16];
            if (func_L05_00355D00(moby->b, &sp10) <= 2.5f) {
                pvars->i[0x3E4/4] = 2;
                func_L05_0035AA68(moby, 0xF, 0, 0);
                moby->f[0x48/4] = 2.0f;
                pvars->mp[0x3EC/4]->f[0x48/4] = 2.0f;
            }
        } else if (pvars->i[0x3E4/4] == 2) {
            f32 a = func_L01_004395E0(moby);
            sp10.q = pvars->q[0x220/16];
            func_L05_00355DD8_003560C8(moby->b, (vu0_v4 *)&sp10);
            if ((a > 15.0f) && (a < 20.0f)) {
                func_003C2F58((s32)pvars->mp[0x3EC/4], 0, &sp20);
                func_003C2F58((s32)pvars->mp[0x3EC/4], 1, &sp10);
                vec_add_ab(&sp30, &sp10, &sp20);
                func_0038CE20(&sp30, &sp30, 0.5f);
                func_L01_00446780(moby, 1.3f, &sp30, (pvars->b[0x5F] != 0) ? 0x10001 : 1, (f32)pvars->b[0x45], 1.5f, 0, 1, 0);
            }
            if (pvars->mp[0x3EC/4]->b[0x60] & 2) {
                if (moby->b[0x94] == 0xE) {
                    moby->b[0x94] = 0xF;
                } else if (moby->b[0x94] == 0xC) {
                    moby->b[0x94] = 0xB;
                }
                func_L01_004450F0(moby, moby->b[0x94], -1);
            }
        }
        break;
    case 17:
        if (func_L01_004561B8(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            func_003C3A10(moby, 0x12, 0, 8);
            func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] |= 0x414;
        }
        func_L01_003EBED0(moby);
        if (moby->b[0x60] & 2) {
            func_003C3A10(moby, 0x13, 0, 8);
            func_L01_004450F0(moby, moby->b[0x94], -1);
        }
        break;
    case 18:
        if (func_L01_004561B8(moby) != 0) {
            pvars->mp[0x3EC/4]->b[0x20] = 4;
            func_003C3A10(pvars->mp[0x3EC/4], 2, 0, 8);
            pvars->i[0xA8/4] &= ~0x414;
        }
        func_L01_0045A9F0(moby);
        if ((moby->b[0x42] != 0x14) && (moby->b[0x43] != 0x14)) {
            if ((moby->f[0x18/4] - pvars->f[0x100/4]) < 0.05f) {
                func_003C3A10(moby, 0x14, 0, 8);
            }
        } else if (moby->b[0x60] & 2) {
            func_L01_004450F0(moby, moby->b[0x94], -1);
            moby->i[0x48/4] = 0;
            pvars->mp[0x3EC/4]->i[0x48/4] = 0;
        }
        break;
    }
    if ((func_L05_00355B30(moby->b) != 0) && (pvars != 0) && (pvars->mp[0x3EC/4] != 0)) {
        pvars->mp[0x3EC/4]->b[0x20] &= 0xFE;
    }
    func_L05_00358FF8(moby);
    func_L05_0035A880(moby->b);
}
/* localdecomp:end func_L05_003560C8 */

/* localdecomp:start func_L05_00358FF8 */
typedef struct {
    vu0_v4 v00, v10, v20, v30, v40, v50, v60, v70;
} C_00358FF8;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 flags;
    u8 p21[0x9F];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} Q_00358FF8;

typedef struct {
    u8 p0;
    u8 b1;
    u8 p2[0xE];
    vu0_v4 v10;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[0xC];
    f32 f3C;
} R_00358FF8;

typedef struct {
    u8 p0[0x220];
    vu0_v4 v220;
    u8 p230[0x1BC];
    Q_00358FF8 *q;
    u8 p3F0[0x18];
    s16 h408;
    s16 h40A;
    u8 p40C[4];
    R_00358FF8 r;
} P_00358FF8;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[0xC];
    f32 f2C;
    u8 p30[4];
    u16 h34;
    u8 p36[0x32];
    P_00358FF8 *p;
    u8 p6C[0x54];
    vu0_v4 vC0;
    vu0_v4 vD0;
    vu0_v4 vE0;
    vu0_v4 vF0;
} M_00358FF8;

extern f32 D_L05_001DD60C;
extern f32 D_L05_001DD610;
extern f32 D_L05_001DD614;
extern f32 D_L05_001DD618;
extern f32 D_L05_001DD61C;
extern f32 D_L05_001DD620;
extern f32 D_L05_001DD624;
__asm__(".extern D_L05_001DD60C, 4");
__asm__(".extern D_L05_001DD610, 4");
__asm__(".extern D_L05_001DD614, 4");
__asm__(".extern D_L05_001DD618, 4");
__asm__(".extern D_L05_001DD61C, 4");
__asm__(".extern D_L05_001DD620, 4");
__asm__(".extern D_L05_001DD624, 4");

extern void func_0038D308(void *, void *);
extern void func_003CA4A0(void *, s32, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D570(void *, void *);
extern void func_0038D640(void *, void *, void *);
extern f32 func_L01_0040E4C0(void *);
extern s32 func_L02_003E6F38(f32, f32, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_L05_00355B80(void *);
extern s32 func_L05_00355AE8(void *);
extern void func_L01_0040EE50(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0043A430(void *, s32, void *);
extern f32 func_L01_00448728(f32 *, f32, f32 *, f32, f32, f32, s32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);

/* Puts the Soldier Bot's torso on a joint of its legs with damped following, turns it towards
   the target or straight ahead within limits, and pitches the aiming joint layer. */
void func_L05_00358FF8(M_00358FF8 *moby) {
    P_00358FF8 *pvars;
    Q_00358FF8 *torso;
    R_00358FF8 *aim_layer;
    s16 *yaw_state;
    C_00358FF8 joint_matrix;
    vu0_v4 up, forward, vA0, vB0, vC0, vD0, vE0;
    s32 loc;
    f32 fa, fb;
    f32 f20, f21, f22, f23, len, dot, lenA, lenB;
    vu0_v4 *pc;

    pvars = moby->p;
    torso = pvars->q;
    yaw_state = &pvars->h40A;
    if (!(moby->h34 & 0x100)) {
        func_0038D308(&moby->vC0, &moby->vF0);
    }
    if (torso->flags & 8) {
        qzero(&torso->vF0);
        torso->flags &= 0xFC;
        pvars->h40A = 0;
        pvars->h408 = 0;
    }
    loc = 0;
    func_003CA4A0(moby, 1, &loc, &joint_matrix);
    func_0038CE20(&joint_matrix.v30, &joint_matrix.v30, moby->f2C * 0.0009765625f);
    func_0038D570(&joint_matrix.v40, &moby->vC0);
    joint_matrix.v70 = moby->pos;
    func_0038D640(&joint_matrix, &joint_matrix.v40, &joint_matrix);
    torso->pos = joint_matrix.v30;
    if (torso->flags & 0x10) {
        return;
    }
    if (torso->flags & 4) {
        up = joint_matrix.v20;
        if (pvars->h408 != 1) {
            vA0 = torso->vE0;
            vec_sub_ab(&vB0, &up, &vA0);
            lenA = func_L01_0040E4C0(&vB0);
            f20 = (((D_L05_001DD624 * 5.0f + 2.0f) / 6.0f) * ((D_L05_001DD624 * 5.0f + 2.0f) / 6.0f));
            if (func_L02_003E6F38(0.0f, lenA, f20)) {
                pvars->h408 = 1;
            } else {
                pvars->h408 = 0;
                func_0038CE20(&vB0, &vB0, sqrt_asm(f20 / lenA));
                vec_add_ab(&up, &vB0, &vA0);
                func_0038CF68(&up, &up, 1.0f);
            }
        }
    } else {
        up = joint_matrix.v60;
        if (pvars->h408 != 2) {
            vA0 = torso->vE0;
            vec_sub_ab(&vB0, &up, &vA0);
            lenB = func_L01_0040E4C0(&vB0);
            f20 = (((D_L05_001DD624 * 5.0f + 2.0f) / 6.0f) * ((D_L05_001DD624 * 5.0f + 2.0f) / 6.0f));
            if (func_L02_003E6F38(0.0f, lenB, f20)) {
                pvars->h408 = 2;
            } else {
                pvars->h408 = 0;
                func_0038CE20(&vB0, &vB0, sqrt_asm(f20 / lenB));
                vec_add_ab(&up, &vB0, &vA0);
                func_0038CF68(&up, &up, 1.0f);
            }
        }
    }
    *(vu0_q *)&torso->vE0 = *(vu0_q *)&up;
    f21 = (((D_L05_001DD61C * 5.0f + 2.0f) / 6.0f) * ((D_L05_001DD61C * 5.0f + 2.0f) / 6.0f));
    if (func_L05_00355B80(torso)) {
        f21 = f21 * 4.0f;
    }
    if (torso->flags & 1) {
        vec_sub_ba(&forward, &pvars->v220, &torso->pos);
        f23 = 0.0f;
        dot = func_0038CE68(&up, &forward);
        func_0038CE20(&vA0, &up, dot);
        vec_sub_ba(&forward, &forward, &vA0);
        vB0 = joint_matrix.v40;
        dot = func_0038CE68(&up, &vB0);
        func_0038CE20(&vA0, &up, dot);
        vec_sub_ab(&vB0, &vB0, &vA0);
        f20 = func_0038CE68(&vB0, &forward);
        if (f20 < f23) {
            dot = func_L01_0040E4C0(&vB0);
            func_0038CE20(&vA0, &vB0, f20 / dot);
            vec_sub_ab(&forward, &forward, &vA0);
        }
        f22 = 1.0f;
        func_0038CF68(&forward, &forward, f22);
        vC0 = torso->vC0;
        dot = func_0038CE68(&forward, &vC0);
        if (dot < 0.96f) {
            *yaw_state = 0;
        }
        if (*yaw_state != 2) {
            dot = func_0038CE68(&up, &vC0);
            func_0038CE20(&vA0, &up, dot);
            vec_sub_ba(&vC0, &vC0, &vA0);
            func_0038CF68(&vC0, &vC0, f22);
            vec_sub_ab(&vD0, &forward, &vC0);
            f20 = func_L01_0040E4C0(&vD0);
            if (func_L02_003E6F38(f23, f20, f21)) {
                *yaw_state = 2;
            } else {
                *yaw_state = 0;
                func_0038CE20(&vD0, &vD0, sqrt_asm(f21 / f20));
                vec_add_ab(&forward, &vD0, &vC0);
                func_0038CF68(&forward, &forward, f22);
            }
        }
    } else {
        if (torso->flags & 4) {
            forward = joint_matrix.v00;
        } else {
            forward = joint_matrix.v40;
        }
        f22 = 1.0f;
        dot = func_0038CE68(&up, &forward);
        func_0038CE20(&vA0, &up, dot);
        vec_sub_ab(&forward, &forward, &vA0);
        func_0038CF68(&forward, &forward, f22);
        if (*yaw_state != 1) {
            vB0 = torso->vC0;
            dot = func_0038CE68(&up, &vB0);
            func_0038CE20(&vA0, &up, dot);
            vec_sub_ba(&vB0, &vB0, &vA0);
            func_0038CF68(&vB0, &vB0, f22);
            vec_sub_ab(&vC0, &forward, &vB0);
            len = func_L01_0040E4C0(&vC0);
            f20 = (((D_L05_001DD620 * 5.0f + 2.0f) / 6.0f) * ((D_L05_001DD620 * 5.0f + 2.0f) / 6.0f));
            if (func_L02_003E6F38(0.0f, len, f20)) {
                *yaw_state = 1;
            } else {
                *yaw_state = 0;
                func_0038CE20(&vC0, &vC0, sqrt_asm(f20 / len));
                vec_add_ab(&forward, &vC0, &vB0);
                func_0038CF68(&forward, &forward, f22);
            }
        }
    }
    torso->vC0 = forward;
    pc = &torso->vC0;
    func_0038CE90(&torso->vD0, &forward, &up);
    aim_layer = &pvars->r;
    f21 = 0.0f;
    if (torso->flags & 2) {
        func_L01_0040EE50(&vA0, pc);
        f20 = D_L05_001DD60C;
        if (func_L05_00355AE8(moby)) {
            f20 = D_L05_001DD610;
        }
        func_0038CE20(&vD0, &moby->vE0, f20);
        vec_add_ba(&vE0, &vD0, &moby->pos);
        vec_sub_ba(&vD0, &pvars->v220, &vE0);
        func_0038CF68(&vD0, &vD0, 1.0f);
        func_0038D000(&vD0, &vD0, &vA0);
        if (vD0.x < D_L05_001DD618) {
            if (vD0.z < 0.0f) {
                f21 = -D_L05_001DD614;
            } else {
                f21 = D_L05_001DD614;
            }
        } else {
            f21 = func_0038D160(vD0.x, vD0.z);
        }
        f21 = f21 * 0.5f;
    }
    if (aim_layer->b1 == 0) {
        func_L01_0043A430(torso, 5, aim_layer);
    }
    fa = aim_layer->f2C;
    fb = aim_layer->f3C;
    func_L01_00448728(&fa, f21, &fb, 0.369333357f, 0.693333387f, 0.0f, 0);
    aim_layer->f2C = fa;
    aim_layer->f3C = fb;
    loc = 5;
    func_003CA4A0(torso, 1, &loc, &joint_matrix);
    func_L01_0040EE50(&vA0, &joint_matrix);
    aim_layer->v10 = vB0;
    func_0038CE20(&aim_layer->v10, &aim_layer->v10, func_0038D0B0(fa));
    aim_layer->v10.w = func_0038D098(fa);
}
/* localdecomp:end func_L05_00358FF8 */

/* localdecomp:start func_L05_00359878 */
typedef struct {
    u8 p0[0x20];
    u8 b20;
    u8 p21[0x30 - 0x21];
    unsigned long q30;
    u8 p38[0x43 - 0x38];
    u8 b43;
    u8 p44[0x62 - 0x44];
    u8 b62;
    u8 p63[0x68 - 0x63];
    void *p68;
    u8 p6C[0x94 - 0x6C];
    u8 b94;
    u8 b95;
    u8 p96[2];
    s32 w98;
    u8 p9C[0xA8 - 0x9C];
    u8 bA8;
} M_359878;

typedef struct {
    u8 p0[0x30];
    f32 f30;
    u8 p34[0x3E - 0x34];
    u8 b3E;
    u8 p3F[0x5E - 0x3F];
    u8 b5E;
    u8 b5F;
    u8 b60;
    u8 p61[0x160 - 0x61];
    u8 x160[0x370 - 0x160];
    s32 w370;
    f32 f374;
    s32 w378;
    f32 f37C;
    u8 p380[0x3D8 - 0x380];
    s16 h3D8;
    s16 h3DA;
    u8 p3DC[0x3EC - 0x3DC];
    M_359878 *x3EC;
    u8 p3F0[0x3FC - 0x3F0];
    s32 w3FC;
} C_359878;

extern s32 D_001D545C;
extern s32 func_L05_00359C78(u8 *);
extern void func_L05_0035A568(u8 *, s32);
extern void func_L05_0035A980(u8 *);
extern void func_L05_00356018(u8 *);
extern void func_003C2880(u8 *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C6FB0(void *, s32 *, s32 *, s32 *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);

/* Common part of the Soldier Bot update: first-frame setup, death, hit reactions, group
   alerting, infection, team listing and target search. Returns 1 when the caller should do
   nothing more this frame. */
s32 func_L05_00359878(u8 *moby_bytes) {
    M_359878 *moby = (M_359878 *)moby_bytes;
    C_359878 *pvars = (C_359878 *)moby->p68;
    s32 color[3];
    s32 reaction;
    s32 flying;
    u8 previous_state;
    f32 old_health;

    if (moby->b20 == 0 && func_L05_00359C78(moby_bytes) != 0) {
        return 1;
    }
    if (D_001D545C == 0xE) {
        moby->b62 = 0;
        if (pvars->x3EC != 0) {
            pvars->x3EC->b62 = 0;
        }
    }
    if (pvars->b60 != 0 || pvars->b5E != 0 || pvars->b3E == 2) {
        func_L05_0035A568(moby_bytes, 0);
        func_003C2880(moby_bytes);
        return 1;
    }
    flying = func_L05_00355B30(moby_bytes);
    old_health = pvars->f30;
    previous_state = moby->b94;
    reaction = func_L01_00452FB0(moby, pvars->x160, 0, 0, pvars->h3DA);
    if (old_health != pvars->f30) {
        func_L05_0035A980(moby_bytes);
    }
    if (reaction != 0) {
        if (reaction != 1) {
            if (moby->b94 == 2 || moby->b94 == 0x10 || moby->b94 == 0x11 || moby->b94 == 0x12) {
                moby->b94 = previous_state;
            }
            if (moby->b94 == 0xE) {
                moby->b94 = 0xF;
            } else if (moby->b94 == 0xC) {
                moby->b94 = 0xB;
            }
            if (moby->b43 < 0x12) {
                func_003C3A10(pvars->x3EC, moby->b43, 0, 2);
            }
            if (flying != 0 || pvars->w3FC != 0) {
                func_003C3A10(moby, 0x13, 0, 0);
            }
        }
    }
    moby->bA8 = 0xFF;
    if (pvars->x3EC != 0) {
        func_003C6FB0(moby, &color[0], &color[1], &color[2]);
        func_L01_0043B9E8(pvars->x3EC, color[0], color[1], color[2]);
    }
    func_L01_00452860(moby, &pvars->f30, 0);
    if (pvars->b5F != 0) {
        func_L05_00356018(moby_bytes);
        if ((moby->q30 & 0x104100000000UL) != 0x4100000000UL || moby->w98 != 0) {
            if (pvars->f30 > 0.0f) {
                func_L01_00456BD0(moby, 5);
            }
        }
        if (moby->b95 == 0) {
            func_L01_00456C98(moby, pvars->w370, pvars->f374, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
            return 0;
        } else {
            func_L01_00456C98(moby, pvars->w378, pvars->f37C, 0, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
        return 0;
    }
    if ((moby->q30 & 0x104100000000UL) != 0x4100000000UL || moby->w98 != 0) {
        if (pvars->f30 > 0.0f) {
            func_L01_00456BD0(moby, 3);
        }
    }
    if (pvars->h3D8 != 0) {
        func_L01_00456C98(moby, -1, 255.0f, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else if (moby->b95 == 0) {
        func_L01_00456C98(moby, pvars->w370, pvars->f374, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    } else {
        func_L01_00456C98(moby, pvars->w378, pvars->f37C, 0, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
    }
    return 0;
}
/* localdecomp:end func_L05_00359878 */

/* localdecomp:start func_L05_00359C78 */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) V4_359C78;
typedef int Pair_359C78 __attribute__((mode(DI)));
typedef struct Moby_359C78 Moby_359C78;
typedef struct State_359C78 State_359C78;
typedef struct { char pad[0x24]; float scale; } Model_359C78;
struct State_359C78 {
 char pad0[48];
 float f30;
 short f34;
 char pad36[3];
 unsigned char f39;
 char pad3A[4];
 unsigned char f3E;
 unsigned char f3F;
 float f40;
 char pad44[20];
 unsigned char f58;
 char pad59[1];
 unsigned char f5A;
 char pad5B[21];
 float f70;
 float f74;
 float f78;
 float f7C;
 float f80;
 char pad84[24];
 float f9C;
 float fA0;
 char padA4[4];
 int fA8;
 int fAC;
 char padB0[192];
 unsigned char f170;
 unsigned char f171;
 unsigned char f172;
 char pad173[9];
 float f17C;
 float f180;
 float f184;
 float f188;
 float f18C;
 float f190;
 float f194;
 short f198;
 char pad19A[2];
 float f19C;
 char pad1A0[8];
 unsigned char f1A8;
 unsigned char f1A9;
 char pad1AA[14];
 float f1B8;
 float f1BC;
 char pad1C0[12];
 unsigned char f1CC;
 unsigned char f1CD;
 unsigned char f1CE;
 unsigned char f1CF;
 char pad1D0[7];
 unsigned char f1D7;
 unsigned char f1D8;
 unsigned char f1D9;
 char pad1DA[1];
 unsigned char f1DB;
 int f1DC;
 char pad1E0[96];
 Moby_359C78 * f240;
 char pad244[284];
 V4_359C78 f360;
 char pad370[24];
 int f388;
 int f38C;
 char pad390[4];
 int f394;
 char pad398[4];
 int f39C;
 int f3A0;
 int f3A4;
 int f3A8;
 int f3AC;
 char pad3B0[4];
 float f3B4;
 short f3B8;
 char pad3BA[6];
 int f3C0;
 char pad3C4[4];
 int f3C8;
 char pad3CC[14];
 short f3DA;
 char pad3DC[16];
 Moby_359C78 * f3EC;
 char pad3F0[6];
 short f3F6;
 char pad3F8[4];
 int f3FC;
 char pad400[4];
 int f404;
 char pad408[6];
 short f40E;
};
struct Moby_359C78 {
 char pad0[0x10]; V4_359C78 position;
 char pad20[4]; Model_359C78 *model;
 char pad28[4]; float scale;
 unsigned char type,active; unsigned short classid,flags;
 char pad36[2]; Pair_359C78 packed;
 char pad40[0x28]; State_359C78 *state;
 char pad6c[0x10]; short anim;
 char pad7e[0x1a]; int update;
 char pad9c[0x1c]; Moby_359C78 *parent;
 char padbc[0x34]; V4_359C78 rotation;
};
extern Moby_359C78 *func_003C24B0(int,int);
extern void func_003C7C38(void*);
extern void func_0038D308(void*,void*);
/* Hides the Soldier Bot and its torso: no collision, not drawn, sounds stopped, and two more
   flags set on the torso. */
static inline void show_359C78(Moby_359C78 *moby, State_359C78 *pvars) {
 moby->update=0;
 moby->flags=(moby->flags|0x41)&0xefff;
 func_L01_004AA7E8((Mo_60C8 *)moby,1);
 pvars->f3EC->flags|=0x41;
 pvars->f3EC->flags&=0xefff;
 pvars->f3EC->update=0;
 func_L01_004AA7E8((Mo_60C8 *)pvars->f3EC,1);
 pvars->f3EC->flags|=2;
 pvars->f3EC->flags|=4;
}
/* First-frame setup of the Soldier Bot: fills its pvars, spawns and attaches the torso moby
   (class 0x1610) and picks the starting state from the pvars. Returns 1 if no torso could be
   spawned and the bot was removed. */
s32 func_L05_00359C78(u8 *moby_bytes) {
 Moby_359C78 *moby=(Moby_359C78 *)moby_bytes;
 State_359C78 *pvars=moby->state;
 Moby_359C78 *torso;
 pvars->f1A8=3;
 pvars->f3C0=(pvars->f3C0*5+2)/6;
 pvars->f170=6;
 pvars->f171=16;
 pvars->f172=17;
 pvars->f190=0.6875f;
 pvars->f194=0.9375f;
 pvars->f17C=0.30000001192092896f;
 pvars->f180=0.020000001415610313f;
 pvars->f184=0.006000000052154064f;
 pvars->f188=0.026000000536441803f;
 pvars->f18C=0.000800000037997961f;
 pvars->f19C=0.150000006f;
 pvars->f1CC=6;
 pvars->f1CD=12;
 pvars->fAC=pvars->f404;
 pvars->f1DB=27;
 pvars->f1CE=6;
 pvars->f1CF=12;
 pvars->f1BC=0.5f;
 pvars->f1B8=0.200000003f;
 pvars->f1DC=pvars->f404;
 pvars->f70=0.6875f;
 pvars->f74=0.3125f;
 pvars->f1D7=1;
 pvars->f1D8=0;
 pvars->f1D9=0;
 pvars->f198=0;
 pvars->f1A9=1;
 pvars->f78=1.25f;
 pvars->f7C=2.1875f;
 pvars->f80=1.658062816f;
 pvars->fA0=0.8726646304f;
 pvars->f9C=0.003920000046491623f;

 func_L01_0045BD78((Mo_60C8 *)moby,0.012000000104308128f,0.15000000596046448f,0.020943952724337578f,0.1745329350233078f);
 pvars->f58=20;
 pvars->f5A=14;
 if(!pvars->f34) {pvars->f34=10;pvars->f30=10.0f;}
 pvars->f3E=1;
 pvars->f39=0;
 pvars->f3F=0;
 pvars->f40=1.6f;
 torso=func_003C24B0(0x1610,0x80);
 pvars->f3EC=torso;
 if(!torso) {func_003C2880(moby_bytes);return 1;}
 if(pvars->f40E)torso->flags &=0xfbff;
 pvars->f3EC->parent=moby;
 pvars->f3EC->position=moby->position;
 pvars->f3EC->rotation=moby->rotation;
 pvars->f3EC->packed=moby->packed;
 func_003C7C38(pvars->f3EC);
 pvars->f3EC->classid=moby->classid;
 pvars->f3EC->type=moby->type;
 pvars->f3EC->flags|=0x100;
 pvars->f3EC->position=moby->position;
 pvars->f3EC->rotation=moby->rotation;
 func_0038D308((char *)pvars->f3EC+0xc0,&pvars->f3EC->rotation);
 pvars->f240=pvars->f3EC;
 pvars->f3EC->anim=7;
 pvars->f3F6=1;
 moby->scale=moby->model->scale*1.25f;
 pvars->f3EC->scale=pvars->f3EC->model->scale*1.25f;
 if(pvars->f38C!=-1) {
  u8 *p=D_L05_001DF7CC+pvars->f38C*0x30;
  if(*(short *)(p+0x32)==1) {
   int value=**(int **)(p+0x40);
   pvars->f38C=-1;
   pvars->f388=value;
  }
 }
 func_L05_0035AEC8((Mo_60C8 *)moby);
 if(pvars->f3B8) {
  pvars->f360=moby->position;
  pvars->f3B4=moby->rotation.z;
  func_L01_004450F0(moby,7,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A4!=-1) {
  func_L01_004450F0(moby,3,4);
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A8!=-1) {
  if(pvars->f3AC) {
   func_L01_004450F0(moby,4,4);
   pvars->f3EC->flags|=2;
   pvars->f3EC->flags|=4;
  } else {
   func_L01_004450F0(moby,5,4);
   pvars->f39C=0;
  }
  show_359C78(moby,pvars);
  goto configured;
 } else if(pvars->f3A0) {
  func_L01_004450F0(moby,7,0);
  func_L05_0035AA68(moby,2,0,0);
  show_359C78(moby,pvars);
  goto configured;
 }

hidden:
 func_L01_004450F0(moby,1,0);
 func_L05_0035AA68(moby,0,0,0);
configured:
 if(pvars->f3C8) {
  moby->update=0;
  moby->flags=(moby->flags|0x41)&0xefff;
  func_L01_004AA7E8((Mo_60C8 *)moby,1);
  pvars->f3EC->flags|=0x41;
  pvars->f3EC->flags&=0xefff;
  pvars->f3EC->update=0;
  func_L01_004AA7E8((Mo_60C8 *)pvars->f3EC,1);
  moby->flags|=6;
  pvars->f3EC->flags|=2;
  pvars->f3EC->flags|=4;
 }
 if(pvars->f3DA) {
  pvars->fA8|=4;
  pvars->f78=0.7f;
  pvars->f7C=0.7f;
  moby->flags|=0x100;
  pvars->f80=12.566371f;
  pvars->fA8|=1;
 }
 if(pvars->f3FC) {
  pvars->f394=1;
  pvars->f1BC=1.0f;
  pvars->f1B8=0.2f;
  func_003C3A10(moby,19,0,0);
  func_003C3A10(pvars->f3EC,2,0,0);
  func_003C3A10(moby,19,0,1);
  func_003C3A10(pvars->f3EC,2,0,1);
  pvars->fA8|=0x414;
 }
 return 0;
}
/* localdecomp:end func_L05_00359C78 */

/* localdecomp:start func_L05_0035A2B0 */
extern s32 D_L05_001DFBD8_0035A2B0;
__asm__(".extern D_L05_001DFBD8_0035A2B0, 16");
extern u8 *D_L05_001DFB9C_0035A2B0;
__asm__(".extern D_L05_001DFB9C_0035A2B0, 16");
extern u16 *D_L05_0021DAE0_0035A2B0[];

/* Returns the first Soldier Bot in state 7 in moby group n, or 0. */
u8 *func_L05_0035A2B0(s32 group) {
    u16 *member;
    u8 *moby;
    member = D_L05_0021DAE0_0035A2B0[group];
    for (;;) {
        if ((group & 0xFF) == 0xFF) break;
        if (D_L05_001DFBD8_0035A2B0 < group) break;
        if (member == 0) break;
        if ((s16)member[-1] < 0 && member != D_L05_0021DAE0_0035A2B0[group]) break;
        moby = D_L05_001DFB9C_0035A2B0 + ((*member & 0x7FFF) << 8);
        if (moby == 0)
            break;
        if (*(s16 *)(moby + 0xAA) == 0x1625 && moby[0x20] == 7)
            return moby;
        member++;
    }
    return 0;
}
/* localdecomp:end func_L05_0035A2B0 */

/* localdecomp:start func_L05_0035A380 */
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3938(void *, s32, s32);

/* Deploys a hidden Soldier Bot at pos with the given yaw: restores drawing and collision for
   legs and torso, starts them at half size in state 8 and records the deploying moby in pvars
   +0x3F0. */
void func_L05_0035A380(u8 *moby, u8 *pos, s32 deployer, f32 yaw)
{
    vu0_v4 rotation;
    u8 *pvars;

    qzero(&rotation);
    rotation.z = yaw;
    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)(moby + 0x10) = *(vu0_q *)pos;
    *(vu0_v4 *)(moby + 0xF0) = rotation;
    func_0038D308(moby + 0xC0, &rotation);
    *(vu0_q *)(*(u8 **)(pvars + 0x3EC) + 0x10) = *(vu0_q *)pos;
    *(vu0_v4 *)(*(u8 **)(pvars + 0x3EC) + 0xF0) = rotation;
    func_0038D308(*(u8 **)(pvars + 0x3EC) + 0xC0, &rotation);
    *(u16 *)(moby + 0x34) &= ~0x41;
    *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~0x41;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) |= *(u16 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x44) & 0x1000;
    *(s32 *)(*(u8 **)(pvars + 0x3EC) + 0x98) = *(s32 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x10);
    (*(u8 **)(pvars + 0x3EC))[0x20] = 0xC;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~2;
    *(u16 *)(*(u8 **)(pvars + 0x3EC) + 0x34) &= ~4;
    *(f32 *)(pvars + 0x3B0) = 0.5f;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * *(f32 *)(pvars + 0x3B0);
    *(f32 *)(*(u8 **)(pvars + 0x3EC) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x3EC) + 0x24) + 0x24) * *(f32 *)(pvars + 0x3B0);
    *(s32 *)(pvars + 0x3F0) = deployer;
    func_0038CE20(pvars + 0x110, moby + 0xC0, 0.080000006f);
    *(s32 *)(pvars + 0x100) = 0;
    *(s32 *)(pvars + 0xF8) = 0;
    *(s32 *)(pvars + 0xFC) = 0;
    *(f32 *)(pvars + 0x118) = 0.040000003f;
    qzero(pvars + 0xC0);
    *(s32 *)(pvars + 0x148) = -1;
    func_L01_004450F0(moby, 8, 5);
    func_003C3938(moby, 0x11, 1);
    func_003C3938(*(u8 **)(pvars + 0x3EC), 0x11, 1);
}
/* localdecomp:end func_L05_0035A380 */

/* localdecomp:start func_L05_0035A558 */
/* Clears the deploying moby recorded in pvars +0x3F0. */
void func_L05_0035A558(void *moby) {
    *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x3F0) = 0;
}
/* localdecomp:end func_L05_0035A558 */

/* localdecomp:start func_L05_0035A568 */
#include "vu0.h"

typedef struct {
    u8 pad[0x3E];
    u8 x3E;
    u8 pad3F[0x47 - 0x3F];
    u8 x47;
    u8 pad48[0x5E - 0x48];
    u8 x5E;
    u8 pad5F;
    u8 x60;
    u8 pad61[0x3EC - 0x61];
    u8 *x3EC;
    u8 pad2[4];
    s16 x3F4;
} V_35A568_0035A568;

extern s32 D_001D545C;
extern s32 D_L05_001D67BC_0035A568;
extern s32 D_L05_001DFBD8_0035A568;
extern u8 *D_L05_001DFB9C_0035A568;
extern void *D_L05_0021DAE0_0035A568[];
extern u8 D_L05_001D66B0_0035A568[8];
extern void func_L01_00459C50_0035A568(s32);
extern s32 func_L05_00356070_0035A568(f32);
extern void func_L03_0043FC00_0035A568(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern s32 func_L01_003303B8_0035A568(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004443E8_0035A568(void *, s32, s32);
extern void func_003C2880(u8 *);
extern void func_L05_00356018_0035A568(u8 *);

/* Destroys the Soldier Bot: unless quiet, spawns the explosion, awards the kill and bumps pvars
   +0x39C on the group's other bots; then removes the torso and gives up the firing turn. It does
   not remove the legs moby. */
void func_L05_0035A568(u8 *moby, s32 quiet) {
    V_35A568_0035A568 *pvars = *(V_35A568_0035A568 **)(moby + 0x68);
    u16 *member;
    u8 *other;

    if (D_001D545C == 0x11 && (pvars->x60 != 0 || pvars->x47 == 0x87)) {
        D_L05_001D67BC_0035A568 = D_L05_001D67BC_0035A568 + 1;
        if (D_L05_001D67BC_0035A568 >= 0x28) {
            func_L01_00459C50_0035A568(0x13);
        }
    }
    if (quiet == 0) {
        if (pvars->x60 == 0 && pvars->x5E == 0) {
            if (pvars->x3E != 2) {
                vu0_v4 pos;
                s32 debris_variant = 1;
                s32 debris_mask = 7;
                s32 size;

                if (pvars->x3EC != 0) {
                    pos = *(vu0_v4 *)(pvars->x3EC + 0x10);
                    debris_mask = 0x7F;
                    debris_variant = 2;
                } else {
                    pos = *(vu0_v4 *)(moby + 0x10);
                }
                if (func_L05_00356070_0035A568(1.0f) != 0 || pvars->x3F4 != 0) {
                    debris_variant = 0;
                }
                if (func_L05_00356070_0035A568(1.4f) != 0) {
                    func_L03_0043FC00_0035A568(moby, debris_mask, D_L05_001D66B0_0035A568, 3, debris_variant, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
                }
                size = pvars->x3F4 != 0 ? 3 : 7;
                func_L01_003303B8_0035A568((u8 *)&pos, 0, size, size, size, size, size + 5, 0, 0.9f, 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
                                  0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            }
        }
        func_L01_004443E8_0035A568(moby, 0, 3);
        if (moby[0x21] != 0xFF) {
            member = D_L05_0021DAE0_0035A568[moby[0x21]];
            while (moby[0x21] != 0xFF && moby[0x21] <= D_L05_001DFBD8_0035A568 && member != 0 &&
                   ((s16)member[-1] >= 0 || member == D_L05_0021DAE0_0035A568[moby[0x21]])) {
                other = D_L05_001DFB9C_0035A568 + ((*member & 0x7FFF) << 8);
                if (other == 0)
                    break;
                if (*(s16 *)(other + 0xAA) == 0x1625 && *(u8 **)(other + 0x68) != 0)
                    (*(s32 *)(*(u8 **)(other + 0x68) + 0x39C))++;
                member++;
            }
        }
    }
    if (pvars->x3EC != 0) {
        func_003C2880(pvars->x3EC);
        pvars->x3EC = 0;
    }
    func_L05_00356018_0035A568(moby);
}
/* localdecomp:end func_L05_0035A568 */

/* localdecomp:start func_L05_0035A880 */
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(void *a, void *b, s32 c, s32 d, f32 e);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(u8 *);
extern void func_L05_0035AFB8(u8 *);
extern void func_L05_0035B1A0(u8 *);
extern void func_L05_0035B308(u8 *);
extern void func_L01_00404808(void *, u8 *);
extern u8 D_L05_001E2700[];

/* End of the Soldier Bot's frame: ticks its timers, aims the joint layer, probes the ground when
   near and queues the glow draws (plus thruster effects when flying). */
void func_L05_0035A880(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    func_0038CAD0(pvars + 0x3D0);
    func_0038CB00(pvars + 0x3D4);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        (*(u16 *)(moby + 0x96))++;
    }
    func_L01_00451DF8(*(void **)(pvars + 0x3EC), pvars + 0x2D0, 3, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L05_001E2700, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
        if (moby[0x31] != 0) {
            if (func_L05_00355B30(moby)) {
                func_L05_0035AFB8(moby);
                func_L01_00404808(func_L05_0035B308, moby);
            }
            func_L01_00404808(func_L05_0035B1A0, moby);
        }
    }
}
/* localdecomp:end func_L05_0035A880 */

/* localdecomp:start func_L05_0035A980 */
extern u8 *D_L05_001DFB9C;

/* Alerts the bot's moby group: sets pvars +0x3D8 on members of the same class and pvars +0x8D8
   on class 0x1619 members. A bot with no group sets only its own. */
void func_L05_0035A980(u8 *moby) {
    u16 *member;
    u8 *other;
    if (moby[0x21] == 0xFF) {
        *(s16 *)(*(u8 **)(moby + 0x68) + 0x3D8) = 1;
        return;
    }
    member = D_L05_0021DAE0[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L05_001DFBD8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L05_0021DAE0[moby[0x21]])) {
        other = D_L05_001DFB9C + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA))
            *(s16 *)(*(u8 **)(other + 0x68) + 0x3D8) = 1;
        if (*(s16 *)(other + 0xAA) == 0x1619)
            *(s32 *)(*(u8 **)(other + 0x68) + 0x8D8) = 1;
        member++;
    }
}
/* localdecomp:end func_L05_0035A980 */

/* localdecomp:start func_L05_0035AA68 */
typedef struct { u8 pad[0x3EC]; void *x3EC; } V_359930;
typedef struct { u8 pad[0x68]; V_359930 *x68; } O_359930;
extern void func_003C3A10(void *, s32, s32, s32);
/* Blends both the legs and the torso to the same animation; the three arguments are sequence,
   keyframe and ticks. */
void func_L05_0035AA68(O_359930 *moby, s32 sequence, s32 keyframe, s32 ticks) {
    V_359930 *pvars = moby->x68;
    func_003C3A10(moby, sequence, keyframe, ticks);
    func_003C3A10(pvars->x3EC, sequence, keyframe, ticks);
}
/* localdecomp:end func_L05_0035AA68 */

/* localdecomp:start func_L05_0035AAC8 */
extern s32 func_L05_00355E58(u8 *a0, Vec4 *a1);
typedef struct { u8 pad[0x68]; u8 *x68; } O_359990;
extern s32 func_L05_00355BD8(O_359990 *, u8 *);
/* Returns 1 when the target point (pvars +0x220) is not in close range and is in front of the
   bot. */
s32 func_L05_0035AAC8(O_359990 *moby) {
    s32 result = 0;
    u8 *target = moby->x68 + 0x220;
    if (((s32 (*)(O_359990 *, u8 *))func_L05_00355E58)(moby, target) == 0) {
        result = func_L05_00355BD8(moby, target) != 0;
    }
    return result;
}
/* localdecomp:end func_L05_0035AAC8 */

/* localdecomp:start func_L05_0035AB28 */
extern void func_0038CF68(void *, void *, f32);
extern u8 *D_L05_001EA6D8[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Casts a line 3 units towards the target, level, from height h above the moby. Returns 1 if it
   is clear or hits the target moby or a Soldier Bot. */
s32 func_L05_0035AB28(u8 *moby, f32 height)
{
    vu0_v4 from;
    vu0_v4 to;
    u8 *pvars;
    u8 *hit_moby;
    s32 result;

    *(vu0_q *)&from = *(vu0_q *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    from.z += height;
    vec_sub_ba(&to, pvars + 0x220, &from);
    to.z = 0.0f;
    func_0038CF68(&to, &to, 3.0f);
    vec_add_ab(&to, &to, &from);
    if (func_003D3CB0(&from, &to, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = D_L05_001EA6D8[0];
    result = 0;
    if (hit_moby != 0 && (*(s16 *)(hit_moby + 0xAA) == 0x1625 || hit_moby == *(u8 **)(pvars + 0x230))) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L05_0035AB28 */

/* localdecomp:start func_L05_0035AC08 */
extern void func_003C2F58(s32, s32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);

/* Returns 1 when the line from the torso's point 0 to the target is clear or hits the target
   moby. A class 0x186D moby hit by it is put in state 4 unless in state 2 or 5. */
s32 func_L05_0035AC08(u8 *moby)
{
    u8 *pvars;
    vu0_v4 muzzle;
    vu0_v4 target;
    u8 *hit_moby;
    s32 hit;
    s32 result;

    pvars = *(u8 **)(moby + 0x68);
    func_003C2F58(*(s32 *)(pvars + 0x3EC), 0, &muzzle);
    *(vu0_q *)&target = *(vu0_q *)(pvars + 0x220);
    func_L01_004CB320();
    hit = func_003D3CB0(&muzzle, &target, 0x10, moby, 0);
    if (hit != 0) {
        hit_moby = D_L05_001EA6D8[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
            hit_moby[0x20] = 4;
        }
    }
    func_L01_004CB358();
    if (hit == 0) {
        return 1;
    }
    {
        u8 *blocker = D_L05_001EA6D8[0];
        result = 0;
        if (blocker != 0) {
            result = blocker == *(u8 **)(pvars + 0x230);
        }
    }
    return result;
}
/* localdecomp:end func_L05_0035AC08 */

/* localdecomp:start func_L05_0035ACD8 */
extern u8 *D_L05_001EA6D8[];
extern void func_003C2F58(s32, s32, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);

/* Returns 0 only when the line from the torso's point 0 to the target hits a Soldier Bot that is
   not the target, otherwise 1. */
s32 func_L05_0035ACD8(u8 *moby)
{
    u8 *pvars;
    u8 *hit_moby;
    s32 muzzle[4];

    pvars = *(u8 **)(moby + 104);
    func_003C2F58(*(s32 *)(pvars + 1004), 0, muzzle);
    if (func_003D3CB0(muzzle, pvars + 544, 0, moby, 0)) {
        hit_moby = D_L05_001EA6D8[0];
        if (hit_moby != 0 && *(s16 *)(hit_moby + 170) == 5669) {
            return hit_moby == *(u8 **)(pvars + 560);
        }
    }
    return 1;
}
/* localdecomp:end func_L05_0035ACD8 */

/* localdecomp:start func_L05_0035AD60 */
extern s32 func_00382468(s32);
extern s32 func_L05_0035AC08(u8 *);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_003C2F58(s32, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L05_003C8890(void *, void *, void *, void *, f32);
extern s32 func_003A52A0(s32, s32, void *);

/* Fires one shot (class 0x1C33) from the torso towards the target, scattered at random about one
   time in four unless there is a line of fire, and plays sound 3. */
void func_L05_0035AD60(u8 *moby)
{
    u8 *pvars;
    vu0_v4 muzzle;
    vu0_v4 velocity;
    vu0_v4 barrel;
    vu0_v4 target;
    vu0_v4 scatter;
    vu0_v4 muzzle_matrix[4];

    pvars = *(u8 **)(moby + 0x68);
    target = *(vu0_v4 *)(pvars + 0x220);
    /* Without a line of fire, one shot in four gets the random offset. */
    if (func_00382468(4) == 0 && func_L05_0035AC08(moby) == 0) {
        func_L01_00443B88(&scatter, 0.8f, 1.2f);
        if (func_00382468(2)) {
            scatter.x = -scatter.x;
        }
        if (func_00382468(2)) {
            scatter.y = -scatter.y;
        }
        vec_add_ab(&target, &target, &scatter);
    }
    func_003C2F58(*(s32 *)(pvars + 0x3EC), 0, &muzzle);
    func_003C2EC0(*(void **)(pvars + 0x3EC), 0, muzzle_matrix);
    func_0038CF68(&barrel, muzzle_matrix, 0.1f);
    vec_add_ba(&muzzle, &muzzle, &barrel);
    vec_sub_ab(&velocity, &target, &muzzle);
    func_0038CF68(&velocity, &velocity, 0.200000018f);
    func_L05_003C8890(moby, *(void **)(pvars + 0x230), &muzzle, &velocity, pvars[0x44]);
    func_003A52A0(3, 0, moby);
}
/* localdecomp:end func_L05_0035AD60 */

/* localdecomp:start func_L05_0035AEC8 */
#include "vu0.h"
extern u8 *D_L05_001DFC80_0035AEC8;
__asm__(".extern D_L05_001DFC80_0035AEC8, 4");
typedef struct { u8 pad[0x2]; s16 h2; u8 pad4[0x2C]; } T_35AEC8;
extern T_35AEC8 *D_L05_001DF7CC_0035AEC8;
__asm__(".extern D_L05_001DF7CC_0035AEC8, 16");
typedef struct {
    u8 pad0[0x350];
    vu0_q q350;
    u8 pad360[0x20];
    s32 f380;
    s32 f384;
    s32 f388;
    s32 f38C;
    u8 pad390[8];
    s32 f398;
    u8 pad39c[8];
    s32 f3A4;
    u8 pad3a8[0x38];
    s32 f3E0;
    u8 pad3e4[0x18];
    s32 f3FC;
} S_35AEC8;
typedef struct {
    u8 pad0[0x10];
    vu0_q q10;
    u8 pad20[0x48];
    S_35AEC8 *s;
} O_35AEC8;
/* Picks the movement mode (pvars +0x3E0) from which paths, cuboid or area the pvars name, and
   sets the destination at +0x350 when the mode is a single point. */
void func_L05_0035AEC8(O_35AEC8 *moby) {
    S_35AEC8 *pvars = moby->s;
    T_35AEC8 *area;
    pvars->f3E0 = 1;
    if (pvars->f384 != -1) {
        pvars->f3E0 = 2;
    } else if (pvars->f388 != -1) {
        pvars->f3E0 = 4;
        pvars->q350 = *(vu0_q *)((u8 *)((pvars->f388 << 7) + (s32)D_L05_001DFC80_0035AEC8) + 0x30);
    } else if (pvars->f380 != -1) {
        pvars->f3E0 = 3;
    } else if (pvars->f38C != -1 && (area = D_L05_001DF7CC_0035AEC8 + pvars->f38C, area[1].h2 != 0)) {
        pvars->f3E0 = 5;
    } else if (pvars->f398 != 0 || pvars->f3FC != 0) {
        pvars->f3E0 = 4;
        pvars->q350 = moby->q10;
    }
    if (pvars->f3A4 != -1 && *(long *)&pvars->f380 == -1 && *(long *)&pvars->f388 == *(long *)&pvars->f380) {
        pvars->f3E0 = 4;
    }
}
/* localdecomp:end func_L05_0035AEC8 */

/* localdecomp:start func_L05_0035AFB8 */
/* PROVISIONAL, VU0 j-constraint form (docs/wiki/Matching-Patterns.md, "VU0 j-form") */
/* The add, the copy into t and the sub interleave with the call setup, so each VU0 instruction is
 * its own statement. The copy loads into y, the add's used-up operand, so it stays after the vadd;
 * t and d are TImode operands (as in "*(vu0_q *)&d = ..." copies) so the sub loads p before t. */
extern void func_003C2F58(s32, s32, void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382468(s32);
extern u8 *func_L05_00468EA8(void *, void *, void *, s32, s32);
extern vu0_v4 D_L05_001E2680;
__asm__(".extern D_L05_001DD670, 8");
extern u8 D_L05_001DD670[8];
__asm__(".extern D_L05_001DD650, 8");
extern u8 D_L05_001DD650[8];

/* Emits the flying bot's exhaust: five particles at each of two offsets from the torso's point
   2, thrown downward in the bot's axes with a little jitter. */
void func_L05_0035AFB8(u8 *moby)
{
    u8 *pvars;
    s32 i;
    s32 j;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    vu0_v4 d;
    vu0_v4 t;

    pvars = *(u8 **)(moby + 0x68);
    *(vu0_q *)&velocity = 0;
    for (i = 0; i < 2; i++) {
        func_003C2F58(*(s32 *)(pvars + 0x3EC), 2, &position);
        func_003C2EC0(*(void **)(pvars + 0x3EC), 2, joint_matrix);
        func_0038D028(&offset, D_L05_001DD670 + i * 0x10, joint_matrix);
        {
            vu0_q x, y, a, u, w;
            __asm__("lqc2 %0, %1" : "=j"(x) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(offset));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(a) : "j"(x), "j"(y));
            __asm__("lqc2 %0, %1" : "=j"(y) : "m"(D_L05_001E2680));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&t) : "j"(y));
            __asm__("sqc2 %1, %0" : "=m"(position) : "j"(a));
            __asm__("lqc2 %0, %1" : "=j"(u) : "m"(position));
            __asm__("lqc2 %0, %1" : "=j"(w) : "m"(*(vu0_q *)&t));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(u) : "j"(w), "j"(u));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_q *)&d) : "j"(u));
        }
        func_0038CF68(&d, &d, 0.0f);
        vec_add_ab(&position, &position, &d);
        for (j = 0; j < 5; j++) {
            func_003C4C18(&position, 0.0f);
            velocity.x = func_003824E0(0.0f, 0.0f) * 0.020000001f;
            velocity.y = func_003824E0(0.0f, 0.0f) * 0.020000001f;
            velocity.z = func_003824E0(-15.0f, -16.0f) * 0.020000001f;
            func_0038D000(&velocity, &velocity, moby + 0xC0);
            func_L05_00468EA8(&position, &velocity, D_L05_001DD650, func_00382468(2), func_00382468(3) - 1);
        }
    }
}
/* localdecomp:end func_L05_0035AFB8 */
