#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0028C328 */
extern s32 D_00241D60;
__asm__(".extern D_00241D60, 16");
extern u8 D_00241D48[] __attribute__((section(".sdata")));
extern s32 D_00244500[8] __attribute__((section(".sdata")));
__asm__(".extern D_00244500, 32");
extern s32 D_00241128;
__asm__(".extern D_00241128, 16");
extern s32 D_002424B4;
extern s32 D_002424B8;
extern s32 D_002424BC;
extern s32 D_002424C0;

s32 func_0028C328(s32 a, s32 b, s32 c, s32 d, s8 *e) {
    s32 r;
    s32 t;

    if (e != 0) {
        *e = 0;
    }
    r = (D_00241D60 == -2) ? 0 : -1;
    if (b == 1 && D_002424BC >= 8) {
        r = -2;
    }
    t = (a >= 0) ? D_00241D48[a] : 0;
    if (t != 0) {
        r = -3;
    }
    if (r == 0) {
        D_00241D60 = a;
        D_002424B4 = c;
        D_002424B8 = d;
        D_002424C0 = (s32)e;
        if (b == 1) {
            D_00244500[D_002424BC++] = D_00241128;
        }
    }
    return r;
}
/* localdecomp:end func_0028C328 */

/* localdecomp:start func_0028C3D0 */
__asm__(".extern D_00241D60, 16");
__asm__(".extern D_00244500, 32");
extern s32 D_00241D60;
__asm__(".extern D_00241D60, 16");
extern s32 D_00244500[8] __attribute__((section(".sdata")));
__asm__(".extern D_00244500, 32");
extern s32 D_002424B4;
extern s32 D_002424B8;
extern s32 D_002424BC;
extern s32 D_002424C0;

s32 func_0028C3D0(s32 a, s32 b) {
    s32 r;

    if (D_00241D60 != -2) {
        r = 1;
    } else {
        r = 0;
    }
    if (D_002424BC == 0) {
        r = 1;
    }
    if (r == 0) {
        D_002424B4 = a;
        D_002424B8 = b;
        D_00241D60 = D_00244500[--D_002424BC];
        D_002424C0 = 0;
    }
    return r;
}
/* localdecomp:end func_0028C3D0 */
