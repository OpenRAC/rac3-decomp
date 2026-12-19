#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0015B8F0 */
s32 func_0015B8F0(u32 *set, u32 bit) {
    set += bit >> 5;
    return ((1 << bit) & *set) != 0;
}
/* localdecomp:end func_0015B8F0 */
/* localdecomp:start func_0015B918 */
void func_0015B918(u32 *set, u32 bit) {
    set += bit >> 5;
    *set |= 1 << bit;
}
/* localdecomp:end func_0015B918 */
/* localdecomp:start func_0015B940 */
void func_0015B940(u32 *words, u32 value) {
    u32 i;

    for (i = 0; i < 32; i++, words++) {
        if (i != 0) {
            *words += 1;
            if (*words != 0)
                return;
        } else {
            *words += value;
            if (*words >= value)
                break;
        }
    }
}
/* localdecomp:end func_0015B940 */
LINKER_REMNANT("asm/mp_core/remnants", func_0015B990);
