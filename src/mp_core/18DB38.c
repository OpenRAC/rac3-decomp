#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void (*D_00240784)(void *);
extern void func_0018D0E0(void **);

/* localdecomp:start func_0018DB38 */
s32 func_0018DB38(VoiceSynth **first, VoiceSynth **second, VoiceSynth **third)
{
    VoiceSynth *a = *first;
    VoiceSynth *b = *second;
    VoiceSynth *c = *third;

    /* PAL tests the third slot here, then releases the first. */
    if (c) {
        func_0018D0E0((void **)&a->phase);
        if (a) {
            D_00240784(a);
            a = 0;
        }
    }
    if (b) {
        func_0018D0E0((void **)&b->phase);
        D_00240784(b);
    }
    if (a) {
        func_0018D0E0((void **)&a->phase);
        if (a->allocation) {
            D_00240784(a->allocation);
            a->allocation = 0;
        }
        D_00240784(a);
    }
    return 0;
}
/* localdecomp:end func_0018DB38 */
