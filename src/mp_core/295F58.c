#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295F58 */
extern s16 D_001FC362[];
extern s32 func_00280088(s32 *);
void func_00295C08(s16, s32, s32, s32);
extern u8 D_00244610_00295F58;

s32 func_00295F58(void) {
    s32 temp_s0;

    temp_s0 = func_00280088((s32 *)&D_00244610_00295F58) != 0;
    func_00295C08(D_001FC362[0], 0xFA, 0xC, 0xC);
    return temp_s0;
}
/* localdecomp:end func_00295F58 */
