#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027E8D8 */
extern s32 D_002402F0;
extern s32 D_002446A8;
extern u8 D_0027A7C0[];
extern u8 D_0027A830[];
extern void func_00280180();
extern void func_00299330();
s32 func_0027E8D8(s32 a, s32 p, s32 q, s32 type) {
    s32 e = p - 6;
    s32 v;
    s32 h;
    s32 r;
    u8 *d;
    if (e < 0) e = 0;
    v = (1 << (p + q)) >> 4;
    e = 1 << e;
    if (type == 0x14) {
        v = (1 << (p + q)) >> 5;
        func_00280180(D_002446A8, D_0027A7C0, 0x70);
    } else {
        func_00280180(D_002446A8, D_0027A830, 0x70);
    }
    h = D_002402F0;
    r = h >> 8;
    D_002402F0 = h + (v << 4);
    d = (u8 *)D_002446A8;
    *(u8 *)(d + 0x26) = e;
    *(s32 *)(d + 0x64) = a;
    *(s16 *)(d + 0x24) = r;
    *(s32 *)(d + 0x30) = 1 << p;
    *(s32 *)(d + 0x34) = 1 << q;
    *(s32 *)(d + 0x50) = v | 0x8000;
    *(s32 *)(d + 0x60) = v | 0x30000000;
    *(s32 *)(d + 0x6C) = v | 0x50000000;
    D_002446A8 = D_002446A8 + 0x70;
    func_00299330();
    return r;
}
/* localdecomp:end func_0027E8D8 */

/* localdecomp:start func_0027EA10 */
extern s32 D_002402F0;
extern s32 D_002446A8;
extern u8 D_0027A8A0[];
extern u8 D_0027A910[];
extern void func_00280180();
extern void func_00299330();
s32 func_0027EA10(s32 a, s32 b) {
    u8 *p;
    s32 h = D_002402F0 >> 8;
    if (b == 0x14) {
        func_00280180(D_002446A8, D_0027A8A0, 0x70);
        D_002402F0 = D_002402F0 + 0x100;
    } else {
        func_00280180(D_002446A8, D_0027A910, 0x70);
        D_002402F0 = D_002402F0 + 0x400;
    }
    p = (u8 *)D_002446A8;
    *(s32 *)(p + 0x64) = a;
    *(s16 *)(p + 0x24) = h;
    D_002446A8 = D_002446A8 + 0x70;
    func_00299330();
    return h;
}
/* localdecomp:end func_0027EA10 */

/* localdecomp:start func_0027EAC8 */
unsigned long func_0027EAC8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 w = c - 6;
    if (w < 0) w = 0;
    w = 1 << w;
    return ((unsigned long)(a) | ((unsigned long)(w) << 14) | ((unsigned long)(e) << 20) | ((unsigned long)(c) << 26) |
        ((unsigned long)(d) << 30) | ((unsigned long)(1) << 34) | ((unsigned long)(0) << 35) | ((unsigned long)(b) << 37) |
        ((unsigned long)(0) << 51) | ((unsigned long)(0) << 55) | ((unsigned long)(0) << 56) | ((unsigned long)(4) << 61));
}
/* localdecomp:end func_0027EAC8 */
