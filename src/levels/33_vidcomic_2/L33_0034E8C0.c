#include "common.h"

/* localdecomp:start func_L33_0034E8C0 */
extern s32 func_0038CAD0(void *);
extern void func_L01_0044ABD0(void *, void *);
extern void *func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern void func_L31_003473F0(void *, f32, f32);
void func_L33_0034EC28(u8 *, s32);
extern s32 D_L33_001DD774;
extern f32 D_L33_001DD5BC;
extern f32 D_L33_001DD584;
extern f32 D_L33_001DD580;
extern f32 D_L33_001DD5C0;
extern f32 D_L33_001DD604;
extern f32 D_L33_001DD608;
extern f32 D_L33_001DD628;
extern f32 D_001A4C64[];

typedef struct {
    u8 pad0[0x60];
    f32 f60;
    f32 f64;
    f32 f68;
} S_0034E8C0;

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} P_0034E8C0;

/* Handles hits on the vid-comic spitter (damage, flash, knockback, then the hit or dying state),
   pushes the hero out of its body while it is not dying, and keeps it on the hero's depth plane.
   Does nothing while it waits hidden in state 10. */
void func_L33_0034E8C0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;

    if (moby[0x20] == 10 && *(s32 *)(pvars + 0x9C) != 0) {
        return;
    }
    func_0038CAD0(pvars + 0x74);
    func_L01_0044ABD0(moby, pvars);
    hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (moby[0x20] != 1 && *(s32 *)(pvars + 0x74) <= 0) {
                *(f32 *)(pvars + 0x10) -= damage;
                if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x173F) {
                    *(s32 *)(pvars + 0x74) = D_L33_001DD774;
                } else {
                    *(s32 *)(pvars + 0x74) = 0xC;
                }
                pvars[9] = 0;
                pvars[8] = 0;
                pvars[7] = 0xFF;
                func_003C4A40(moby, pvars);
                if (*(f32 *)(pvars + 0x10) <= 0.0f) {
                    if (*(f32 *)(hit + 0x10) < 0.0f) {
                        ((S_0034E8C0 *)pvars)->f60 = -D_L33_001DD5BC;
                        *(f32 *)(moby + 0xF8) = D_L33_001DD584;
                    } else {
                        ((S_0034E8C0 *)pvars)->f60 = D_L33_001DD5BC;
                        *(f32 *)(moby + 0xF8) = D_L33_001DD580;
                    }
                    ((S_0034E8C0 *)pvars)->f68 = D_L33_001DD5C0;
                    func_L33_0034EC28(moby, 1);
                } else {
                    if (*(f32 *)(hit + 0x10) < 0.0f) {
                        ((S_0034E8C0 *)pvars)->f60 = -D_L33_001DD604;
                        *(f32 *)(moby + 0xF8) = D_L33_001DD584;
                    } else {
                        ((S_0034E8C0 *)pvars)->f60 = D_L33_001DD604;
                        *(f32 *)(moby + 0xF8) = D_L33_001DD580;
                    }
                    ((S_0034E8C0 *)pvars)->f68 = D_L33_001DD608;
                    func_L33_0034EC28(moby, 6);
                }
            }
        }
    }
    if (moby[0x20] != 1) {
        func_L31_003473F0(moby + 0x10, D_L33_001DD628, D_L33_001DD628);
    }
    *(f32 *)(moby + 0x14) = D_001A4C64[0];
}
/* localdecomp:end func_L33_0034E8C0 */

/* localdecomp:start func_L33_0034EA80 */
#include "vu0.h"

extern void func_L31_00346998(void *, void *);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
void func_L33_0034F250(u8 *, u8 *);
void func_L33_0034EE00(u8 *, u8 *);
void func_L33_0034F530(u8 *, u8 *);
extern f32 D_L33_001DD638;
extern f32 D_L33_001DD59C;
extern f32 D_L33_001DD5A0;
extern s32 D_L33_001DD610;
extern s32 D_L33_001DD6DC;
extern s32 D_L33_001DD6E0;
extern f32 D_L33_001DD6F4;
extern s32 D_L33_001DD6FC;
extern s32 D_L33_001DD6D8;
extern s32 D_L33_001DD680;
extern s32 D_L33_001DD684;
extern f32 D_L33_001DD6A0;
extern s32 D_L33_001DD6A8;
extern s32 D_L33_001DD67C;
extern s32 D_L33_001DD738;
extern s32 D_L33_001DD73C;
extern f32 D_L33_001DD740;
extern s32 D_L33_001DD74C;
extern s32 D_L33_001DD72C;
extern f32 D_L33_001DD5D8;

typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
} S_0034EA80;

typedef struct {
    u8 obj[0x10];
    s32 val;
} E_0034EA80;

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} H_0034EA80;

