#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011D430();
extern u8 *func_0011D20C(u8 *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start mbtowc_r */
/* mbtowc_r: Widen one input byte into optional output. Return one for a character, zero for
 * NUL or a reset, and -1 for no available bytes. Context and state are unused. */
s32 mbtowc_r(s32 context, s32 *output, u8 *input, u32 available, s32 *state) {
    s32 scratch;
    s32 length = 0;
    if (output == 0) {
        output = &scratch;
    }
    if (input != 0) {
        length = -1;
        if (available != 0) {
            *output = *input;
            length = *input; length = length != 0;
        }
    }
    return length;
}
/* localdecomp:end mbtowc_r */
/* memchr: Return the first matching byte in the given memory span or null. The line reader
 * searches for byte 10. */
ASM_FUNC("asm/mp_core/handwritten", func_0011D20C);
/* mp_memcmp: Compare two byte spans for the requested length and return their ordering. */
ASM_FUNC("asm/mp_core/handwritten", func_0011D2EC);
/* mp_memcpy: Copy the requested bytes from source to destination and return the destination. */
ASM_FUNC("asm/mp_core/handwritten", func_0011D380);
/* mp_memmove: Copy bytes to the first argument with overlap allowed. The vector writer passes
 * destination, source and length. */
ASM_FUNC("asm/mp_core/handwritten", func_0011D430);
/* mp_memset: Fill the destination span with the supplied byte and return the destination. */
ASM_FUNC("asm/mp_core/handwritten", func_0011D534);
TEXT_FILL(1);
