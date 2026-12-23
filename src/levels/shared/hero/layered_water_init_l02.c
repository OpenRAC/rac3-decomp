#include "common.h"

typedef struct Obj_003A2C98 {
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
} Obj_003A2C98;

/* localdecomp:start func_L02_003A29D0 */
/* log: start from NTSC-U draft with PAL names */
typedef struct V4_003A29D0 { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A29D0;
typedef struct Mesh_003A29D0 {
    s32 count;
    u8 pad4[0xC];
    V4_003A29D0 pts[1];
} Mesh_003A29D0;
typedef struct Ent_003A29D0 { s32 w0; s32 w4; } Ent_003A29D0;
typedef struct St_003A29D0 {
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
    Ent_003A29D0 scroll[4];
    V4_003A29D0 center;
    u8 pad90[8];
    s32 linked_moby_index;
} St_003A29D0;

extern Mesh_003A29D0 *D_L02_0021C700[];
extern u8 *D_L02_001DE99C;
__asm__(".extern D_L02_001DE99C, 4");
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_L01_004450F0(void *, s32, s32);

/* Initializes the path-shaped water surface: sets up the layer count and scroll offsets,
   converts the spin period, scale and drift to their per-frame forms, stores the center of the
   path's bounding box and sets flags 0x41 on the linked moby. */
void func_L02_003A29D0(u8 *moby, void *vars) {
    St_003A29D0 *pvars = vars;
    V4_003A29D0 bounds_min;
    V4_003A29D0 bounds_max;
    Mesh_003A29D0 *path;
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
    path = D_L02_0021C700[pvars->path_index];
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
    func_0038CDF8((f32 *)&pvars->center, (f32 *)&bounds_min, (f32 *)&bounds_max, 0.5f);
    if (pvars->linked_moby_index != -1) {
        *(u16 *)(D_L02_001DE99C + (pvars->linked_moby_index << 8) + 0x34) |= 0x41;
    }
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L02_003A29D0 */
