#include "structs/mp_voice_encoder.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *(*voice_allocate)(s32, s32);

/* localdecomp:start voice_create_filter */
/* voice_create_filter: Allocate a filter with factor and zero memory in out. Return 0 or 1 on
 * failure. */
s32 voice_create_filter(FilterMemory **out, f32 factor)
{
    *out = voice_allocate(1, sizeof(**out));
    if (!*out) {
        return 1;
    }
    (*out)->first = 0.0f;
    (*out)->second = 0.0f;
    (*out)->factor = factor;
    return 0;
}
/* localdecomp:end voice_create_filter */

extern void (*voice_release)(void *);

/* localdecomp:start voice_free_filter */
/* voice_free_filter: Release the filter at data and clear the pointer. */
void voice_free_filter(void **data) {
    if (*data) {
        voice_release(*data);
        *data = 0;
    }
}
/* localdecomp:end voice_free_filter */
