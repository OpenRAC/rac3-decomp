#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_003A29D0 (src/levels/shared/L02_003A29D0.c): 0.02 -> 0.0166667 */
/* localdecomp:start func_L02_003A0BF0 */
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
    s32 w14;
    u8 pad18[0x18];
    s32 w30;
    u8 pad34[8];
    s32 w3C;
    f32 f40;
    u8 pad44[4];
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    LayeredWaterScrollOffset e60[4];
    V4_003A29D0 v80;
    u8 pad90[8];
    s32 w98;
} LayeredWaterSetupVars;

extern LayeredWaterPath *map_path_table_florana_us[];
extern u8 *moby_array_base_l02_us;
__asm__(".extern D_L02_001DEA1C, 4");
extern void func_003886C0(f32 *, f32 *, f32 *, f32);
extern void moby_set_state(void *, s32, s32);

void layered_water_init_us(u8 *a0, void *arg) {
    LayeredWaterSetupVars *s = arg;
    V4_003A29D0 mn;
    V4_003A29D0 mx;
    LayeredWaterPath *mesh;
    s32 i;
    s32 k;

    a0[0x30] = 0xFF;
    s->w14 = s->w14 << 1;
    if (s->w14 >= 5) {
        s->w14 = 4;
    } else if (s->w14 < 0) {
        s->w14 = 0;
    }
    for (i = 0; i < 4; i++) {
        s->e60[i].w0 = 0;
        s->e60[i].w4 = 0;
    }
    s->w30 = 0;
    if (s->f40 != *(f32 *)&s->w30) {
        if (s->f40 < *(f32 *)&s->w30) {
            s->f40 = -s->f40;
            s->f50 = -1.0f;
        } else {
            s->f50 = 1.0f;
        }
        s->f40 = 360.0f / s->f40 * 60.0f;
        s->f48 = 1.0f / s->f48;
        s->f4C = 1.0f / s->f4C;
    }
    if (s->f54 != 0.0f) {
        s->f54 = s->f54 * 0.0166666675f;
    }
    if (s->f58 != 0.0f) {
        s->f58 = s->f58 * 0.0166666675f;
    }
    mesh = map_path_table_florana_us[s->w3C];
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
    func_003886C0((f32 *)&s->v80, (f32 *)&mn, (f32 *)&mx, 0.5f);
    if (s->w98 != -1) {
        *(u16 *)(moby_array_base_l02_us + (s->w98 << 8) + 0x34) |= 0x41;
    }
    moby_set_state(a0, 1, -1);
}
/* localdecomp:end func_L02_003A0BF0 */
