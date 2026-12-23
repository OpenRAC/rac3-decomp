#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_00563DB8 */
extern s32 mp_current_mode[];
extern s32 shield_bolts_fired;
extern f32 shield_charger_points_get(void);
extern s32 shield_still_active_mp(u8 *, f32);
extern void moby_point_position(s32, s32, u8 *);
extern void shield_arcs_draw_mp(u8 *);
extern void shield_sphere_draw_mp(u8 *);
extern void shield_trails_draw_mp(u8 *);

/* Draw callback of the shield: while the game is not paused and the shield is active, finds the
   player's joint position and draws the arcs, sphere and trails. */
void shield_draw_mp(u8 *moby)
{
    u8 *pvars;

    if (mp_current_mode[0] == 0) {
        pvars = *(u8 **)(moby + 104);
        if (shield_still_active_mp(moby, shield_charger_points_get()) && shield_bolts_fired != 40) {
            moby_point_position(*(s32 *)(*(u8 **)(pvars + 64) + 9508), 10, pvars + 48);
            shield_arcs_draw_mp(moby);
            shield_sphere_draw_mp(moby);
            shield_trails_draw_mp(moby);
        }
    }
}
/* localdecomp:end func_L39_00563DB8 */
