#include "common.h"

/* localdecomp:start func_L10_0042A4D0 */
typedef struct {
    u8 pad0[0x70];
    s32 x70;
    f32 x74;
} func_00426D18_t;

/* Clears the word at +0x70 of the moby and sets the float at +0x74 to 0.2. */
void func_L10_0042A4D0(func_00426D18_t *moby) {
    moby->x70 = 0;
    moby->x74 = 0.2f;
}
/* localdecomp:end func_L10_0042A4D0 */
