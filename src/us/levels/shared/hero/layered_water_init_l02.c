#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `layered_water_init_l02`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
/* localdecomp:start func_L02_003A0BF0 */
typedef struct LayeredWaterSetupVars {
    u8 pad0[0x14];
    s32 layer_count;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[8];
    s32 path_index;
    f32 spin_period;
    u8 pad44[4];
    f32 inv_scale_x;
    f32 inv_scale_y;
    f32 spin_direction;
    f32 drift_x;
    f32 drift_y;
    u8 pad5C[4];
    LayeredWaterScrollOffset scroll[4];
    vu0_v4 center;
    u8 pad90[8];
    s32 linked_moby_index;
} LayeredWaterSetupVars;

extern struct MapPathTable *map_path_table_florana_us[];
extern u8 *moby_array_base_l02_us;
__asm__(".extern D_L02_001DEA1C, 4");
extern void vec3_lerp_us(f32 *, f32 *, f32 *, f32);
extern void moby_set_state(void *, s32, s32);


/*
 * Initializes the water surface: makes it opaque, doubles the layer count (at most 4), caps the
 * cell size at 32, gives each layer a random scroll offset and builds the grid.
 */
void layered_water_init_us(struct Moby *a0, void *arg) {
    LayeredWaterSetupVars *s = arg;
    vu0_v4 mn;
    vu0_v4 mx;
    struct MapPathTable *mesh;
    s32 i;
    s32 k;

    a0->update_dist = 0xFF;
    s->layer_count = s->layer_count << 1;
    if (s->layer_count >= 5) {
        s->layer_count = 4;
    } else if (s->layer_count < 0) {
        s->layer_count = 0;
    }
    for (i = 0; i < 4; i++) {
        s->scroll[i].unk_00 = 0;
        s->scroll[i].unk_04 = 0;
    }
    s->unk_30 = 0;
    if (s->spin_period != *(f32 *)&s->unk_30) {
        if (s->spin_period < *(f32 *)&s->unk_30) {
            s->spin_period = -s->spin_period;
            s->spin_direction = -1.0f;
        } else {
            s->spin_direction = 1.0f;
        }
        s->spin_period = 360.0f / s->spin_period * 60.0f;
        s->inv_scale_x = 1.0f / s->inv_scale_x;
        s->inv_scale_y = 1.0f / s->inv_scale_y;
    }
    if (s->drift_x != 0.0f) {
        s->drift_x = s->drift_x * 0.0166666675f;
    }
    if (s->drift_y != 0.0f) {
        s->drift_y = s->drift_y * 0.0166666675f;
    }
    mesh = map_path_table_florana_us[s->path_index];
    mn = mesh->pts[0];
    mx = mesh->pts[0];
    for (k = 1; k < mesh->count; k++) {
        if (mn.x > mesh->pts[k].x) {
            mn.x = mesh->pts[k].x;
        }
        if (mn.y > mesh->pts[k].y) {
            mn.y = mesh->pts[k].y;
        }
        if (mn.z > mesh->pts[k].z) {
            mn.z = mesh->pts[k].z;
        }
        if (mx.x < mesh->pts[k].x) {
            mx.x = mesh->pts[k].x;
        }
        if (mx.y < mesh->pts[k].y) {
            mx.y = mesh->pts[k].y;
        }
        if (mx.z < mesh->pts[k].z) {
            mx.z = mesh->pts[k].z;
        }
    }
    vec3_lerp_us((f32 *)&s->center, (f32 *)&mn, (f32 *)&mx, 0.5f);
    if (s->linked_moby_index != -1) {
        ((struct Moby *)(moby_array_base_l02_us + (s->linked_moby_index << 8)))->mode_flags |= 0x41;
    }
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L02_003A0BF0 */