extern H_0034EA80 D_L33_001E17A0 __attribute__((section(".sdata")));
extern E_0034EA80 D_L33_001E17B0 __attribute__((section(".sdata")));
extern E_0034EA80 D_L33_001E17D0 __attribute__((section(".sdata")));
extern E_0034EA80 D_L33_001E17F0 __attribute__((section(".sdata")));

/* Sets up the vid-comic spitter's pvars (3 health if none was set, motion record, default
   activation ranges) and, the first time only, its three particle emitters. */
void func_L33_0034EA80(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 minimum;

    if (*(s16 *)(pvars + 0x14) == 0) {
        *(s16 *)(pvars + 0x14) = 3;
        *(f32 *)(pvars + 0x10) = 3.0f;
    }
    if (pvars[0x24] == 0) {
        pvars[0x24] = 0x14;
    }
    *(f32 *)(pvars + 0x20) = 1.5f;
    func_L31_00346998(moby, pvars + 0x50);
    *(s32 *)(pvars + 0xA0) = 0;
    qzero(pvars + 0x80);
    *(s32 *)(pvars + 0xA4) = 0;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xB0) = (*(s32 *)(pvars + 0xB0) * 5 + 2) / 6;
    minimum = *(f32 *)(pvars + 0xA0);
    if (*(f32 *)(pvars + 0xB4) < minimum) {
        *(f32 *)(pvars + 0xB4) = D_L33_001DD638;
    }
    if (*(f32 *)(pvars + 0xB8) < minimum) {
        *(f32 *)(pvars + 0xB8) = D_L33_001DD59C;
    }
    if (*(f32 *)(pvars + 0xBC) < minimum) {
        *(f32 *)(pvars + 0xBC) = D_L33_001DD5A0;
    }
    ((S_0034EA80 *)pvars)->fC4 = -1;
    ((S_0034EA80 *)pvars)->fC0 = 0;
    if (D_L33_001DD610 == 0) {
        D_L33_001DD610 = 1;
        func_L03_0034B218(D_L33_001E17D0.obj, D_L33_001DD6DC, D_L33_001DD6E0, D_L33_001DD6F4, D_L33_001DD6FC, (void *)func_L33_0034F250);
        D_L33_001E17D0.val = D_L33_001DD6D8;
        func_L03_0034B218(D_L33_001E17B0.obj, D_L33_001DD680, D_L33_001DD684, D_L33_001DD6A0, D_L33_001DD6A8, (void *)func_L33_0034EE00);
        D_L33_001E17B0.val = D_L33_001DD67C;
        func_L03_0034B218(D_L33_001E17F0.obj, D_L33_001DD738, D_L33_001DD73C, D_L33_001DD740, D_L33_001DD74C, (void *)func_L33_0034F530);
        qzero(&D_L33_001E17A0);
        D_L33_001E17F0.val = D_L33_001DD72C;
        D_L33_001E17A0.f8 = D_L33_001DD5D8;
    }
}
/* localdecomp:end func_L33_0034EA80 */

/* localdecomp:start func_L33_0034EC28 */
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_00382498(s32, s32);
extern s32 D_L33_001DD588;
extern s32 D_L33_001DD58C;
extern f32 D_L33_001DD5AC;
extern f32 D_L33_001DD5F4;

/* Sets the spitter's state and starts the matching animation; state 7 and state 10 pick one of
   two idle animations at random. */
void func_L33_0034EC28(u8 *moby, s32 state) {
    func_L01_004450F0(moby, state, -1);
    switch (moby[0x20]) {
    case 1:
        if (moby[0x43] != 8) {
            func_003C3A10(moby, 8, (s32)D_L33_001DD5AC, D_L33_001DD588);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        *(f32 *)(moby + 0x44) += *(f32 *)(moby + 0x4C);
        break;
    case 2:
        break;
    case 3:
        if (moby[0x43] != 1) {
            func_003C3A10(moby, 1, 0, D_L33_001DD588);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 4:
        if (moby[0x43] != 5) {
            func_003C3A10(moby, 5, 0, D_L33_001DD588);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 5:
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, D_L33_001DD588);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 6:
        func_003C3A10(moby, 6, (s32)D_L33_001DD5F4, D_L33_001DD58C);
        *(f32 *)(moby + 0x48) = 1.0f;
        *(f32 *)(moby + 0x44) += *(f32 *)(moby + 0x4C);
        break;
    case 7:
        if (func_00382498(0, 1) == 0) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, D_L33_001DD588);
            }
        } else {
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, D_L33_001DD588);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 8:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, D_L33_001DD588);
        }
    /* State 8 falls through to here, with the same test. */
    case 9:
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, D_L33_001DD588);
        }
        break;
    case 10:
        if (func_00382498(0, 1) == 0) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, D_L33_001DD588);
            }
        } else {
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, D_L33_001DD588);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    }
}
/* localdecomp:end func_L33_0034EC28 */
