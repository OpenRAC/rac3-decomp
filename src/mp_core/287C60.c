#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00287C60 */
extern s32 D_001A43F0[];
extern s32 D_002403F8;

void func_00287C60(void) {
    D_001A43F0[0] = 0;
    D_002403F8 = 4;
}
/* localdecomp:end func_00287C60 */

/* localdecomp:start func_00287C78 */
extern s32 D_001A43E8[];
extern s32 D_002403F8;
__asm__(".extern D_002403F8, 16");
extern s32 D_002403FC;
__asm__(".extern D_002403FC, 16");

void func_00287C78(void) {
    s32 f, w, g;
    if (D_001A43E8[0] != 2) {
        D_002403F8 = 4;
    } else if (D_002403FC & 4) {
        D_002403F8 = 0x1E;
    } else if (D_002403FC & 2) {
        D_002403F8 = 0x1D;
    }
    f = D_002403FC;
    if (f & 0x80) {
        w = 0x18;
        g = f ^ 0x80;
    } else if (f & 0x100) {
        w = 0x16;
        g = f ^ 0x100;
    } else {
        return;
    }
    g |= 0x40;
    D_002403F8 = w;
    D_002403FC = g;
}
/* localdecomp:end func_00287C78 */
