#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start cache_range_align */
extern void func_00126BB0(void *, void *);
/* cache_range_align: Round start and end down to 64 byte cache lines for the pad buffer cache
 * operation. */
void cache_range_align(void *start, void *end) {
    func_00126BB0((void *)((u32)start & ~0x3F), (void *)((u32)end & ~0x3F));
}
/* localdecomp:end cache_range_align */
TEXT_FILL(1);
