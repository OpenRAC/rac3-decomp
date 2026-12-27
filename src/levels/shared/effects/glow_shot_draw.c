#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003E4048 */
extern void moby_point_position(struct Moby *a0, s32 a1, u8 *a2);
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback of the shot: draws a glow at its point 0 and an arc back to a point of its trail
   history. */
void glow_shot_draw(struct Moby *moby) {
    u8 point[16];
    struct GlowShotVars *vars;
    if (moby != 0 && moby->state != 254 && moby->state != 253) {
        vars = moby->pvar;
        if (vars != 0) {
            moby_point_position(moby, 0, point);
            fx_glow_random_roll(point, 0x103080, 0);
            fx_arc_glow(point, &vars->hist, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L07_003E4048 */
