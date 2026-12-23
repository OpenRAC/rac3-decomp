#include "common.h"

/* NTSC-U version of func_00296C40 (src/mp_core/loading/match_screen.c): 25 -> 30 (also 25.0f -> 30.0f); 250 -> 300 */

void func_U_00294A48(s32, s32);
typedef struct {
    u8 pad0[0xC];
    s32 f0C;
    s32 f10;
    s32 f14;
    u8 pad18[8];
    f32 f20;
    f32 f24;
    s32 f28;
    u8 pad2C[4];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3C[4];
    char s40[0x20];
    char s60[0x20];
    char s80[0x20];
    char sA0[0x20];
    char sC0[0x20];
    char sE0[0x20];
    char s100[0x20];
    char s120[0x20];
    char s140[0x20];
    char s160[0x20];
    char s180[0x20];
    char s1A0[0x20];
    char s1C0[0x20];
    char s1E0[0x20];
    char s200[0x20];
    char s220[0x20];
    char s240[0x21];
    char s261[0x20];
    char s281[0x20];
    char s2A1[0x20];
    char s2C1[0x20];
    char s2E1[0x20];
    char s301[0x20];
    char s321[0x20];
    char s341[0x20];
    char s361[0x20];
    char s381[0x20];
    char s3A1[0x20];
    char s3C1[0x20];
    char s3E1[0x20];
    char s401[0x20];
    char s421[0x20];
    u8 pad441[0x160];
    char s5A1[0x20];
    u8 pad5C1[0xE3];
    s32 f6A4;
    s32 f6A8;
    u8 f6AC;
    u8 f6AD;
    u8 f6AE;
    u8 f6AF;
    u8 f6B0;
    u8 f6B1;
    u8 f6B2;
    u8 f6B3;
} MpMatchLoadingScreen;
typedef struct {
    u8 pad0[0x17C];
    s16 f17C;
    u8 pad17E[2];
    s32 f180;
    u8 pad184[4];
    s8 f188;
    u8 pad189[6];
    s8 f18F;
    u8 pad190[4];
    s8 f194;
    u8 pad195[1];
    s8 f196;
    s8 f197;
    s8 f198;
    u8 pad199[1];
    s8 f19A;
    s8 f19B;
    s8 f19C;
    u8 pad19D[2];
    u8 f19F;
} MpLoadingMatchSettings;
typedef struct {
    u8 pad0[0x170];
    s32 f170;
    u8 pad174[0x604 - 0x174];
    s32 f604;
} MpLoadingNetworkState;
#include "vu0.h"
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, bA;
    u8 pad[0x6A8 - 0xB];
    s32 f6A8;
} MpPreviewHiddenRows;
typedef struct {
    u8 pad0[0x180];
    s32 f180;
    s8 s184[4];
    s8 s188;
    u8 pad189[6];
    s8 s18F;
    u8 pad190[4];
    s8 s194;
    u8 pad195[5];
    s8 s19A;
    s8 s19B;
    s8 s19C;
    u8 pad19D[2];
    u8 u19F;
} MpTipGameSettings;
/* localdecomp:start func_U_00296C30 */
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} MpLoadingFade;
extern s32 func_U_002800C8(void *);
extern void func_U_00295CA0(f32);
extern MpLoadingFade D_U_0024E9C0_00296C40;

s32 func_U_00296C30(s32 a0) {
    MpLoadingFade *d = &D_U_0024E9C0_00296C40;
    s32 r = 0;
    switch (d->f14) {
    case 0:
        if (func_U_002800C8(&d->f10)) {
            d->f14 = 1;
            d->f10 = 30;
        }
        func_U_00295CA0(1.0f);
        break;
    case 1:
        if (func_U_002800C8(&d->f10)) {
            d->f14 = 2;
            d->f10 = 300;
        }
        func_U_00295CA0((f32)d->f10 / 30.0f);
        break;
    case 2:
        if (func_U_002800C8(&d->f10)) {
            d->f14 = 3;
            d->f10 = 30;
        }
        func_U_00295CA0(0.0f);
        break;
    case 3:
        if (a0 != 0) {
            if (func_U_002800C8(&d->f10)) {
                r = 1;
            }
        }
        func_U_00295CA0(1.0f - (f32)d->f10 / 30.0f);
        break;
    }
    return r;
}
/* localdecomp:end func_U_00296C30 */
