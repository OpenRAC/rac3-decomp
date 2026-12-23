#include "common.h"
#include "names/us/mp_core.h"

/* NTSC-U version of func_00296320 (src/mp_core/loading/match_screen.c): 12 -> 15; the record `mp_match_loading_screen_us` laid out as NTSC-U has it (a 0x20-byte string at +0x240 where PAL has 0x21 bytes, the fields from PAL +0x6A4 four bytes lower) */

/* localdecomp:start func_U_00296310 */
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
extern MpLoadingMatchSettings *D_U_002417C0;
extern MpLoadingNetworkState D_U_001A5E50;
extern s32 D_U_002407AC[2];
extern char D_U_00243BD0[];
extern char D_U_00243BD8[];
extern char D_U_00243BE0[];
extern char D_U_00243BE8[];
extern char *func_U_0027B958_00296320(s32);
extern s32 func_U_001206F4_00296320(char *, const char *);
extern s32 func_U_00120048(char *, char *, ...);
extern void func_U_00296AE8(void);
extern s32 func_U_002980C8(void);
extern s32 func_U_00298A70();

s32 func_U_00296310(void) {
    MpMatchLoadingScreen *g;
    func_U_00294A48(0, 0);
    g = &mp_match_loading_screen_us;
    g->f24 = 0.0f;
    g->f10 = 0xF;
    g->f20 = -4.0f;
    g->f38 = g->f24;
    g->f34 = g->f24;
    g->f30 = g->f24;
    g->f28 = 0;
    g->f14 = 0;
    g->f6A4 = 0;
    g->f0C = D_U_002417C0->f17C % 10;
    func_U_001206F4_00296320(g->s40, func_U_0027B958_00296320(0xBB1));
    func_U_001206F4_00296320(g->s60, func_U_0027B958_00296320(0xBB2));
    func_U_001206F4_00296320(g->s80, func_U_0027B958_00296320(0xDA));
    func_U_001206F4_00296320(g->sA0, func_U_0027B958_00296320(0xBB4));
    func_U_001206F4_00296320(g->sC0, func_U_0027B958_00296320(0xD8));
    func_U_001206F4_00296320(g->sE0, func_U_0027B958_00296320(0xD4));
    func_U_001206F4_00296320(g->s100, func_U_0027B958_00296320(0x18C4));
    func_U_001206F4_00296320(g->s120, func_U_0027B958_00296320(0x18C5));
    func_U_001206F4_00296320(g->s140, func_U_0027B958_00296320(0x18C6));
    func_U_001206F4_00296320(g->s160, func_U_0027B958_00296320(0x18C7));
    func_U_001206F4_00296320(g->s2C0, func_U_0027B958_00296320(0x116D));
    func_U_001206F4_00296320(g->s2E0, func_U_0027B958_00296320(0xFE9));
    func_U_001206F4_00296320(g->s300, func_U_0027B958_00296320(0xFEA));
    if (D_U_002417C0->f180 == 1) {
        func_U_001206F4_00296320(g->s320, func_U_0027B958_00296320(0x1656));
    } else {
        func_U_001206F4_00296320(g->s320, func_U_0027B958_00296320(0xF52));
    }
    func_U_001206F4_00296320(mp_match_loading_screen_us.s340, func_U_0027B958_00296320(0x10E7));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s360, func_U_0027B958_00296320(0x1642));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s380, func_U_0027B958_00296320(0x1673));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s3A0, func_U_0027B958_00296320(0xF37));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s3C0, func_U_0027B958_00296320(0x17F0));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s3E0, func_U_0027B958_00296320(0x17F1));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s400, func_U_0027B958_00296320(0x1931));
    func_U_001206F4_00296320(mp_match_loading_screen_us.s420, func_U_0027B958_00296320(0x17F2));
    switch (D_U_002417C0->f180) {
    case 0:
        if (D_U_002417C0->f196 == 0) {
            func_U_00120048(mp_match_loading_screen_us.s180, D_U_00243BD0, func_U_0027B958_00296320(0x1024), func_U_0027B958_00296320(0x1658));
        } else {
            func_U_00120048(mp_match_loading_screen_us.s180, D_U_00243BD0, func_U_0027B958_00296320(0x1024), func_U_0027B958_00296320(0x18B6));
        }
        break;
    case 1:
        if (D_U_002417C0->f196 == 0) {
            func_U_00120048(mp_match_loading_screen_us.s180, D_U_00243BD0, func_U_0027B958_00296320(0x10E2), func_U_0027B958_00296320(0x1658));
        } else {
            func_U_00120048(mp_match_loading_screen_us.s180, D_U_00243BD0, func_U_0027B958_00296320(0x10E2), func_U_0027B958_00296320(0x1659));
        }
        if (D_U_002417C0->f198 == 0) {
            func_U_00120048(mp_match_loading_screen_us.s1C0, D_U_00243BE0, func_U_0027B958_00296320(0x1657));
        } else {
            func_U_00120048(mp_match_loading_screen_us.s1C0, D_U_00243BD8, D_U_002417C0->f198);
        }
        break;
    case 2:
        func_U_001206F4_00296320(mp_match_loading_screen_us.s180, func_U_0027B958_00296320(0x1026));
        if (D_U_002417C0->f197 != 0) {
            func_U_00120048(mp_match_loading_screen_us.s1C0, D_U_00243BD8, D_U_002417C0->f197);
        } else {
            func_U_001206F4_00296320(mp_match_loading_screen_us.s1C0, func_U_0027B958_00296320(0x1328));
        }
        break;
    }
    if (D_U_002417C0->f19F != 0) {
        func_U_00120048(mp_match_loading_screen_us.s1E0, D_U_00243BE8, func_U_0027B958_00296320(0x1642), func_U_0027B958_00296320(0xF3E));
    } else {
        func_U_00120048(mp_match_loading_screen_us.s1E0, D_U_00243BE8, func_U_0027B958_00296320(0x1642), func_U_0027B958_00296320(0xF3F));
    }
    if (D_U_002417C0->f188 != 0) {
        func_U_00120048(mp_match_loading_screen_us.s200, func_U_0027B958_00296320(0x1673));
    } else {
        func_U_00120048(mp_match_loading_screen_us.s200, func_U_0027B958_00296320(0x1674));
    }
    if (D_U_002417C0->f18F != 0) {
        func_U_00120048(mp_match_loading_screen_us.s220, func_U_0027B958_00296320(0x192E));
    } else {
        func_U_00120048(mp_match_loading_screen_us.s220, func_U_0027B958_00296320(0x192D));
    }
    if (D_U_002417C0->f194 != 0) {
        func_U_00120048(mp_match_loading_screen_us.s240, func_U_0027B958_00296320(0x1933));
    } else {
        func_U_00120048(mp_match_loading_screen_us.s240, func_U_0027B958_00296320(0x1934));
    }
    if (D_U_002417C0->f19B != 0) {
        func_U_00120048(mp_match_loading_screen_us.s260, func_U_0027B958_00296320(0x17F1));
    }
    if (D_U_002417C0->f19A != 0) {
        func_U_00120048(mp_match_loading_screen_us.s280, func_U_0027B958_00296320(0x1931));
    }
    if (D_U_002417C0->f19C != 0) {
        func_U_00120048(mp_match_loading_screen_us.s2A0, func_U_0027B958_00296320(0x192F));
    }
    mp_match_loading_screen_us.f6A4 = 0;
    if (D_U_001A5E50.f170 == 0) {
        mp_match_loading_screen_us.f6A4 = (D_U_001A5E50.f604 & 7) * 5;
    } else {
        mp_match_loading_screen_us.f6A4 = D_U_002407AC[1];
    }
    if (mp_match_loading_screen_us.f6A4 != 0) {
        func_U_00120048(mp_match_loading_screen_us.s1A0, func_U_0027B958_00296320(0x116B), mp_match_loading_screen_us.f6A4);
    } else {
        func_U_00120048(mp_match_loading_screen_us.s1A0, func_U_0027B958_00296320(0xF3F));
    }
    func_U_00296AE8();
    mp_match_loading_screen_us.f6A0 = func_U_002980C8();
    func_U_001206F4_00296320(mp_match_loading_screen_us.s5A0, func_U_0027B958_00296320(mp_match_loading_screen_us.f6A0));
    mp_match_loading_screen_us.f6A8 = func_U_00298A70(3);
    mp_match_loading_screen_us.f6A9 = func_U_00298A70(1);
    mp_match_loading_screen_us.f6AA = func_U_00298A70(2);
    mp_match_loading_screen_us.f6AB = func_U_00298A70(4);
    mp_match_loading_screen_us.f6AC = func_U_00298A70(5);
    mp_match_loading_screen_us.f6AD = func_U_00298A70(6);
    mp_match_loading_screen_us.f6AE = func_U_00298A70(9);
    mp_match_loading_screen_us.f6AF = func_U_00298A70(7);
    return 1;
}
/* localdecomp:end func_U_00296310 */
