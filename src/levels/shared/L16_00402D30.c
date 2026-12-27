#include "common.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} TargetView;


/* localdecomp:start func_L16_00402D30 */
/* Stores 2 in the word at offset 0x38 of the second argument; the first is unused. */
void func_L16_00402D30(s32 arg0, TargetView *target) {
    target->unk_38 = 2;
}
/* localdecomp:end func_L16_00402D30 */
