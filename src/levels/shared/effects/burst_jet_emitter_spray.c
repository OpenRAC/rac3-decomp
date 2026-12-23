#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003DCF78 */
typedef int u128_t_003DCF78 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003DCF78;
__asm__(".extern D_L05_001DF1DC_sda, 4");
extern f32 D_L05_001DF1DC_sda;
__asm__(".extern D_L05_001DF1D8_sda, 4");
extern f32 D_L05_001DF1D8_sda;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);

/* Emits two bursts of particles from random points on the moby, thrown against its third axis
   with some scatter, then counts down the remaining bursts at pvars +4 and sets the next delay
   (90 to 180 frames at 60 Hz). */
void func_L05_003DCF78(u8 *moby) {
    s32 *pvars;
    V4_003DCF78 base_offset;
    V4_003DCF78 point;
    V4_003DCF78 velocity;
    V4_003DCF78 random_dir;
    f32 size_ratio;
    s32 i;
    s32 count;

    size_ratio = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars = *(s32 **)(moby + 0x68);
    *(u128_t_003DCF78 *)&point = 0;
    point.z = D_L05_001DF1DC_sda;
    base_offset = point;
    func_0038CE20(&base_offset, &base_offset, size_ratio);
    for (i = 0; i < 2; i++) {
        func_0038CE20(&velocity, moby + 0xC0, func_003824E0(-D_L05_001DF1D8_sda, D_L05_001DF1D8_sda) * size_ratio);
        vec_add_ab(&point, &velocity, &base_offset);
        func_0038CE20(&velocity, moby + 0xD0, func_003824E0(-0.6f, 0.6f) * size_ratio);
        vec_add_ab(&point, &velocity, &point);
        *(u128_t_003DCF78 *)&random_dir = 0;
        random_dir.x = func_003824E0(-1.0f, 1.0f);
        random_dir.y = func_003824E0(-1.0f, 1.0f);
        random_dir.z = func_003824E0(-2.0f, 0.0f);
        velocity = random_dir;
        func_0038CE20(&random_dir, moby + 0xE0, -1.0f);
        vec_add_ab(&velocity, &random_dir, &velocity);
        func_0038CF68(&velocity, &velocity, func_003824E0(1.5f, 3.0f) * 0.0200000014f);
        count = func_00382498(3, 6);
        func_L02_003E2E38(moby, &point, 0.0f, &velocity, count, (i & 1) ? 3 : 0, 0.0400000028f, size_ratio, 15.0f, 1.0f, 0);
    }
    pvars[1]--;
    *pvars = (func_00382498(0x5A, 0xB4) * 5 + 2) / 6;
}
/* localdecomp:end func_L05_003DCF78 */
