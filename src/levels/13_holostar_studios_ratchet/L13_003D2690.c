#include "common.h"

/* localdecomp:start func_L13_003D2690 */
typedef struct {
    char _p0[0x28];
    f32 unk_28;
    s32 mode;
} S_003D2690b;
typedef struct {
    s16 unk_00;
    char _p2[6];
    S_003D2690b *unk_08;
    char _pC[0x90 - 0xC];
} S_003D2690;

extern S_003D2690 *D_001A316C __attribute__((section(".data")));

/*
 * If entry a0 of the table at D_001A316C is of kind 10 and a1 is below 4, stores a1 and a2 (as a
 * float) of the entry's data.
 */
void func_L13_003D2690(s32 index, s32 mode, s32 value) {
    S_003D2690 *entry = &D_001A316C[index];

    if (entry->unk_00 == 10 && mode < 4) {
        S_003D2690b *data = entry->unk_08;

        data->mode = mode;
        data->unk_28 = value;
    }
}
/* localdecomp:end func_L13_003D2690 */
