#include "common.h"

typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Vt_003E54F8;

/* localdecomp:start func_L26_003E5178 */
s32 func_L26_003E5218(s32, s32);
f32 func_L01_0040E548(void *, void *);
void func_L01_004472C0(void *);
s32 func_L26_003E5330(void *, s32);
extern u8 D_L26_001E2840[];

/* Update: runs set-up in state 0, then hit handling; while the moby is drawn and within 32 units
   of the point at D_L26_001E2840 it also probes the ground under it. */
void func_L26_003E5178(void *moby) {
    s32 pvars;

    pvars = *(s32 *)((u8 *)moby + 0x68);
    if ((((*(u8 *)((u8 *)moby + 0x20)) != 0) || (func_L26_003E5218((s32) moby, pvars) != 0)) && (func_L26_003E5330(moby, pvars) != 0) && ((*(u8 *)((u8 *)moby + 0x31)) != 0) && (func_L01_0040E548(D_L26_001E2840, moby + 0x10) < 1024.0f)) {
        func_L01_004472C0(moby);
        *(s8 *)((u8 *)moby + 0x6F) = 0x1E;
    }
}
/* localdecomp:end func_L26_003E5178 */

/* localdecomp:start func_L26_003E5218 */
typedef struct { u8 p0[0x30]; f32 f30; s16 h34; u8 p36[2]; u8 b38; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; u8 p40[4]; u8 b44; u8 p45[0x3C]; u8 b81; u8 p82[0x36]; u8 bB8; u8 pB9[0xF]; f32 fC8; f32 fCC; u8 pD0[0x17]; u8 bE7; u8 pE8[0x48]; s32 f130; u8 p134[0xA]; u8 b13E; } S_5218_O;
extern Vt_003E54F8 *func_L01_0043B548(s32 a0, s32 a1);
extern s32 func_00382498(s32, s32);
extern void func_003C3A10(s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Sets up the pvars (health defaults to 100) and returns 1 after entering state 1. If
   pvars+0x130 is positive it instead hands over to the class 0x19E1 handler with a random
   starting frame and returns 0. */
s32 func_L26_003E5218(s32 moby_addr, s32 pvars_addr) {
    u8 *moby = (u8 *)moby_addr;
    S_5218_O *pvars = (S_5218_O *)pvars_addr;
    Vt_003E54F8 *handler;
    s32 frame;
    pvars->bB8 = 0xFF;
    pvars->b81 = 0xFF;
    pvars->bE7 = 1;
    pvars->fC8 = 1.0f;
    pvars->fCC = 1.0f;
    if (pvars->h34 == 0) pvars->h34 = 100;
    pvars->f30 = (f32)pvars->h34;
    pvars->b3E = 1;
    pvars->b3F = 0;
    pvars->b39 = 0;
    pvars->b38 = 2;
    if (pvars->b44 == 0) pvars->b44 = 10;
    if (pvars->f130 > 0) {
        handler = func_L01_0043B548(0x19E1, 0x6C);
        pvars->f130 = -1;
        frame = func_00382498(0, 6);
        func_003C3A10(moby_addr, 0, frame, 0);
        pvars->b13E = 2;
        handler->f0(moby);
        return 0;
    }
    func_L01_004450F0(moby, 1, -1);
    return 1;
}
/* localdecomp:end func_L26_003E5218 */

/* localdecomp:start func_L26_003E5330 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3E5330;
typedef struct {
    char _p0[0x44];
    u8 f44;
} A_3E5330;

extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L26_003E54F8(u8 *arg0, s32 arg1);
extern u8 D_L26_001D6700[] __attribute__((section(".sdata")));

/* Runs the shared enemy hit reaction; on a killing reaction (4 or 5) it throws debris and an
   explosion, plays a sound, counts the kill and hands the moby on to func_L26_003E54F8. Returns
   0 if it died, else 1. */
s32 func_L26_003E5330(void *moby, s32 pvars_addr) {
    A_3E5330 *pvars = (A_3E5330 *)pvars_addr;
    V4_3E5330 pos;
    s32 reaction;

    reaction = func_L01_00452FB0(moby, (u8 *)pvars + 0x70, 0, 0, 0);
    if ((u32)(reaction - 4) < 2) {
        func_003C2F58(moby, 0, &pos);
        func_L01_00451FE0(moby, 0x3FFF, D_L26_001D6700, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        func_L01_003303B8((u8 *)&pos, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 4, 2.5f, 30.0f, (f32)pvars->f44, 15.0f,
                          0, 1, 1, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003A52A0(0, 0, moby);
        func_L01_004443E8(moby, 0, 3);
        func_L26_003E54F8(moby, 1);
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L26_003E5330 */

/* localdecomp:start func_L26_003E54F8 */
extern Vt_003E54F8 *func_L01_0043B548(s32 a0, s32 a1);
extern void func_003C2880(u8 *a0);

/* If pvars+0x130 is set, calls the class 0x19E1 handler's first method (and its second when the
   flag is set); otherwise removes the moby. */
void func_L26_003E54F8(u8 *moby, s32 also_second) {
    Vt_003E54F8 *handler;
    if (*(s32 *)(*(u8 **)(moby + 104) + 304) != 0) {
        handler = func_L01_0043B548(6625, 108);
        handler->f0(moby);
        if (also_second != 0) {
            handler->f4(moby);
        }
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L26_003E54F8 */

/* localdecomp:start func_L26_003E5578 */
s32 func_00382498(s32, s32);
void func_003C3A10(s32, s32, s32, s32);

/* Blends the moby to animation 0 starting at a random frame from 0 to 6. */
void func_L26_003E5578(s32 moby) {
    func_003C3A10(moby, 0, func_00382498(0, 6), 0);
}
/* localdecomp:end func_L26_003E5578 */
