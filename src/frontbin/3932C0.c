#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 D_001D9E98;
extern s32 D_001D9E9C;

/* localdecomp:start func_003932C0 */
__asm__(".extern D_001D9E98, 16");
__asm__(".extern D_001D9E9C, 16");
/* Allocates size bytes, rounded up to 16, from the HUD heap, setting it up first if needed.
   Returns 0 when it does not fit. */
s32 func_003932C0(s32 size) {
    register s32 amount __asm__("$16") = size;
    register s32 current __asm__("$4");
    register s32 result __asm__("$2");
    if (D_001D9E98 == 0) {
        func_00393290();
    }
    result = D_001D9E9C;
    current = D_001D9E98;
    if (amount > result - current) {
        goto failure;
    }
    {
        register u32 mask __asm__("$3") = 0xfffffff0U;
        register s32 rounded __asm__("$5") = amount + 0xF;
        result = current;
        amount = rounded & mask;
        current += amount;
        D_001D9E98 = current;
        __asm__ volatile("" : : : "memory");
    }
    goto done;
failure:
    result = 0;
    __asm__ volatile("");
done:
    return result;
}
/* localdecomp:end func_003932C0 */
TEXT_PADDING(2);
