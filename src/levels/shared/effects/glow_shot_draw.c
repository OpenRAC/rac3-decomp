#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003E4048 */
extern void moby_point_position(u8 *a0, s32 a1, u8 *a2);
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback of the shot: draws a glow at its point 0 and an arc back to a point of its trail
   history. */
void glow_shot_draw(u8 *moby) {
    u8 point[16];
    u8 *vars;
    if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
        vars = *(u8 **)(moby + 104);
        if (vars != 0) {
            moby_point_position(moby, 0, point);
            fx_glow_random_roll(point, 0x103080, 0);
            fx_arc_glow(point, vars + 64, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L07_003E4048 */
