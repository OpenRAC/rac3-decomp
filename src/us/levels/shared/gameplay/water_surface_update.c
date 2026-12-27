#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0030F748 */
extern u8 D_L02_001E1300_0030F748[];
extern s16 hero_no_dive_timer[];
extern s32 current_chunk_florana_us[];
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void water_surface_init(void *);
extern void water_surface_draw_us(void *);
extern void draw_callback3_add(void *, void *);

/* Per-frame update of a trigger-like moby: once its condition passes point_in_cuboid checks on
 * three table entries it sets a global to 3, calls `water_surface_init` in state 0, and registers
 * `water_surface_draw_us` as a callback. */
void water_surface_update_us(struct Moby *m) {
    struct WaterSurface2Vars *d = m->pvar;
    if (d->cuboid_index3 != -1 && !point_in_cuboid_us(D_L02_001E1300_0030F748, d->cuboid_index3, 0)) return;
    hero_no_dive_timer[0] = 3;
    if (m->state == 0) water_surface_init(m);
    if (current_chunk_florana_us[0] == d->unk_50 &&
        !point_in_cuboid_us(D_L02_001E1300_0030F748, d->cuboid_index, 0) &&
        !point_in_cuboid_us(D_L02_001E1300_0030F748, d->cuboid_index2, 0)) {
        draw_callback3_add(water_surface_draw_us, m);
    }
}
/* localdecomp:end func_L02_0030F748 */
