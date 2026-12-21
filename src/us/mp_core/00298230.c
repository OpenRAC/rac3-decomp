#include "common.h"

/* NTSC-U version of func_00298250 (src/mp_core/loading/match_screen.c): the record at D_U_0024E9C0 has a 0x20-byte string at +0x240 (PAL 0x21), so the strings after it are one byte lower */

extern s32 D_U_00240484;
__asm__(".extern D_U_00240484, 16");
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
} G_00677FD8;
extern G_00677FD8 D_U_0024E9C0;
extern f32 D_U_00243C60;
extern f32 D_U_00243C64;
extern s32 D_U_00240480;
extern s32 D_U_00240484;
__asm__(".extern D_U_00240480, 16");
__asm__(".extern D_U_00240484, 16");
__asm__(".extern D_U_00243C60, 4");
__asm__(".extern D_U_00243C64, 4");
typedef struct {
    u8 pad0[0x174];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 f184;
    s32 f188;
} S_00679DA0;
/* localdecomp:start func_U_00298230 */
__asm__(".extern D_U_00240480, 16");
__asm__(".extern D_U_00240484, 16");
__asm__(".extern D_U_00243C60, 4");
__asm__(".extern D_U_00243C64, 4");
extern f32 D_U_00243C54;
__asm__(".extern D_U_00243C54, 4");
extern f32 D_U_00243C58;
__asm__(".extern D_U_00243C58, 4");
extern f32 D_U_00243C60;
__asm__(".extern D_U_00243C60, 4");
extern f32 D_U_00243C64;
__asm__(".extern D_U_00243C64, 4");
extern f32 D_U_00243C88;
__asm__(".extern D_U_00243C88, 4");
extern s32 D_U_00240480;
extern s32 D_U_00240484;
void func_U_00298230(void) {
    extern void func_U_00283180(unsigned long, char *, s32, f32, f32, f32);
    extern void func_U_002830C8(s32, s32, unsigned long, s32, s32);
    s32 x = (s32)(D_U_00243C64 * (f32)D_U_00240480);
    s32 w = (s32)((D_U_00243C64 + D_U_00243C58) * (f32)D_U_00240480);
    f32 top = D_U_00243C54;
    f32 h = (f32)D_U_00240484;
    s32 y;
    s32 i;
    i = 0;
    if (D_U_0024E9C0.pad0[0] == 0) {
        y = (s32)((top + D_U_00243C60 * (f32)i) * h);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s2E0, -1, (f32)x, (f32)y, D_U_00243C88);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)(D_U_0024E9C0.s40 + (D_U_0024E9C0.f0C << 5)), -1);
    }
    i = 1;
    if (D_U_0024E9C0.pad0[1] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s300, -1, (f32)x, (f32)y, D_U_00243C88);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)D_U_0024E9C0.s180, -1);
    }
    i = 2;
    if (D_U_0024E9C0.pad0[2] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s320, -1, (f32)x, (f32)y, D_U_00243C88);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)D_U_0024E9C0.s1C0, -1);
    }
    i = 3;
    if (D_U_0024E9C0.pad0[3] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s340, -1, (f32)x, (f32)y, D_U_00243C88);
        func_U_002830C8(w, y, 0x8066CCFFUL, (s32)D_U_0024E9C0.s1A0, -1);
    }
    i = 4;
    if (D_U_0024E9C0.pad0[4] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s1E0, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 5;
    if (D_U_0024E9C0.pad0[5] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s200, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 6;
    if (D_U_0024E9C0.pad0[6] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s220, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 7;
    if (D_U_0024E9C0.pad0[7] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s240, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 8;
    if (D_U_0024E9C0.pad0[8] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s260, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 9;
    if (D_U_0024E9C0.pad0[9] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s280, -1, (f32)x, (f32)y, D_U_00243C88);
    }
    i = 10;
    if (D_U_0024E9C0.pad0[10] == 0) {
        y = (s32)((D_U_00243C54 + D_U_00243C60 * (f32)i) * (f32)D_U_00240484);
        func_U_00283180(0x8066CCFFUL, D_U_0024E9C0.s2A0, -1, (f32)x, (f32)y, D_U_00243C88);
    }
}
/* localdecomp:end func_U_00298230 */
