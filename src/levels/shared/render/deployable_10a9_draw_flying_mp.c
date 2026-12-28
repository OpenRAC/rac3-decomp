#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00554888 */
extern f32 angle_add(f32, f32);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle_mp(void);

/* Draw callback of the deployable in flight: advances a spin angle and draws seven billboards
   around it at different rates and colors. */
void deployable_10a9_draw_flying_mp(struct Moby *moby) {
    struct Deployable10a9DrawFlyingVars *pvars;
    u8 *pos;
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
        pvars = moby->pvar;
        if (pvars != 0) {
            pvars->angle = angle_add(pvars->angle, DEG_TO_RAD(1.0f));
            pos = &moby->position;
            fx_billboard(pos, 0x39, 0x40505050, 1, 0.5f, 0.08f,
                          angle_add(pvars->angle * 2.5f, 0.0f));
            fx_billboard(pos, 0x2A, 0x207F2040, 1, 0.5f, 0.08f,
                          angle_add(-pvars->angle * 1.5f, 0.0f));
            fx_billboard(pos, 0x2C, 0x207F2040, 1, 0.5f, 0.08f,
                          angle_add(pvars->angle, 0.0f));
            fx_billboard(pos, 0x31, 0x20FF7F00, 1, 0.36f, 0.08f, pvars->angle * 0.5f);
            fx_billboard(pos, 0x31, 0x20FF7F, 1, 0.36f, 0.08f, pvars->angle * -0.5f);
            fx_billboard(pos, 0x2F, 0x507F7F7F, 1, 0.11f, 0.08f, rand_angle_mp());
        }
    }
}
/* localdecomp:end func_L39_00554888 */
