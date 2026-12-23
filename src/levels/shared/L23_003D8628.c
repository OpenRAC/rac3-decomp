#include "common.h"

/* localdecomp:start func_L23_003D8628 */
typedef struct {
    u8 pad0[0x128];
    f32 f128;
    f32 f12C;
    s32 w130;
    u8 pad134[0x460 - 0x134];
} E_003D8628;

extern E_003D8628 D_L23_001E1A40[];

/* Starts a timed blend on entry i of D_L23_001E1A40 (probably a camera) unless one is already
   running: records the mode, sets the progress to 1 and the per-frame step to 1 / duration. */
void func_L23_003D8628(s32 i, s32 mode, f32 duration) {
    E_003D8628 *entry = &D_L23_001E1A40[i];

    if (entry->f12C == 0.0f) {
        entry->w130 = mode;
        entry->f12C = 1.0f;
        entry->f128 = 1.0f / duration;
    }
}
/* localdecomp:end func_L23_003D8628 */
