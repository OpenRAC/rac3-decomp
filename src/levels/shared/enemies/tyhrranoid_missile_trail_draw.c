#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

/* localdecomp:start func_L13_003C5E20 */
extern void moby_point_position(struct Moby *a0, s32 a1, u8 *a2);
extern void fx_glow_random_roll(u8 *a0, s32 a1, s32 a2);
extern void fx_arc_glow(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f12, f32 f13);
/* Draw callback of the homing projectile: draws a glowing arc from joint 0 back along the stored
   trail points. */
void tyhrranoid_missile_trail_draw(struct Moby *moby) {
    u8 tip_pos[16];
    struct TyhrranoidMissileVars *pvars;
    if (moby != 0 && moby->state != 254 && moby->state != 253) {
        pvars = moby->pvar;
        if (pvars != 0) {
            moby_point_position(moby, 0, tip_pos);
            fx_glow_random_roll(tip_pos, 0x103080, 0);
            fx_arc_glow(tip_pos, &pvars->pts, 0x103080, 4, 0.0f, 0.25f);
        }
    }
}
/* localdecomp:end func_L13_003C5E20 */
