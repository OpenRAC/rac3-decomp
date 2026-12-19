#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *(*D_00240780)(s32, s32);

/* localdecomp:start func_00188678 */
s32 func_00188678(FilterMemory **out, f32 factor)
{
    *out = D_00240780(1, sizeof(**out));
    if (!*out) {
        return 1;
    }
    (*out)->first = 0.0f;
    (*out)->second = 0.0f;
    (*out)->factor = factor;
    return 0;
}
/* localdecomp:end func_00188678 */
