#include "common.h"

/* NTSC-U version of func_00299C88 (src/mp_core/card/prompt.c): text ids 0x196, 0x199 (the second), 0x19C, 0x19E and 0x1A0 one lower; two messages print the strings D_U_00243D88 and D_U_00243DA0 where PAL prints texts 0x199 and 0x1A2 */

extern void func_U_00299C68(void);

/* localdecomp:start func_U_00299C68 */
extern s32 D_U_00240578;
typedef struct { s32 w; s32 h; s32 x; s32 y; } Scr_00299C88;
extern Scr_00299C88 D_U_00240480 __attribute__((section(".sdata")));
extern u8 D_U_00241F2C;
extern u8 D_U_002446F0;
extern char D_U_00243D70[];
extern char D_U_00243D78[];
extern char D_U_00243D88[];
extern char D_U_00243DA0[];
extern char D_U_0024F070[];
extern u8 D_U_00241F2D;
extern char *func_U_0027B958(s32);
extern s32 func_U_00120048(char *, char *, ...);
extern void func_U_00281280(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
void func_U_00299C68(void) {
    char *a = D_U_00243D70;
    char *b = 0;
    s32 ok = 1;
    char *c = 0;
    switch (D_U_00240578) {
    case 8:
        b = func_U_0027B958(0x8E3);
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x1A3);
        break;
    case 14:
        if (D_U_002446F0 != 0) {
            a = func_U_0027B958(0x195);
            b = func_U_0027B958(0x11E8);
            break;
        }
    case 15:
        b = func_U_0027B958(0x8E3);
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x19F);
        break;
    case 12: case 13: case 31: case 32:
        a = func_U_0027B958(0x1AF);
        break;
    case 9: case 10:
        a = func_U_0027B958(0x1AD);
        break;
    case 16: case 17:
        a = func_U_0027B958(0x1AE);
        break;
    case 25: case 29:
        a = func_U_0027B958(0x1AB);
        break;
    case 23: case 30:
        a = func_U_0027B958(0x1AC);
        break;
    case 19:
        a = func_U_0027B958(0x1B0);
        b = func_U_0027B958(0x8DE);
        break;
    case 20:
        a = func_U_0027B958(0x1B2);
        b = func_U_0027B958(0x8DE);
        break;
    case 3:
        a = func_U_0027B958(0x194);
        break;
    case 21:
        if (D_U_002446F0 != 0) {
            a = func_U_0027B958(0x195);
            b = func_U_0027B958(0x11E8);
            break;
        }
        if (D_U_00241F2C != 0) {
            func_U_00120048(D_U_0024F070, D_U_00243D78, D_U_00243D88, 1, 1, func_U_0027B958(0x19A));
            a = D_U_0024F070;
            b = func_U_0027B958(0x8E2);
            c = func_U_0027B958(0x8DF);
        } else {
            a = func_U_0027B958(0x198);
            b = func_U_0027B958(0x11E8);
        }
        break;
    case 24:
        a = func_U_0027B958(0x1B2);
        b = func_U_0027B958(0x8DE);
        break;
    case 22:
        a = func_U_0027B958(0x1B1);
        b = func_U_0027B958(0x8DE);
        break;
    case 27:
        b = func_U_0027B958(0x8E2);
        c = func_U_0027B958(0x8DF);
        func_U_00120048(D_U_0024F070, D_U_00243D78, D_U_00243DA0, 1, 1, func_U_0027B958(0x11E8));
        a = D_U_0024F070;
        break;
    case 26:
        b = func_U_0027B958(0x8E2);
        c = func_U_0027B958(0x8DF);
        a = func_U_0027B958(0x1A5);
        break;
    case 4: case 5: case 6:
        if (D_U_00241F2C != 0 && D_U_002446F0 == 0) {
            b = func_U_0027B958(0x8E2);
            c = func_U_0027B958(0x8DF);
            a = func_U_0027B958(0x19B);
        } else if (D_U_00241F2D != 0) {
            b = func_U_0027B958(0x8E2);
            a = func_U_0027B958(0x19B);
        } else {
            if (D_U_002446F0 != 0) {
                a = func_U_0027B958(0x195);
            } else {
                a = func_U_0027B958(0x19D);
            }
            b = func_U_0027B958(0x11E8);
        }
        break;
    case 7:
        a = func_U_0027B958(0x195);
        b = func_U_0027B958(0x11E8);
        break;
    default:
        ok = 0;
        break;
    }
    if (ok) {
        if (a != 0) func_U_00281280((f32)D_U_00240480.x, (f32)D_U_00240480.y, 0x8066CCFF, a, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (b != 0) func_U_00281280((f32)(D_U_00240480.x - 100), (f32)(D_U_00240480.y + 70), 0x8066CCFF, b, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
        if (c != 0) func_U_00281280((f32)(D_U_00240480.x + 100), (f32)(D_U_00240480.y + 70), 0x8066CCFF, c, -1, 1.0f, 1.0f, 1, 0, 0x80000000, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_U_00299C68 */
