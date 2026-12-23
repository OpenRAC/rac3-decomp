#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_00308978 (src/levels/shared/L08_00308978.c) */
/* localdecomp:start func_L08_00308670 */
#include "vu0.h"

__asm__(".extern D_L08_001DC50C, 4");
__asm__(".extern D_L08_001DC510, 4");
__asm__(".extern D_L08_001DC514, 4");
__asm__(".extern D_L08_001DC518, 4");
__asm__(".extern D_L08_001DC51C, 4");
__asm__(".extern D_L08_001DC520, 4");
__asm__(".extern D_L08_001DC524, 4");
__asm__(".extern D_L08_001DC528, 4");
__asm__(".extern D_L08_001DC52C, 4");
__asm__(".extern D_L08_001DC530, 4");
__asm__(".extern D_L08_001DC534, 4");
__asm__(".extern D_L08_001DC538, 4");
__asm__(".extern D_L08_001DC53C, 4");
extern f32 sewer_crystal_spark_speed_min_us;
extern f32 sewer_crystal_spark_speed_max_us;
extern f32 sewer_crystal_scatter_speed_min_us;
extern f32 sewer_crystal_scatter_speed_max_us;
extern s32 sewer_crystal_spark_life_us;
extern s32 sewer_crystal_spark_color_us;
extern s32 sewer_crystal_scatter_color_us;
extern f32 sewer_crystal_spark_size_us;
extern f32 sewer_crystal_scatter_size_us;
extern s32 sewer_crystal_glow_color_from_us;
extern s32 sewer_crystal_glow_color_to_us;
extern s32 sewer_crystal_glow_blend_flag_us;
extern s32 sewer_crystal_glow_texture_us;
extern s32 D_L08_001DEDC0_00308670;
extern vu0_v4 D_L08_001E1CC0_00308670;

extern s32 func_0037E1D8(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003894A0(s32, s32, f32);

void collectable_sparkle(u8 *o) {
    vu0_v4 pos, v10, v20, v30, v40;
    s32 i, j;
    s32 c;
    f32 q;

    *(vu0_q *)&pos = *(vu0_q *)(o + 0x10);
    if (func_0037E1D8(4) == 0) {
        vec_random_direction_length(&v10, sewer_crystal_spark_speed_min_us * 0.0166666675f, sewer_crystal_spark_speed_max_us * 0.0166666675f);
        i = 2;
        particle_spawn_drift(&pos, &v10, sewer_crystal_spark_color_us, sewer_crystal_spark_size_us, sewer_crystal_spark_life_us, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
        do {
            vec_random_direction_length(&v20, sewer_crystal_scatter_speed_min_us * 0.0166666675f, sewer_crystal_scatter_speed_max_us * 0.0166666675f);
            vec_add_ab(&v10, &v10, &v20);
            particle_spawn_drift(&pos, &v10, sewer_crystal_scatter_color_us, sewer_crystal_scatter_size_us, sewer_crystal_spark_life_us, func_0037E1D8(0xFF) & 0xFF, 0, 0x40, 0);
        } while (--i >= 0);
    }
    vec_sub_ba(&v30, &D_L08_001E1CC0_00308670, &pos);
    func_00388830(&v30, &v30, -0.3f);
    func_00388830(&v40, &v30, 0.1f);
    vec_add_ab(&v30, &v30, &pos);
    for (j = 0; j < 4; j++) {
        s32 x = (D_L08_001DEDC0_00308670 + j * 20) & 0xFF;
        s32 r = func_003894A0(sewer_crystal_glow_color_from_us, sewer_crystal_glow_color_to_us, fabs_asm(0.5f - (f32)(255 - x) / 255.0f));
        c = *(u8 *)&D_L08_001DEDC0_00308670;
        if (j & 2) c = c << 1;
        if (j & 1) c = 255 - c;
        particle_spawn_still(&v30, r, c & 0xFF, sewer_crystal_glow_texture_us, sewer_crystal_glow_blend_flag_us, 2, 0,
                          0, ((f32)j + 3.0f) * (*(f32 *)(o + 0x2C) / *(f32 *)(*(u8 **)(o + 0x24) + 0x24)));
        vec_add_ab(&v30, &v30, &v40);
    }
}
/* localdecomp:end func_L08_00308670 */
