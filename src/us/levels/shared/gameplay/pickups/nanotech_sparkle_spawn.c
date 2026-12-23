#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_00301B10 (src/levels/shared/L01_00301B10.c): 0.02 -> 0.0166667 */
#include "vu0.h"

/* localdecomp:start func_L01_00301968 */
extern vu0_v4 D_L01_001E2A40_00301968;
extern vu0_v4 hero_gravity_down_us;
extern f32 nanotech_spark_speed_min_us;
__asm__(".extern D_L01_001DC538, 4");
extern f32 nanotech_spark_speed_max_us;
__asm__(".extern D_L01_001DC53C, 4");
extern s32 nanotech_spark_life_us;
__asm__(".extern D_L01_001DC540, 4");
extern s32 nanotech_spark_color_us;
__asm__(".extern D_L01_001DC544, 4");
extern s32 nanotech_spark_core_color_us;
__asm__(".extern D_L01_001DC548, 4");
extern s32 nanotech_spark_alt_color_us;
__asm__(".extern D_L01_001DC54C, 4");
extern f32 nanotech_spark_size_us;
__asm__(".extern D_L01_001DC550, 4");
extern f32 nanotech_spark_core_size_us;
__asm__(".extern D_L01_001DC554, 4");
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern s32 func_0037E1D8(s32);
extern void func_003886E8(void *, void *, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);

void nanotech_sparkle_spawn(u8 *o) {
    vu0_v4 d;
    vu0_v4 v10;
    vu0_v4 v20;
    u8 *st;
    s32 color;

    vec_sub_ab(&d, &D_L01_001E2A40_00301968, o + 0x10);
    st = *(u8 **)(o + 0x68);
    func_003886E8(&v10, &hero_gravity_down_us, func_0037E250(nanotech_spark_speed_min_us * 0.0166666675f, nanotech_spark_speed_max_us * 0.0166666675f));
    func_00389158(&v20, &v10, &d, func_0037E2A8());
    if (st[0x57] != 0) {
        color = nanotech_spark_alt_color_us;
    } else {
        color = nanotech_spark_color_us;
    }
    particle_spawn_drift(o + 0x10, &v20, color, nanotech_spark_size_us, nanotech_spark_life_us, func_0037E1D8(0xFF) & 0xFF, 1, 0x40, 0);
    particle_spawn_drift(o + 0x10, &v20, nanotech_spark_core_color_us, nanotech_spark_core_size_us, nanotech_spark_life_us, func_0037E1D8(0xFF) & 0xFF, 1, 0x40, 0);
}
/* localdecomp:end func_L01_00301968 */
