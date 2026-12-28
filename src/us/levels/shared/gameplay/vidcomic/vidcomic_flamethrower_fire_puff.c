#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

extern s32 D_L30_001DF2C0_00351128;

/* localdecomp:start func_L30_00351128 */
#include "vu0.h"
__asm__(".extern D_L30_001DF2C0_00351128, 16");
__asm__(".extern D_L30_001DDA58, 4");
__asm__(".extern D_L30_001DDA5C, 4");
extern f32 vidcomic_flame_fire_puff_size_us;
extern f32 vidcomic_flame_fire_puff_offset_us;
extern u8 D_L30_001E2120_00351128[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern void vec_scale_us(void *, void *, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u32 colour_swap_channels(u32, s32);
extern s32 rand_int_us(s32, s32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Every tenth frame, spawns a fire puff near the nozzle, thrown in a random direction. */
void vidcomic_flamethrower_fire_puff_us(s32 a0, void *a1, void *a2) {
    vu0_v4 pos;
    vu0_v4 v;
    f32 s;
    f32 a;
    f32 b;
    u32 c1;
    u32 c2;

    if (D_L30_001DF2C0_00351128 % 10 != 0) {
        return;
    }
    s = vidcomic_flame_fire_puff_size_us;
    a = rand_range_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(60.0f));
    b = rand_angle_us();
    vec_scale_us(&v, D_L30_001E2120_00351128, vidcomic_flame_fire_puff_offset_us);
    vec_add_ab(&pos, &v, &pos);
    dir_from_angles_us(&pos, rand_range_us(7.0f, 10.5f) * NTSC_FRAME_TIME * 0.7f, b, a);
    vec_scale_us(&v, D_L30_001E2120_00351128, vidcomic_flame_fire_puff_offset_us);
    vec_add_ba(&pos, &v, &pos);
    vec_add_ba(&pos, &pos, a2);
    c1 = colour_swap_channels(0x4F007FFF, 0);
    c2 = colour_swap_channels(0x1F00007F, 0);
    particle_spawn_fire_puff_us(a1, &pos, c1, c2, rand_int_us(0x28, 0x41), 1, -1, -1, 0, s * 40000.0f);
}
/* localdecomp:end func_L30_00351128 */
