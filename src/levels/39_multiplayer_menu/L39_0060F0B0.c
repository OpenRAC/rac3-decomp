#include "common.h"

typedef struct {
    /* 0x0000 */ u8 pad_00[0x41D8];
    /* 0x41D8 */ s32 unk_41D8;
} OwnerView;


/* localdecomp:start func_L39_0060F0B0 */
/* If arg1 is not negative, stores it in the word of the structure that *arg0 points to. */
void func_L39_0060F0B0(void **owner, s32 value) {
    if (value >= 0) {
        ((OwnerView *)(*owner))->unk_41D8 = value;
    }
}
/* localdecomp:end func_L39_0060F0B0 */
