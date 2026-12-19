#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u8 D_0019F9E0[];
extern u8 D_0019FA80[];
extern u8 D_0019FB60[];
extern void *D_0019FBE0;
extern void *D_0019FBE4;
extern void *D_0019FBE8;

/* localdecomp:start func_001377D0 */
void func_001377D0(void *first, void *second, void *third) {
    D_0019FBE0 = first ? first : D_0019F9E0;
    D_0019FBE4 = second ? second : D_0019FA80;
    D_0019FBE8 = third ? third : D_0019FB60;
}
/* localdecomp:end func_001377D0 */
