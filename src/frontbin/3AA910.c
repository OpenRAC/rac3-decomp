#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AA910 */
extern s32 func_003F2380();
extern u8 D_001D8190[];
/* Base destructor of a GUI behavior: restores the base vtable and frees the object when bit 0 of
   `flags` is set. */
void func_003AA910(u8 *behavior, s32 flags) {
    *(void **)(behavior + 4) = D_001D8190;
    if (flags & 1) func_003F2380(behavior);
}
/* localdecomp:end func_003AA910 */
