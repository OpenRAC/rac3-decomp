#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_002842C0(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_002842C0 */
extern void func_001399B0(s32);
extern s32 D_00240408[];

void func_002842C0(void) {
    func_001399B0(D_00240408[0]);
}
/* localdecomp:end func_002842C0 */
