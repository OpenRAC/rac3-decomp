#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003BB988();
/* --- end of declarations from other files --- */

/* declarations of 3BB948.c's earlier functions */
extern f32 D_001D8C2C;

extern f32 D_001D8C30;
extern f32 D_001D8C2C;
/* localdecomp:start func_003BB988 */
__asm__(".extern D_001D8C30, 4");
__asm__(".extern D_001D8C2C, 4");
extern f32 D_001D8C30;
extern f32 D_001D8C2C;
/* Advances the highlight pulse: moves D_001D8C2C between 0 and 1 by 0.05 times D_001D8C30 each
   call, reversing direction at either end. */
void func_003BB988(void) {
    f32 value, speed;
    D_001D8C2C += D_001D8C30 * 0.05f;
    speed = D_001D8C30;
    if (D_001D8C2C > 1.0f || D_001D8C2C < 0.0f) speed = -speed;
    D_001D8C30 = speed;
    value = (D_001D8C2C > 1.0f) ? 1.0f : D_001D8C2C;
    D_001D8C2C = value;
    {
        f32 z = 0.0f;
        if (!(value < z)) z = value;
        D_001D8C2C = z;
    }
}
/* localdecomp:end func_003BB988 */
