#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001528C8(unsigned long);
/* --- end of declarations from other files --- */

extern void func_00152840(u32 *words);
extern void func_00152580(const u32 *seed, u32 count);

ASM_FUNC("asm/mp_core/handwritten", func_00152840);
/* localdecomp:start func_001528C8 */
void func_001528C8(unsigned long seed) {
    u32 words[64];
    u64 counter;

    /* Keep the PAL seed layout, including the untouched tail of the stack buffer. */
    func_00152840(words);
    words[13] = (s32)seed;
    counter = *(volatile u32 *)0x10000000;
    words[14] = counter;
    counter = *(volatile u32 *)0x10000800;
    words[15] = counter;
    counter = *(volatile u32 *)0x10001000;
    words[16] = counter;
    counter = *(volatile u32 *)0x10001800;
    words[17] = counter;
    func_00152580(words, 64);
}
/* localdecomp:end func_001528C8 */
TEXT_FILL(1);
