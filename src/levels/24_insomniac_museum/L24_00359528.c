#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L24_00359528 */
typedef struct {
    s32 anim_index;
    f32 activate_range;
} S_359528;
extern u8 D_001A4C60[];
extern u8 *D_001D52FC;
extern f32 func_0038CF38(void *, void *);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);

/* Update of a display exhibit: while the hero is within range it shows a prompt, and each press
   of triangle moves it to the next of its class's animations, wrapping at the end. */
void func_L24_00359528(u8 *moby) {
    S_359528 *pvars = *(S_359528 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        pvars->anim_index = 0;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CF38(D_001A4C60, moby + 0x10) <= pvars->activate_range) {
            func_L01_00452560(0, 1, 0x16BE, 1, 0, 0, 0);
            if (*(u32 *)(D_001D52FC + 0x1A4) & 0x10) {
                pvars->anim_index++;
                if (pvars->anim_index >= *(u8 *)(*(u8 **)(moby + 0x24) + 0xC)) {
                    pvars->anim_index = 0;
                }
                func_L01_004450F0(moby, 2, -1);
            }
        }
        break;
    case 2:
        if (moby[0x43] != pvars->anim_index) {
            func_003C3A10(moby, pvars->anim_index, 0, 10);
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L24_00359528 */

/* localdecomp:start func_L24_00359650 */
typedef int Q_00359650 __attribute__((mode(TI)));
typedef struct { u8 pad0[0x160]; f32 x160; f32 x164; } S_00359650;
extern f32 D_L24_001DD5F0;
extern f32 D_L24_001DD5EC;
extern f32 D_L24_001DD60C;
extern f32 D_L24_001DD608;
extern f32 D_L24_001DD5BC;
extern f32 D_L24_001DD5D4;
extern f32 D_L24_001DD638;
extern s32 D_L24_001DD63C;
extern s32 D_L24_001DD640;
extern s32 D_L24_001DD644;
extern s32 D_L24_001DD648;
extern s32 D_L24_001DD64C;
__asm__(".extern D_L24_001DD5F0, 4");
__asm__(".extern D_L24_001DD5EC, 4");
__asm__(".extern D_L24_001DD60C, 4");
__asm__(".extern D_L24_001DD608, 4");
__asm__(".extern D_L24_001DD5BC, 4");
__asm__(".extern D_L24_001DD5D4, 4");
__asm__(".extern D_L24_001DD638, 4");
__asm__(".extern D_L24_001DD63C, 4");
__asm__(".extern D_L24_001DD640, 4");
__asm__(".extern D_L24_001DD644, 4");
__asm__(".extern D_L24_001DD648, 4");
__asm__(".extern D_L24_001DD64C, 4");
extern u8 D_L24_001D9A20[] __attribute__((section(".sdata")));
extern void func_L24_0035A908(void *, s32);
extern void func_L24_0035AB58(void *);
extern void func_L24_00359FE0(u8 *);
extern s32 func_L24_0035A470(u8 *);
extern s32 func_0038CB00(void *);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00454370(void *, void *);
extern void func_L02_003A5010(s32);
extern void func_L01_00315900(void *, s32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern f32 func_L01_004395E0(void *);
extern s32 func_L24_003A4E60(void *, void *, void *, f32);
extern void func_L24_003A5360(void *, void *);
extern void func_L24_0035ABD0(void *, s32);
extern s32 func_L24_0035B0D0(void *);
extern s32 func_L24_0035ACB0(void *, s32, s32);
extern void func_L24_0035A970(void *, s32);
extern s32 func_L24_0035A580(void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
extern void func_L24_0035B1F8(void *, f32);
extern void func_0038CF68(void *, void *, f32);

/* Per-frame behavior update of a hovering enemy: picks a new behavior as its timers and target
   sighting change, then runs the current state, covering wandering, aiming, a flying charge at
   the hero and recovery. */
void func_L24_00359650(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    S_00359650 *sv = (S_00359650 *)pvars;
    s32 mode;
    s32 r;
    f32 lunge[4] __attribute__((aligned(16)));
    f32 *lunge_dir;

    func_L24_00359FE0(moby);
    /* +0x95 is the current behavior, pvars +0x198 the one wanted next, and +0x20 the state
       within it. */
    mode = moby[0x95];
    switch (mode) {
    case 1:
        if (pvars[0x199] != 0 && pvars[0x198] != 2) {
            pvars[0x198] = 2;
            r = func_00382498(0, D_L24_001DD640);
            pvars[0x199] = 0;
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        if (func_L24_0035A470(moby) != 0 && func_0038CB00(pvars + 0x222) != 0 && pvars[0x198] != 2) {
            pvars[0x198] = 2;
            r = func_00382498(0, D_L24_001DD640);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 2:
        if (func_L01_004561E0(moby) != 0) {
            pvars[0x198] = 1;
            r = func_00382498(0, D_L24_001DD640);
            *(s16 *)(pvars + 0x194) = ((D_L24_001DD644 + r) * 5 + 2) / 6;
        }
        if (func_L24_0035A470(moby) != 0 && func_0038CB00(pvars + 0x226) != 0 && pvars[0x198] != 3) {
            pvars[0x198] = 3;
            r = func_00382498(0, D_L24_001DD640);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 3:
        if (func_L24_0035A470(moby) == 0 && pvars[0x198] != 2) {
            func_L24_0035A908(moby, 0);
            pvars[0x198] = 2;
            r = func_00382498(0, D_L24_001DD640);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    case 4:
        if (func_L01_004561E0(moby) != 0) {
            pvars[0x198] = mode;
        }
        r = func_L01_00454370(moby, pvars + 0x70);
        if (r & 1) {
            func_L02_003A5010((s32)moby);
            func_L01_00315900(moby, 0, 0);
            return;
        }
        if (r & 2) {
            if (*(s16 *)(pvars + 0x144) == 1 && func_L24_0035A470(moby) != 0) {
                pvars[0x198] = 3;
            } else {
                pvars[0x198] = 2;
            }
            r = func_00382498(0, D_L24_001DD63C);
            *(s16 *)(pvars + 0x194) = (r * 5 + 2) / 6;
        }
        break;
    }
    func_L24_0035AB58(moby);
    switch (moby[0x20]) {
    case 1:
        if (func_L01_0044E1B8(moby, 29.0f) != 0) {
            func_L24_0035ABD0(moby, 1);
            return;
        }
        break;
    case 2:
        if (func_L01_0044E1B8(moby, 89.0f) != 0) {
            func_L24_0035ABD0(moby, 1);
            return;
        }
        break;
    case 3:
        if ((func_L24_003A4E60(pvars + 0x1C0, moby, pvars + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x150);
            sv->x160 += func_003824E0(-D_L24_001DD5F0, D_L24_001DD5F0);
            sv->x164 += func_003824E0(-D_L24_001DD5F0, D_L24_001DD5F0);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x160) < D_L24_001DD5EC) {
            func_L24_0035ABD0(moby, 1);
            return;
        }
        break;
    case 4:
        if ((func_L24_003A4E60(pvars + 0x1C0, moby, pvars + 0x160, -9999999827968.0f) & 0xA) != 0) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x150);
            sv->x160 += func_003824E0(-D_L24_001DD60C, D_L24_001DD60C);
            sv->x164 += func_003824E0(-D_L24_001DD60C, D_L24_001DD60C);
        }
        if (func_0038CF38(moby + 0x10, pvars + 0x160) < D_L24_001DD608) {
            func_L24_0035ABD0(moby, 1);
            return;
        }
        break;
    case 5:
        if (func_L01_0044E1B8(moby, 89.0f) != 0) {
            func_L24_0035ABD0(moby, 2);
            return;
        }
        break;
    case 6:
        if (func_L01_0044E1B8(moby, 23.0f) != 0) {
            func_L24_003A5360(pvars + 0x1C0, moby);
            if (func_0038CB00(pvars + 0x196) == 0) {
                return;
            }
            if (func_00382468(2) != 0) {
                if (func_L24_0035B0D0(moby) == 0) {
                    func_L24_0035ACB0(moby, 4, 2);
                    return;
                }
                r = func_00382498(0, D_L24_001DD640);
                *(s16 *)(pvars + 0x196) = ((D_L24_001DD648 + r) * 5 + 2) / 6;
                break;
            }
            func_L24_0035ABD0(moby, 2);
            return;
        }
        func_L24_0035A970(moby, (s32)(pvars + 0x160));
        return;
    case 7:
        if (func_L01_004395E0(moby) < 8.0f || 23.0f <= func_L01_004395E0(moby)) {
            *(Q_00359650 *)(pvars + 0x160) = *(Q_00359650 *)(pvars + 0x130);
            if (func_0038CF38(D_001A4C60, moby + 0x10) < D_L24_001DD5BC) {
                func_L24_0035ACB0(moby, 8, 3);
            }
        }
        func_L24_0035A970(moby, (s32)(pvars + 0x160));
        return;
    case 8:
        if (func_L01_0044E1B8(moby, 25.0f) != 0) {
            vec_sub_ba(lunge, D_001A4C60, moby + 0x10);
            lunge[2] = 0.0f;
            func_0038CF68(lunge, lunge, D_L24_001DD5D4);
            lunge_dir = (f32 *)(pvars + 0x1B0);
            lunge_dir[0] = lunge[0];
            lunge_dir[1] = lunge[1];
            lunge_dir[2] = lunge[2];
            vec_add_ab(pvars + 0x160, moby + 0x10, lunge);
            *(s16 *)(pvars + 0x196) = (D_L24_001DD64C * 5 + 2) / 6;
            func_L24_0035ACB0(moby, 9, 3);
        }
        func_L24_003A4E60(pvars + 0x1C0, moby, pvars + 0x130, -9999999827968.0f);
        return;
    case 9:
        if (func_0038CB00(pvars + 0x196) == 0) {
            f32 up_angle;
            f32 max_tilt;
            if (func_L24_0035A580(moby) != 0) {
                return;
            }
            up_angle = func_0038D0C8(func_0038CE68(moby + 0xE0, D_L24_001D9A20));
            max_tilt = 1.0f / D_L24_001DD638;
            if (1.5707964f - up_angle < max_tilt) {
                func_L24_0035B1F8(moby, 1.5707964f - up_angle);
                func_L24_0035ACB0(moby, 0xB, 3);
                return;
            }
            func_L24_0035B1F8(moby, 1.5707964f - up_angle);
            func_L24_0035ACB0(moby, 0xB, 3);
            qzero(pvars + 0x1C0);
            return;
        }
        func_L24_0035B1F8(moby, 1.5707964f - func_0038D0C8(func_0038CE68(moby + 0xE0, D_L24_001D9A20)));
        func_L24_0035ACB0(moby, 0xB, 3);
        func_L24_003A5360(pvars + 0x1C0, moby);
        return;
    case 10:
    case 11: {
        s32 winding_down = 0;
        if (*(s16 *)(pvars + 0x196) != 0) {
            winding_down = 1;
            if (moby[0x42] == moby[0x43]) {
                if (6.5f < func_L01_004395E0(moby)) {
                    func_L24_0035A580(moby);
                    if (func_0038CB00(pvars + 0x196) != 0) {
                        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) & 0xFEFF;
                    }
                }
            }
        }
        if (func_L01_0044E1B8(moby, 29.0f) != 0) {
            func_L24_0035ACB0(moby, 7, 3);
        }
        if (winding_down != 0) {
            return;
        }
        func_L24_003A4E60(pvars + 0x1C0, moby, pvars + 0x130, -9999999827968.0f);
        return;
    }
    case 12:
        if (moby[0x60] & 2) {
            *(f32 *)(moby + 0x48) = 1.0f;
            if (moby[0x43] != 5) {
                func_003C3A10(moby, 5, 0, 2);
            }
            func_L01_004450F0(moby, 0xD, -1);
        }
        break;
    case 13:
    case 14:
        break;
    }
}
/* localdecomp:end func_L24_00359650 */

/* localdecomp:start func_L24_00359E30 */
typedef int u128_00359E30 __attribute__((mode(TI)));
__asm__(".extern D_L24_001DD630, 4");
__asm__(".extern D_L24_001DD634, 4");
extern f32 D_L24_001DD630;
extern f32 D_L24_001DD634;
typedef struct {
    u8 pad0[0x30];
    f32 x30;
    s16 x34;
    s16 x36;
    u8 pad38[0x1];
    u8 x39;
    u8 pad3A[0x6];
    f32 x40;
    u8 x44;
    u8 pad45[0x13];
    u8 x58;
    u8 pad59[0x1];
    u8 x5A;
    u8 pad5B[0x25];
    u8 x80;
    u8 pad81[0x5];
    u8 x86;
    u8 pad87[0x5];
    f32 x8C;
    f32 x90;
    f32 x94;
    f32 x98;
    f32 x9C;
    f32 xA0;
    f32 xA4;
    u8 padA8[0x4];
    f32 xAC;
    u8 padB0[0x8];
    u8 xB8;
    u8 padB9[0x29];
    u8 xE2;
    u8 xE3;
    u8 padE4[0x3];
    u8 xE7;
    u8 padE8[0x2];
    u8 xEA;
    u8 padEB[0x2D];
    f32 x118;
    u8 pad11C[0x34];
    u128_00359E30 x150;
    u8 pad160[0x34];
    s16 x194;
    u8 pad196[0x2];
    u8 x198;
    u8 pad199[0xF];
    f32 x1A8;
    u8 pad1AC[0x10];
    s32 x1BC;
    u8 pad1C0[0x1C];
    f32 x1DC;
    u8 pad1E0[0x10];
    f32 x1F0;
    f32 x1F4;
    f32 x1F8;
    f32 x1FC;
    f32 x200;
    f32 x204;
    u8 pad208[0xC];
    f32 x214;
} S_00359E30;
extern void func_L24_0035AB58(void *);
extern void func_L24_0035A300(u8 *);

/* Sets up the hovering enemy's pvars on its first frame (damage reaction, hover and movement
   settings, health), records its spawn point and staggers the attack timers of its group. */
void func_L24_00359E30(void *moby_arg) {
    u8 *moby = moby_arg;
    S_00359E30 *pvars = *(S_00359E30 **)(moby + 0x68);
    f32 f6;
    pvars->xB8 = 4;
    pvars->x86 = 7;
    pvars->x80 = 0xE;
    pvars->xE3 = 0xF;
    pvars->xE2 = 8;
    pvars->xA0 = 0.5f;
    pvars->xA4 = 0.5f;
    pvars->xAC = 0.15f;
    pvars->xE7 = 1;
    pvars->x8C = 0.3f;
    pvars->x90 = 0.0200000014f;
    pvars->x94 = 0.0100000007f;
    pvars->x98 = 0.0140000004f;
    pvars->x9C = 0.000800000038f;
    pvars->xEA = 3;
    pvars->x118 = 0.25f;
    pvars->x58 = 0x14;
    pvars->x5A = 0xE;
    if (pvars->x34 == 0) {
        pvars->x34 = 1;
        pvars->x30 = 1.1f;
    }
    pvars->x39 = 1;
    pvars->x44 = 1;
    f6 = pvars->x1A8;
    pvars->x40 = 0.5f;
    pvars->x36 = 0x19;
    pvars->x1DC = 0.00392000005f;
    pvars->x1F0 = D_L24_001DD630;
    pvars->x1F4 = D_L24_001DD634;
    pvars->x1FC = -(f6 + 0.15f);
    pvars->x204 = 0.2f;
    pvars->x200 = 0.2f;
    pvars->x214 = 0.00100000005f;
    pvars->x1F8 = f6;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
    pvars->x150 = *(u128_00359E30 *)(moby + 0x10);
    pvars->x198 = 1;
    pvars->x1BC = 0;
    pvars->x194 = 0;
    func_L24_0035AB58(moby);
    func_L24_0035A300(moby);
}
/* localdecomp:end func_L24_00359E30 */

/* localdecomp:start func_L24_00359FE0 */
extern u8 D_L24_001E2200[];
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L24_00359E30(void *);
extern void func_L01_00446BC8(void *, void *, s32, void *, f32);
extern void func_L24_0035A908(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L24_0035A248(u8 *);
extern s32 func_L01_00452860(void *, void *, s32);
extern void func_L01_00456BD0(void *, s32);
extern f32 func_L24_0035AA18(void *);
extern void func_L01_00456C98(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Common part of the hovering enemy's frame: ground probe, first-frame setup, falling out of the
   world, a scripted stun, death, incoming hits and target search. */
void func_L24_00359FE0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L24_001E2200, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    if (moby[0x95] == 0 && moby[0x20] == 0) {
        func_L24_00359E30(moby);
    }
    if (*(f32 *)(moby + 0x18) <= *(f32 *)(pvars + 0xB0)) {
        func_L01_00446BC8(moby, moby, 0x10000, moby + 0x10, (f32)*(s16 *)(pvars + 0x34));
    }
    if (moby[0xBC] != 0 && moby[0x95] != 5 && 0.0f < *(f32 *)(pvars + 0x30)) {
        func_L24_0035A908(moby, 0);
        func_L01_004450F0(moby, 0xC, 5);
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, 0xC);
        }
        *(f32 *)(moby + 0x48) = 0.75f;
    }
    if (pvars[0x5E] != 0) {
        func_L01_004443E8(moby, 0, 3);
        func_003C2880(moby);
        return;
    }
    if (func_L01_00452FB0(moby, pvars + 0x70, 0, 0, 0) != 0) {
        func_L24_0035A248(moby);
        func_L24_0035A908(moby, 1);
    }
    func_L01_00452860(moby, pvars + 0x30, 0);
    if (pvars[0x5F] != 0) {
        func_L01_00456BD0(moby, 5);
        func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 3, 0, 0, 0, func_L24_0035AA18(moby), 10.0f, 1.0f);
    } else {
        func_L01_00456BD0(moby, 3);
        func_L01_00456C98(moby, *(s32 *)(pvars + 0x180), 0, 0, 0, 0, 1, 0, 0, 0, func_L24_0035AA18(moby), 10.0f, 1.0f);
    }
}
/* localdecomp:end func_L24_00359FE0 */

/* localdecomp:start func_L24_0035A248 */
__asm__(".extern D_L24_001DF558, 4");
extern u16 *D_L24_0021C360[];
extern u8 *D_L24_001DF51C;
extern s32 D_L24_001DF558;

/* Sets the alert flag (pvars +0x199) on every moby of the same class in this moby's group. */
void func_L24_0035A248(u8 *moby)
{
    u16 *member;

    if (moby[0x21] == 0xFF)
        return;
    member = D_L24_0021C360[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L24_001DF558 && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == D_L24_0021C360[moby[0x21]])) {
        u8 *other = D_L24_001DF51C + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(u8 *)(*(u8 **)(other + 0x68) + 0x199) = 1;
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A248 */

/* localdecomp:start func_L24_0035A300 */
__asm__(".extern D_L24_001DF558, 4");
extern u16 *D_L24_0021C360[];
extern u8 *D_L24_001DF51C;
extern s32 D_L24_001DF558;
s32 func_00382498(s32, s32);
/* Gives the living members of the moby's group of the same class staggered attack timers, each a
   random 2 to 4 ticks (at 60 Hz) after the previous one. Stops if a member already has its timer
   set. */
void func_L24_0035A300(u8 *moby)
{
    u16 *member;
    s32 delay;

    if (moby[0x21] == 0xFF)
        return;
    delay = 0;
    member = D_L24_0021C360[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L24_001DF558 && member != 0 &&
           ((member != 0 && (s16)member[-1] >= 0) || member == D_L24_0021C360[moby[0x21]])) {
        u8 *other = D_L24_001DF51C + ((*member & 0x7FFF) << 8);
        if (other == 0)
            break;
        if (*(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA)) {
            u8 state = other[0x20];
            if (state == 0xFE) {
            } else if (state == 0xFD) {
            } else {
                u8 *other_pvars = *(u8 **)(other + 0x68);
                s32 ticks;
                if (*(s16 *)(other_pvars + 0x222) != 0)
                    return;
                ticks = (delay * 5 + 2) / 6;
                *(s16 *)(other_pvars + 0x220) = ticks;
                *(s16 *)(other_pvars + 0x222) = ticks;
                *(s16 *)(other_pvars + 0x224) = ticks;
                delay += func_00382498(2, 4);
            }
        }
        member++;
    }
}
/* localdecomp:end func_L24_0035A300 */

/* localdecomp:start func_L24_0035A438 */
/* Reloads the moby's two attack countdowns (pvars +0x222 and +0x224) from its stagger delay at
   +0x220. */
void func_L24_0035A438(int *moby) {
    short *pvars = (short *)moby[0x68/4];
    pvars[0x222/2] = pvars[0x220/2];
    pvars[0x224/2] = pvars[0x220/2];
}
/* localdecomp:end func_L24_0035A438 */
