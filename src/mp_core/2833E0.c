#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002833E0 */
extern s32 D_001A5810[];
extern s32 D_002413A0;
extern void func_00133100(void);
extern void func_001393E8(s32, s32, s32, s32);
void func_002833E0(void) {
    func_00133100();
    if (D_001A5810[0]) D_002413A0 = 0;
    if (D_002413A0) func_001393E8(0, 0, 0x50, 1);
    else func_001393E8(0, 1, D_001A5810[0] ? 3 : 2, 0);
}
/* localdecomp:end func_002833E0 */
