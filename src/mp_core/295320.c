#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00295320(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00295320 */
extern void func_00292F80(void);
extern void func_00292EE0(void);
extern void func_00292FF0(void);
extern void func_00299158(s32, unsigned long);
extern s32 D_001FC458[];
void func_00295320(void) {
    func_00292F80();
    func_00292EE0();
    func_00292FF0();
    func_00299158(0x47, 0x5360B);
    func_00299158(0x4E, (D_001FC458[0] >> 13) | 0x1000000);
}
/* localdecomp:end func_00295320 */
