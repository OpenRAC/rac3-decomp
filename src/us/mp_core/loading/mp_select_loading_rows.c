#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00296AF8 (src/mp_core/loading/match_screen.c): its fields +0x6A4.. are a word lower than PAL's +0x6A8.. */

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
    char s240[0x20];
    char s260[0x20];
    char s280[0x20];
    char s2A0[0x20];
    char s2C0[0x20];
    char s2E0[0x20];
    char s300[0x20];
    char s320[0x20];
    char s340[0x20];
    char s360[0x20];
    char s380[0x20];
    char s3A0[0x20];
    char s3C0[0x20];
    char s3E0[0x20];
    char s400[0x20];
    char s420[0x20];
    u8 pad440[0x160];
    char s5A0[0x20];
    u8 pad5C0[0xE0];
    s32 f6A0;
    s32 f6A4;
    u8 f6A8;
    u8 f6A9;
    u8 f6AA;
    u8 f6AB;
    u8 f6AC;
    u8 f6AD;
    u8 f6AE;
    u8 f6AF;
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
extern MpMatchLoadingScreen mp_match_loading_screen_us;
extern void func_U_00296AE8(void);
/* localdecomp:start func_U_00296AE8 */

extern MpMatchLoadingScreen mp_match_loading_screen_us;
#include "vu0.h"
typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, bA;
    u8 pad[0x6A4 - 0xB];
    s32 f6A4;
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
extern MpTipGameSettings *D_U_002417C0_00296AF8;
__asm__(".extern D_U_002417C0_00296AF8, 16");

void func_U_00296AE8(void) {
    MpTipGameSettings *o = D_U_002417C0_00296AF8;
    switch (o->f180) {
    case 0: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->b1 = 0;
        t->b2 = 1;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F != 0;
        t->b7 = o->s194 != 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    case 1: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->b1 = 0;
        t->b2 = 0;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F != 0;
        t->b7 = o->s194 == 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    case 2: {
        MpPreviewHiddenRows *t;
        *(u8 *)&mp_match_loading_screen_us = 0;
        t = (MpPreviewHiddenRows *)&mp_match_loading_screen_us;
        t->b1 = 0;
        t->b2 = 0;
        t->b3 = t->f6A4 == 0;
        t->b4 = o->u19F != 0;
        t->b5 = o->s188 != 0;
        t->b6 = o->s18F == 0;
        t->b7 = o->s194 == 0;
        t->b8 = o->s19B == 0;
        t->b9 = o->s19A == 0;
        t->bA = o->s19C == 0;
        break;
    }
    }
}
/* localdecomp:end func_U_00296AE8 */
