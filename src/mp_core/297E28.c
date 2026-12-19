#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern s32 func_002980E8(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00297E28 */
__asm__(".extern D_00243A28, 4");
__asm__(".extern D_00240304, 16");
extern void func_00283030(s32, s32, s32, s32, s32, f32);
extern s32 D_00243A28[] __attribute__((section(".sdata")));
__asm__(".extern D_00243A28, 4");
extern s32 D_00240304;
extern u8 D_001A58C7[];
extern s32 D_00243AC8;
__asm__(".extern D_00243AC8, 4");
extern s32 D_00243ACC;
__asm__(".extern D_00243ACC, 4");
extern f32 D_00243AD0;
__asm__(".extern D_00243AD0, 4");

void func_00297E28(s32 *p) {
    s32 col = (D_00243AC8 << 24) | 0x66CCFF;
    D_00243AC8 += D_00243ACC * 2;
    if (D_00243AC8 < 32) { D_00243ACC = 1; } else if (D_00243AC8 > 128) { D_00243ACC = -1; }
    func_00283030(*p, (s32)(D_00243AD0 * (f32)D_00240304), col, D_00243A28[D_001A58C7[0]], -1, 1.2f);
}
/* localdecomp:end func_00297E28 */

/* localdecomp:start func_00297ED0 */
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
} G_00677FD8;
extern G_00677FD8 D_0024E7C0;
__asm__(".extern D_00240300, 16");
__asm__(".extern D_00240304, 16");
extern void func_0027EEB8(s32, s32, s32, s32, unsigned long);
extern void func_00282FC8(s32, s32, s32, s32, s32, f32);
extern f32 D_00243AE0;
__asm__(".extern D_00243AE0, 4");
extern f32 D_00243ADC;
__asm__(".extern D_00243ADC, 4");
extern f32 D_00243AE4;
__asm__(".extern D_00243AE4, 4");
extern f32 D_00243AE8;
__asm__(".extern D_00243AE8, 4");
extern f32 D_00243AEC;
__asm__(".extern D_00243AEC, 4");
extern f32 D_00243AF4;
__asm__(".extern D_00243AF4, 4");
extern f32 D_00243AF0;
__asm__(".extern D_00243AF0, 4");
extern f32 D_00243AFC;
__asm__(".extern D_00243AFC, 4");
extern f32 D_00243AF8;
__asm__(".extern D_00243AF8, 4");
extern f32 D_00243B00;
__asm__(".extern D_00243B00, 4");
extern f32 D_00243B04;
__asm__(".extern D_00243B04, 4");
extern s32 D_00240300;
extern s32 D_00240304;

void func_00297ED0(s32 n) {
    s32 i;
    s32 j;
    s32 x;
    s32 w;
    s32 y;
    for (i = 0; i < n; i++) {
        x = (s32)(D_00243AE4 * (f32)D_00240300);
        w = (s32)(D_00243AE8 * (f32)D_00240300);
        y = (s32)((D_00243ADC + (f32)i * D_00243AE0) * (f32)D_00240304);
        func_0027EEB8(y, y + 2, x, x + w, 0x332299DE);
    }
    x = (s32)(D_00243AEC * (f32)D_00240300);
    func_0027EEB8((s32)(D_00243AF0 * (f32)D_00240304), (s32)(D_00243AF4 * (f32)D_00240304), x, x + 2, 0x80808080);
    x = (s32)(D_00243AF8 * (f32)D_00240300);
    w = (s32)(D_00243AFC * (f32)D_00240300);
    for (j = 0; j < 4; j++) {
        y = (s32)((D_00243AF0 + D_00243B00 * (f32)j) * (f32)D_00240304);
        func_0027EEB8(y, y + 2, x, w, 0x80808080);
    }
    ((void (*)(s32, s32, unsigned long, char *, s32, f32))func_00282FC8)((s32)(D_00243AEC * (f32)D_00240300), (s32)(D_00243B04 * (f32)D_00240304), 0x8066CCFF, D_0024E7C0.s2C1, -1, 0.9f);
}
/* localdecomp:end func_00297ED0 */

/* localdecomp:start func_002980E8 */
typedef struct {
    u8 pad0[0x174];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
} S_00679DA0;
extern void func_00139328(u8 *);
extern void func_0019D500(s32);
extern s32 func_0027BCA0(s32);
extern u8 *D_00241640;
__asm__(".extern D_00241640, 16");
extern S_00679DA0 D_001FC6B0;

