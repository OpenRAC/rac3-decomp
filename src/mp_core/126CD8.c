#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00126CD8 */
extern void func_00126BB0(void *, void *);
void func_00126CD8(void *start, void *end) {
    func_00126BB0((void *)((u32)start & ~0x3F), (void *)((u32)end & ~0x3F));
}
/* localdecomp:end func_00126CD8 */
TEXT_FILL(1);
