#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"

typedef struct LayeredWaterScrollVars {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0xC];
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    u8 pad34[0x20];
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    f32 f60[1];
} LayeredWaterScrollVars;

/* localdecomp:start func_L02_003A29D0 */
/* log: start from NTSC-U draft with PAL names */
typedef struct V4_003A29D0 { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A29D0;
typedef struct LayeredWaterPath {
    s32 count;
    u8 pad4[0xC];
    V4_003A29D0 pts[1];
} LayeredWaterPath;
typedef struct LayeredWaterScrollOffset { s32 w0; s32 w4; } LayeredWaterScrollOffset;
typedef struct LayeredWaterSetupVars {
    u8 pad0[0x14];
    s32 layer_count;
    u8 pad18[0x18];
    s32 w30;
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
    V4_003A29D0 center;
    u8 pad90[8];
    s32 linked_moby_index;
} LayeredWaterSetupVars;

extern LayeredWaterPath *map_path_table[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 4");
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void moby_set_state(void *, s32, s32);

/* Initializes the path-shaped water surface: sets up the layer count and scroll offsets,
   converts the spin period, scale and drift to their per-frame forms, stores the center of the
   path's bounding box and sets flags 0x41 on the linked moby. */
void layered_water_init_l02(u8 *moby, void *vars) {
    LayeredWaterSetupVars *pvars = vars;
    V4_003A29D0 bounds_min;
    V4_003A29D0 bounds_max;
    LayeredWaterPath *path;
    s32 i;
    s32 k;

    moby[0x30] = 0xFF;
    pvars->layer_count = pvars->layer_count << 1;
    if (pvars->layer_count >= 5) {
        pvars->layer_count = 4;
    } else if (pvars->layer_count < 0) {
        pvars->layer_count = 0;
    }
    for (i = 0; i < 4; i++) {
        pvars->scroll[i].w0 = 0;
        pvars->scroll[i].w4 = 0;
    }
    pvars->w30 = 0;
    if (pvars->spin_period != *(f32 *)&pvars->w30) {
        if (pvars->spin_period < *(f32 *)&pvars->w30) {
            pvars->spin_period = -pvars->spin_period;
            pvars->spin_direction = -1.0f;
        } else {
            pvars->spin_direction = 1.0f;
        }
        pvars->spin_period = 360.0f / pvars->spin_period * 60.0f;
        pvars->inv_scale_x = 1.0f / pvars->inv_scale_x;
        pvars->inv_scale_y = 1.0f / pvars->inv_scale_y;
    }
    if (pvars->drift_x != 0.0f) {
        pvars->drift_x = pvars->drift_x * 0.020000001f;
    }
    if (pvars->drift_y != 0.0f) {
        pvars->drift_y = pvars->drift_y * 0.020000001f;
    }
    path = map_path_table[pvars->path_index];
    bounds_min = path->pts[0];
    bounds_max = path->pts[0];
    for (k = 1; k < path->count; k++) {
        if (bounds_min.x > path->pts[k].x) {
            bounds_min.x = path->pts[k].x;
        }
        if (bounds_min.y > path->pts[k].y) {
            bounds_min.y = path->pts[k].y;
        }
        if (bounds_min.z > path->pts[k].z) {
            bounds_min.z = path->pts[k].z;
        }
        if (bounds_max.x < path->pts[k].x) {
            bounds_max.x = path->pts[k].x;
        }
        if (bounds_max.y < path->pts[k].y) {
            bounds_max.y = path->pts[k].y;
        }
        if (bounds_max.z < path->pts[k].z) {
            bounds_max.z = path->pts[k].z;
        }
    }
    vec3_lerp((f32 *)&pvars->center, (f32 *)&bounds_min, (f32 *)&bounds_max, 0.5f);
    if (pvars->linked_moby_index != -1) {
        *(u16 *)(moby_array + (pvars->linked_moby_index << 8) + 0x34) |= 0x41;
    }
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L02_003A29D0 */
