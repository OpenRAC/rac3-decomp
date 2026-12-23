#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003C7490 */
extern s32 water_plane_active_id[];
extern void water_surface_init(u8 *);
extern void water_surface_draw();
extern void draw_callback3_add(void *, u8 *);

/* mp_moby_draw_gated: A moby update that draws its moby only when the pVar +0x50 value matches the current global `water_plane_active_id`.
 * In state 0 it first runs `water_surface_init`, then queues `water_surface_draw` as a draw callback.
 * @param moby the moby; its pVar is at +0x68.
 */
void mp_moby_draw_gated(u8 *moby) {
    u8 *pvar = *(u8 **)(moby + 104);
    if (moby[32] == 0) {
        water_surface_init(moby);
    }
    if (water_plane_active_id[0] == *(s32 *)(pvar + 80)) {
        draw_callback3_add(water_surface_draw, moby);
    }
}
/* localdecomp:end func_L40_003C7490 */
