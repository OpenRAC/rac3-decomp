#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00298E30(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298E30 */
extern u32 D_002412DC;
extern s32 D_0027A340[];
extern s32 D_00241D70;
extern s32 D_002446B0_00298E30;
extern s32 D_002446B0_00298E30;
extern void func_00298EA0(void);

void func_00298E30(void) {
    u32 m = D_002412DC;
    u32 k = m;
    if (m >= 37) {
        m = 0;
    }
    D_00241D70 = 0x1E000;
    D_002446B0_00298E30 = D_0027A340[m];
    if (k - 39 < 21) {
        D_002446B0_00298E30 = 0x120000;
    }
    func_00298EA0();
}
/* localdecomp:end func_00298E30 */
