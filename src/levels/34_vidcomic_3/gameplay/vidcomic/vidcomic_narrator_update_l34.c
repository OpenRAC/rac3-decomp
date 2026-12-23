#include "common.h"

typedef struct {
    u8 pad0[0x80];
    s32 f80;
} Sub_003BEF28;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x47];
    Sub_003BEF28 *f68;
} Obj_003BEF28;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x6C - 0x28];
    s32 f6C;
    u8 pad70[0x94 - 0x70];
    s32 f94;
} Glob_003BEF28;

typedef struct { u8 pad0[0x70]; s16 f70; u8 pad72[4]; s16 f76; u8 pad78[0x20]; s16 f98; u8 pad9A[4]; s16 f9E; } S_L34_003BEFF8_g;

/* localdecomp:start func_L34_003BEF28 */
extern Glob_003BEF28 D_001CCFD0[];
extern void func_L34_003BEFC0(Obj_003BEF28 *);
extern void func_L01_004450F0(Obj_003BEF28 *, s32, s32);
extern void func_L34_003BEFF8(Obj_003BEF28 *);
extern void func_L34_003BF080(Obj_003BEF28 *);

/* Update of the level's voice line moby: sets itself up in state 0, picks the next line to play
   while the voice stream is idle and none is pending, and then watches the stream. */
void func_L34_003BEF28(Obj_003BEF28 *moby) {
    Sub_003BEF28 *pvars = moby->f68;

    if (moby->f20 == 0) {
        func_L34_003BEFC0(moby);
        func_L01_004450F0(moby, 1, -1);
    }
    if (D_001CCFD0[0].f6C == 0 && D_001CCFD0[0].f24 == -1 && D_001CCFD0[0].f94 == 0 && pvars->f80 == 0) {
        func_L34_003BF080(moby);
    }
    func_L34_003BEFF8(moby);
}
/* localdecomp:end func_L34_003BEF28 */

/* localdecomp:start func_L34_003BEFC0 */
/* Clears the voice line moby's pending flag and its record of which lines have played. */
void func_L34_003BEFC0(Obj_003BEF28 *moby) {
    u8 *pvars = (u8 *)moby->f68;

    *(u8 *)((u8 *)moby + 0x30) = 0xFF;
    *(s32 *)(pvars + 0x60) = 0;
    *(s32 *)(pvars + 0x64) = 0;
    *(s32 *)(pvars + 0x68) = 0;
    *(s32 *)(pvars + 0x6C) = 0;
    *(s32 *)(pvars + 0x70) = 0;
    *(s32 *)(pvars + 0x74) = 0;
    *(s32 *)(pvars + 0x78) = 0;
    *(s32 *)(pvars + 0x7C) = 0;
    *(s32 *)(pvars + 0x80) = 0;
}
/* localdecomp:end func_L34_003BEFC0 */

/* localdecomp:start func_L34_003BEFF8 */
extern void func_003A1798(void);
extern S_L34_003BEFF8_g D_001CCFD0_003BEFF8;

/* Clears the pending flag once the voice stream is busy with a sound numbered 7000 or higher,
   and starts a preloaded voice line when one is waiting and ready. */
void func_L34_003BEFF8(Obj_003BEF28 *moby) {
    Sub_003BEF28 *pvars = moby->f68;

    if (D_001CCFD0_003BEFF8.f70 >= 7000) {
        if (pvars->f80 != 0) {
            pvars->f80 = 0;
        }
    }
    if (D_001CCFD0_003BEFF8.f76 == 0 && D_001CCFD0_003BEFF8.f9E == 3 && D_001CCFD0_003BEFF8.f98 < 7000) {
        func_003A1798();
        pvars->f80 = 0;
    }
}
/* localdecomp:end func_L34_003BEFF8 */

/* localdecomp:start func_L34_003BF080 */
typedef struct {
    s32 lines[13];
    u8 pad34[0x40 - 0x34];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 line_pending;
} S_003BF080;

typedef struct {
    u8 pad0[0x1B38];
    union {
        u32 w;
        u8 b;
    } f1B38;
    u8 pad1B3C[0x2850 - 0x1B3C];
    s32 f2850;
} G_003BF080;

extern G_003BF080 D_001A4BE0;
extern u8 D_001A4C60[];
extern u8 *D_001DF79C;
extern f32 D_L34_001DEE10;
extern s32 func_00382380(void *, s32, s32);
extern void func_003A2B68(s32, s32);
extern s32 func_L30_0034CA78(void);

/* Requests at most one voice line that is due, checking in order: entering various cuboids, a
   watched moby reaching state 2, follow-ups to earlier lines, and a low value of the hero's word
   at +0x2850 (probably health). Each plays once. */
void func_L34_003BF080(Obj_003BEF28 *moby) {
    S_003BF080 *pvars = (S_003BF080 *)moby->f68;
    f32 fraction;

    if (pvars->f60 == 0 && pvars->f50 != -1 && func_00382380(D_001A4C60, pvars->f50, 0)) {
        pvars->f60 = 1;
        func_003A2B68((pvars->lines[0] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if ((D_001A4BE0.f1B38.b ^ 1) & 1) {
        D_001A4BE0.f1B38.w |= 1;
        func_003A2B68((pvars->lines[1] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f78 == 0 && pvars->f58 != -1 && D_001DF79C[(pvars->f58 << 8) + 0x20] == 2) {
        pvars->f78 = 1;
        func_003A2B68((pvars->lines[2] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f78 == 1) {
        pvars->f78 = 2;
        func_003A2B68((pvars->lines[3] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f78 == 2 && func_00382380(D_001A4C60, pvars->f5C, 0)) {
        pvars->f78++;
        func_003A2B68((pvars->lines[3] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f64 == 0 && pvars->f4C != -1 && func_00382380(D_001A4C60, pvars->f4C, 0)) {
        pvars->f64 = 1;
        func_003A2B68((pvars->lines[5] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f7C == 0 && pvars->f48 != -1 && func_00382380(D_001A4C60, pvars->f48, 0)) {
        pvars->f7C++;
        func_003A2B68((pvars->lines[6] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f7C == 1) {
        pvars->f7C = 2;
        func_003A2B68((pvars->lines[7] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f7C == 2) {
        pvars->f7C = 3;
        func_003A2B68((pvars->lines[8] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f68 == 0 && pvars->f40 != -1 && func_00382380(D_001A4C60, pvars->f40, 0)) {
        pvars->f68 = 1;
        func_003A2B68((pvars->lines[9] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f6C == 0 && pvars->f44 != -1 && func_00382380(D_001A4C60, pvars->f44, 0)) {
        pvars->f6C = 1;
        func_003A2B68((pvars->lines[10] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    fraction = (f32)D_001A4BE0.f2850 / ((f32)func_L30_0034CA78() * 20.0f + 100.0f);
    if (pvars->f70 == 0 && fraction < D_L34_001DEE10) {
        pvars->f70 = 1;
        func_003A2B68((pvars->lines[11] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->f74 == 0 && pvars->f54 != -1 && func_00382380(D_001A4C60, pvars->f54, 0)) {
        pvars->f74 = 1;
        func_003A2B68((pvars->lines[12] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
    }
}
/* localdecomp:end func_L34_003BF080 */