s32 func_002980E8(void) {
    u8 buf[8];
    u8 *p;
    func_00139328(buf);
    func_0019D500((buf[1] << 24 | buf[2] << 16 | buf[3] << 8 | buf[5]) ^ *(volatile s32 *)0x10000800 /* T0_COUNT */);
    p = D_00241640;
    switch (*(s32 *)(p + 0x180)) {
    case 0:
        if (*(s8 *)(p + 0x196) == 0) {
            if (D_001FC6B0.f174 == 0) {
                D_001FC6B0.f174 = 1;
                return 0x18DE;
            }
        } else {
            if (D_001FC6B0.f178 == 0) {
                D_001FC6B0.f178 = 1;
                return 0x18DF;
            }
        }
        break;
    case 1:
        if (*(s8 *)(p + 0x196) == 0) {
            if (D_001FC6B0.f17C == 0) {
                D_001FC6B0.f17C = 1;
                return 0x18E0;
            }
        } else {
            if (D_001FC6B0.f180 == 0) {
                D_001FC6B0.f180 = 1;
                return 0x18E1;
            }
        }
        break;
    case 2:
        if (*(s8 *)(p + 0x197) != 0) {
            if (D_001FC6B0.f184 == 0) {
                D_001FC6B0.f184 = 1;
                return 0x18E2;
            }
        } else {
            if (D_001FC6B0.f188 == 0) {
                D_001FC6B0.f188 = 1;
                return 0x18E3;
            }
        }
        break;
    }
    return func_0027BCA0(0x24) + 0x18E4;
}
/* localdecomp:end func_002980E8 */

/* localdecomp:start func_00298250 */
__asm__(".extern D_00240300, 16");
__asm__(".extern D_00240304, 16");
__asm__(".extern D_00243AE0, 4");
__asm__(".extern D_00243AE4, 4");
extern f32 D_00243AD4;
__asm__(".extern D_00243AD4, 4");
extern f32 D_00243AD8;
__asm__(".extern D_00243AD8, 4");
extern f32 D_00243AE0;
__asm__(".extern D_00243AE0, 4");
extern f32 D_00243AE4;
__asm__(".extern D_00243AE4, 4");
extern f32 D_00243B08;
__asm__(".extern D_00243B08, 4");
extern s32 D_00240300;
extern s32 D_00240304;
void func_00298250(void) {
    extern void func_00283148(unsigned long, char *, s32, f32, f32, f32);
    extern void func_00283090(s32, s32, unsigned long, s32, s32);
    s32 x = (s32)(D_00243AE4 * (f32)D_00240300);
    s32 w = (s32)((D_00243AE4 + D_00243AD8) * (f32)D_00240300);
    f32 top = D_00243AD4;
    f32 h = (f32)D_00240304;
    s32 y;
    s32 i;
    i = 0;
    if (D_0024E7C0.pad0[0] == 0) {
        y = (s32)((top + D_00243AE0 * (f32)i) * h);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s2E1, -1, (f32)x, (f32)y, D_00243B08);
        func_00283090(w, y, 0x8066CCFFUL, (s32)(D_0024E7C0.s40 + (D_0024E7C0.f0C << 5)), -1);
    }
    i = 1;
    if (D_0024E7C0.pad0[1] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s301, -1, (f32)x, (f32)y, D_00243B08);
        func_00283090(w, y, 0x8066CCFFUL, (s32)D_0024E7C0.s180, -1);
    }
    i = 2;
    if (D_0024E7C0.pad0[2] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s321, -1, (f32)x, (f32)y, D_00243B08);
        func_00283090(w, y, 0x8066CCFFUL, (s32)D_0024E7C0.s1C0, -1);
    }
    i = 3;
    if (D_0024E7C0.pad0[3] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s341, -1, (f32)x, (f32)y, D_00243B08);
        func_00283090(w, y, 0x8066CCFFUL, (s32)D_0024E7C0.s1A0, -1);
    }
    i = 4;
    if (D_0024E7C0.pad0[4] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s1E0, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 5;
    if (D_0024E7C0.pad0[5] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s200, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 6;
    if (D_0024E7C0.pad0[6] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s220, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 7;
    if (D_0024E7C0.pad0[7] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s240, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 8;
    if (D_0024E7C0.pad0[8] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s261, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 9;
    if (D_0024E7C0.pad0[9] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s281, -1, (f32)x, (f32)y, D_00243B08);
    }
    i = 10;
    if (D_0024E7C0.pad0[10] == 0) {
        y = (s32)((D_00243AD4 + D_00243AE0 * (f32)i) * (f32)D_00240304);
        func_00283148(0x8066CCFFUL, D_0024E7C0.s2A1, -1, (f32)x, (f32)y, D_00243B08);
    }
}
/* localdecomp:end func_00298250 */
