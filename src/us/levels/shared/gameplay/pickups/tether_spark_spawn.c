#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_002FE0A0 (src/levels/shared/L01_002F7800.c): particle life 3 instead of 2 */
/* localdecomp:start func_L01_002FE070 */
extern f32 zero_vector_us_l01;
extern u8 *hydra_glow_textures_us[];
extern s32 func_0037E1D8(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_ember_us(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

void tether_spark_spawn_us(f32 *pos, f32 size) {
    f32 point[4];
    u8 *p;
    size *= 210000.0f;
    if (func_0037E1D8(2)) {
        s32 rotation = (s32)rand_range_signed(1.0f, -1.0f);
        p = particle_spawn_ember_us(pos, &zero_vector_us_l01, 3, 6, 0x20FF40, rotation, size * 6.0f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) p[2] = hydra_glow_textures_us[0][1];
    }
    point[0] = pos[0] + rand_range_signed(0.0f, 0.04f);
    point[1] = pos[1] + rand_range_signed(0.0f, 0.04f);
    point[2] = pos[2] + rand_range_signed(0.0f, 0.04f);
    if (func_0037E1D8(2)) {
        s32 rotation = (s32)rand_range_signed(1.0f, -1.0f);
        p = particle_spawn_ember_us(point, &zero_vector_us_l01, 3, 127, 0x20FF40, rotation, size * 2.4f, 500.0f, 1.0f, 0.0f, 2.0f);
        if (p) {
            p[3] = func_0037E1D8(2) ? 72 : 68;
            p[2] = hydra_glow_textures_us[0][0];
        }
    }
}
/* localdecomp:end func_L01_002FE070 */
