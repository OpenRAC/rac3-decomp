#include "common.h"

typedef struct { u8 pad[4]; s16 f4; u8 pad6[0x76 - 6]; s16 f76; u8 pad78[0x98 - 0x78]; s16 f98; u8 pad9A[4]; s16 f9E; } S_001CCFD0_003AFF18;

typedef struct { u8 pad[0x13C]; s32 f13C; s32 f140; u8 pad144[0x30C-0x144]; s32 f30C; } P_003AF450;
typedef struct { u8 pad0[0x20]; u8 f20; u8 pad21[0x10]; u8 f31; u8 pad32[2]; u16 f34; u8 pad36[0x43-0x36]; u8 f43; u8 pad44[0x60-0x44]; u8 f60; u8 pad61[7];  P_003AF450 *f68; } S_003AF450;

/* localdecomp:start func_L03_003AF410 */
/* Returns the animation that goes with the queued state at pvars+0x13C (4 for state 4, 3 for
   state 6), or -1. */
s32 func_L03_003AF410(void *moby) {
    s32 queued_state;

    queued_state = *(s32 *)((u8 *)((*(void **)((u8 *)moby + 0x68))) + 0x13C);
    switch (queued_state) {                              /* irregular */
    case 4:
        return 4;
    case 6:
        return 3;
    default:
        return -1;
    }
}
/* localdecomp:end func_L03_003AF410 */

/* localdecomp:start func_L03_003AF450 */
extern u8 D_00142700_003AF450[]; extern u8 D_00142CBE_003AF450[];
__asm__(".extern D_00142700_003AF450, 16");
__asm__(".extern D_00142CBE_003AF450, 16");
s32 func_L01_004BA800();
void func_003C3A10();
void func_L01_004450F0();
void func_003C2880();
void func_L03_003AFD48();
s32 func_L01_004561B8();
s32 func_00382498();
s32 func_0038CAD0();
void func_L03_003B0290();
void func_L03_003AF848();
void func_L03_003AF7F0();
s32 func_L03_003AF410();
/* Update for a crew member on the ship: hidden during cutscenes, removed on state 0 unless a
   progress flag is set. Runs idle fidgets and gestures (state 3 is the transition into the
   queued one), then the chatter director, head look and seating. */
void func_L03_003AF450(S_003AF450 *moby) {
    P_003AF450 *pvars = moby->f68;
    if (func_L01_004BA800(moby)) {
        moby->f31 = 0;
        moby->f34 |= 1;
        return;
    }
    if (D_00142700_003AF450[0] == 0) {
        moby->f31 = 1;
        moby->f34 &= 0xFFFE;
    }
    switch (moby->f20) {
    case 0:
        if (D_00142CBE_003AF450[0] != 0) {
            if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 8);
            func_L01_004450F0(moby, 1, -1);
        } else {
            func_003C2880(moby);
            return;
        }
        func_L03_003AFD48(moby);
        break;
    case 1:
        if (func_L01_004561B8(moby)) {
            pvars->f140 = 0;
            if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 8);
            pvars->f30C = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
        }
        if (func_0038CAD0(&pvars->f30C)) {
            pvars->f30C = (func_00382498(0x226, 0x352) * 5 + 2) / 6;
            if (moby->f43 != 1) func_003C3A10(moby, 1, 0, 0x11);
        }
        if (((u8 *)moby)[0x60] & 2) {
            if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 0x11);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            pvars->f140 = 0;
            if (moby->f43 != 2) func_003C3A10(moby, 2, 0, 8);
        } else if (((u8 *)moby)[0x60] & 2) {
            pvars->f140 = 1;
            func_L01_004450F0(moby, pvars->f13C, -1);
            if (moby->f43 != func_L03_003AF410(moby)) func_003C3A10(moby, func_L03_003AF410(moby), 0, 8);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby)) {
            if (moby->f43 != 3) func_003C3A10(moby, 3, 0, 8);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            if (moby->f43 != 4) func_003C3A10(moby, 4, 0, 8);
        }
        if (moby->f60 & 2) {
            if (moby->f43 != 7) func_003C3A10(moby, 7, 0, 8);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby)) {
            if (moby->f43 != 5) func_003C3A10(moby, 5, 0, 8);
        }
        if (moby->f60 & 2) {
            if (moby->f43 != 7) func_003C3A10(moby, 7, 0, 8);
        }
        break;
    case 7:
        if (func_L01_004561B8(moby)) {
            if (moby->f43 != 7) func_003C3A10(moby, 7, 0, 8);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            if (moby->f43 != 8) func_003C3A10(moby, 8, 0, 8);
            pvars->f140 = 0;
        } else if (((u8 *)moby)[0x60] & 2) {
            if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 8);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    func_L03_003B0290(moby);
    func_L03_003AF848(moby);
    func_L03_003AF7F0(moby);
}
/* localdecomp:end func_L03_003AF450 */
