#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void (*D_00240784)(void *);

/* localdecomp:start func_00187298 */
void func_00187298(SampleRing **out)
{
    if (*out) {
        if ((*out)->data) {
            D_00240784((*out)->data);
            (*out)->data = 0;
        }
        if (*out) {
            D_00240784(*out);
            *out = 0;
        }
    }
}
/* localdecomp:end func_00187298 */
