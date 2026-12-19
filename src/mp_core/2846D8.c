#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002846D8 */
typedef struct {
    u8 pad00[0x18];
    s16 f18;
    u8 pad1A[0x17C - 0x1A];
    s32 f17C;
} S_0059A578;
extern S_0059A578 D_001A43E0;
extern s32 D_00241D44;
extern s32 D_002442C0_002846D8 __attribute__((section(".sdata")));
extern s32 D_002412DC;
__asm__(".extern D_002412DC, 16");
extern s32 D_00240400;
__asm__(".extern D_00240400, 16");
extern s32 D_002403FC;
__asm__(".extern D_002403FC, 16");
extern void func_002846D0_002846D8(s32 *);

void func_002846D8(s32 a0) {
    s32 v = a0;
    s32 w;
    func_002846D0_002846D8(&v);
    w = v;
    D_00241D44 = 1;
    D_00240400 = D_002412DC;
    D_002442C0_002846D8 = w;
    if (w == -1) {
        if (D_001A43E0.f17C != 0) {
            D_001A43E0.f17C = 0;
        }
        if (D_001A43E0.f18 >= 0) {
            D_001A43E0.f18 = w;
        }
        D_002403FC &= ~0x200;
    }
}
/* localdecomp:end func_002846D8 */
