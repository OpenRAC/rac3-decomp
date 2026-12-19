#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280D30 */
extern void func_00280D98(s32);
extern u8 D_001A7700[];
extern u8 D_001A7100[];
extern u8 D_001ADB00[];
extern u8 D_001AD500[];
extern void func_00280A60(s32, void *, void *);
void func_00280D30(void) {
    func_00280A60(0, D_001A7700, D_001A7100);
    func_00280A60(1, D_001ADB00, D_001AD500);
    func_00280D98(0);
}
/* localdecomp:end func_00280D30 */
