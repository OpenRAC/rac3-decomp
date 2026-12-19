#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_00184FF8(void *, const void *, s32);

/* localdecomp:start func_00184B48 */
void func_00184B48(DecoderHandle *left, DecoderHandle *center, DecoderHandle *right) {
    func_00184FF8(left->state->allocation, left->state->base, 0x3210);
}
/* localdecomp:end func_00184B48 */
