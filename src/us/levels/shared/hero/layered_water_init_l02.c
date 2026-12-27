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
    s32 unk_14;
    u8 pad18[0x18];
    s32 unk_30;
    u8 pad34[8];
    s32 unk_3C;
    f32 unk_40;
    u8 pad44[4];
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    u8 pad5C[4];
    LayeredWaterScrollOffset unk_60[4];
    vu0_v4 unk_80;
    u8 pad90[8];
    s32 unk_98;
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
    s->unk_14 = s->unk_14 << 1;
    if (s->unk_14 >= 5) {
        s->unk_14 = 4;
    } else if (s->unk_14 < 0) {
        s->unk_14 = 0;
    }
    for (i = 0; i < 4; i++) {
        s->unk_60[i].unk_00 = 0;
        s->unk_60[i].unk_04 = 0;
    }
    s->unk_30 = 0;
    if (s->unk_40 != *(f32 *)&s->unk_30) {
        if (s->unk_40 < *(f32 *)&s->unk_30) {
            s->unk_40 = -s->unk_40;
            s->unk_50 = -1.0f;
        } else {
            s->unk_50 = 1.0f;
        }
        s->unk_40 = 360.0f / s->unk_40 * 60.0f;
        s->unk_48 = 1.0f / s->unk_48;
        s->unk_4C = 1.0f / s->unk_4C;
    }
    if (s->unk_54 != 0.0f) {
        s->unk_54 = s->unk_54 * 0.0166666675f;
    }
    if (s->unk_58 != 0.0f) {
        s->unk_58 = s->unk_58 * 0.0166666675f;
    }
    mesh = map_path_table_florana_us[s->unk_3C];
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
    vec3_lerp_us((f32 *)&s->unk_80, (f32 *)&mn, (f32 *)&mx, 0.5f);
    if (s->unk_98 != -1) {
        ((struct Moby *)(moby_array_base_l02_us + (s->unk_98 << 8)))->mode_flags |= 0x41;
    }
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L02_003A0BF0 */
