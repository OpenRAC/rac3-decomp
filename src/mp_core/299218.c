#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00299330();
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00299218(s32, s32, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00299218 */
#include "vu0.h"
typedef struct { u8 pad[0x150]; s16 w; s16 h; } S_1CFEC0_3A3FB0;
extern S_1CFEC0_3A3FB0 D_00228580_00299218;
extern u32 *D_002446A8_00299218;
void func_00299218(s32 x0, s32 x1, s32 y0, s32 y1) {
    s32 w = D_00228580_00299218.w - 1;
    s32 h = D_00228580_00299218.h - 1;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (w < x1) x1 = w;
    if (h < y1) y1 = h;
    D_002446A8_00299218[0] = 0x10000002;
    D_002446A8_00299218[1] = 0;
    D_002446A8_00299218[2] = 0;
    D_002446A8_00299218[3] = 0x50000002;
    D_002446A8_00299218[4] = 0x8001;
    D_002446A8_00299218[5] = 0x10000000;
    D_002446A8_00299218[6] = 0xE;
    D_002446A8_00299218[7] = 0;
    *(unsigned long *)(D_002446A8_00299218 + 8) = (unsigned long)x0 | ((unsigned long)x1 << 16) | ((unsigned long)y0 << 32) | ((unsigned long)y1 << 48);
    D_002446A8_00299218[10] = 0x40;
    D_002446A8_00299218[11] = 0;
    D_002446A8_00299218 += 12;
}
/* localdecomp:end func_00299218 */

/* localdecomp:start func_00299330 */
extern u32 *D_002446A8_00299330;
extern u8 D_00242E70[];
void func_00299330(void) {
    D_002446A8_00299330[0] = 0x30000003;
    D_002446A8_00299330[1] = (u32)D_00242E70;
    D_002446A8_00299330[2] = 0;
    D_002446A8_00299330[3] = 0x50000003;
    D_002446A8_00299330 += 4;
}
/* localdecomp:end func_00299330 */
