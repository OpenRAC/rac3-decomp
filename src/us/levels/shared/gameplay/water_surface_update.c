#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L02_0030F748 */
extern u8 D_L02_001E1300_0030F748[];
extern s16 hero_no_dive_timer[];
extern s32 current_chunk_florana_us[];
extern s32 func_0037E0F0(void *, s32, s32);
extern void water_surface_init(void *);
extern void water_surface_draw(void *);
extern void draw_callback3_add(void *, void *);

/* Per-frame update of a trigger-like moby: once its condition passes point_in_cuboid checks on
 * three table entries it sets a global to 3, calls `water_surface_init` in state 0, and registers
 * `water_surface_draw` as a callback. */
void water_surface_update(u8 *m) {
    u8 *d = *(u8 **)(m + 0x68);
    if (*(s32 *)(d + 0x5C) != -1 && !func_0037E0F0(D_L02_001E1300_0030F748, *(s32 *)(d + 0x5C), 0)) return;
    hero_no_dive_timer[0] = 3;
    if (m[0x20] == 0) water_surface_init(m);
    if (current_chunk_florana_us[0] == *(s32 *)(d + 0x50) &&
        !func_0037E0F0(D_L02_001E1300_0030F748, *(s32 *)(d + 0x54), 0) &&
        !func_0037E0F0(D_L02_001E1300_0030F748, *(s32 *)(d + 0x58), 0)) {
        draw_callback3_add(water_surface_draw, m);
    }
}
/* localdecomp:end func_L02_0030F748 */
