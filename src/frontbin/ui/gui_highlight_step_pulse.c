#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB530.c's earlier functions */
extern void func_003BB5D0();
extern f32 D_001D8C2C;

extern f32 D_001D8C30;
extern f32 D_001D8C2C;
/* localdecomp:start func_003BB5D0 */
__asm__(".extern D_001D8C30, 4");
__asm__(".extern D_001D8C2C, 4");
/* Advances the highlight pulse by one frame: the phase D_001D8C2C bounces between 0 and 1. */
void func_003BB5D0(void) {
    f32 velocity;
    D_001D8C2C += D_001D8C30 * 0.05f;
    velocity = D_001D8C30;
    if (D_001D8C2C > 1.0f || D_001D8C2C < 0.0f) {
        velocity = -velocity;
    }
    D_001D8C30 = velocity;
    D_001D8C2C = (D_001D8C2C > 1.0f) ? 1.0f : D_001D8C2C;
    D_001D8C2C = (D_001D8C2C < 0.0f) ? 0.0f : D_001D8C2C;
}
/* localdecomp:end func_003BB5D0 */
