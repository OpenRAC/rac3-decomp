#include "common.h"

/* localdecomp:start func_L10_0042A4D0 */
typedef struct {
    u8 pad0[0x70];
    s32 unk_70;
    f32 unk_74;
} func_00426D18_t;

/* Clears the word of the moby and sets the float to 0.2. */
void func_L10_0042A4D0(func_00426D18_t *moby) {
    moby->unk_70 = 0;
    moby->unk_74 = 0.2f;
}
/* localdecomp:end func_L10_0042A4D0 */
