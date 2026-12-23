#include "common.h"

/* localdecomp:start func_L20_003B2960 */
extern void func_003C2F58(s32 a, s32 b, void *c);
extern void func_003D9508(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback: draws a red glow quad at point 1 of the boss's first part moby. */
void func_L20_003B2960(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 position[4];

    func_003C2F58(*(s32 *)(pvars + 0x2E0), 1, position);
    func_003D9508(position, 0xB, 0x6F0000FF, 1, 4.0f, 2.5f, 0.0f);
}
/* localdecomp:end func_L20_003B2960 */
