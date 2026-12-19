#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

extern s32 D_002403FC;
extern s32 D_002403F8;
extern s32 D_001A43E8[];

/* localdecomp:start func_002884D0 */
void func_002884D0(void) {
    s32 mode;

    if (D_002403FC & 4)
        D_002403F8 = 30;
    if (D_002403FC & 2)
        D_002403F8 = 29;
    if (D_002403FC & 0x800)
        D_002403F8 = 12;

    if (D_002403FC & 0x80) {
        D_002403F8 = 24;
        D_002403FC = (D_002403FC ^ 0x80) | 0x40;
        return;
    }
    if (D_002403FC & 0x100) {
        D_002403F8 = 22;
        D_002403FC = (D_002403FC ^ 0x100) | 0x40;
        return;
    }
    mode = D_001A43E8[0];
    if (mode != 2)
        D_002403F8 = 4;
}
/* localdecomp:end func_002884D0 */
