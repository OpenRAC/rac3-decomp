#include "common.h"

/* localdecomp:start func_L13_003D2690 */
typedef struct {
    char _p0[0x28];
    f32 f28;
    s32 f2C;
} S_003D2690b;
typedef struct {
    s16 f0;
    char _p2[6];
    S_003D2690b *f8;
    char _pC[0x90 - 0xC];
} S_003D2690;

extern S_003D2690 *D_001A316C __attribute__((section(".data")));

/* If entry a0 of the table at D_001A316C is of kind 10 and a1 is below 4, stores a1 at +0x2C and
   a2 (as a float) at +0x28 of the entry's data. */
void func_L13_003D2690(s32 index, s32 mode, s32 value) {
    S_003D2690 *entry = &D_001A316C[index];

    if (entry->f0 == 10 && mode < 4) {
        S_003D2690b *data = entry->f8;

        data->f2C = mode;
        data->f28 = value;
    }
}
/* localdecomp:end func_L13_003D2690 */
