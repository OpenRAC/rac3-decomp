#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003B2960 */
extern void moby_point_position(s32 a, s32 b, void *c);
extern void fx_billboard(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback: draws a red glow quad at point 1 of the boss's first part moby. */
void final_boss_glow_draw(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 position[4];

    moby_point_position(*(s32 *)(pvars + 0x2E0), 1, position);
    fx_billboard(position, 0xB, 0x6F0000FF, 1, 4.0f, 2.5f, 0.0f);
}
/* localdecomp:end func_L20_003B2960 */
