#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void dme_seed_from_timers(unsigned long);
/* --- end of declarations from other files --- */

extern void func_00152840(u32 *words);
extern void dme_seed_random_words(const u32 *seed, u32 count);

/* dme_collect_seed_words: Fill the initial words of the seed buffer before the caller adds its
 * seed and four hardware timer readings. */
ASM_FUNC("asm/mp_core/handwritten", func_00152840);
/* localdecomp:start dme_seed_from_timers */
/* dme_seed_from_timers: Combine seed and four hardware counters with the platform words and
 * initialize the generator from the 64-word array. */
void dme_seed_from_timers(unsigned long seed) {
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
    dme_seed_random_words(words, 64);
}
/* localdecomp:end dme_seed_from_timers */
TEXT_FILL(1);
