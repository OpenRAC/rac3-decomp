#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_00351D10 (src/levels/shared/L30_00351D10.c) */
/* localdecomp:start func_L30_00350E00 */
#include "vu0.h"
/* log:
 * - straight transcription, j-form vu0.h helpers, ps2as + .extern hints: 94 diff (if/else with two calls)
 * - k loaded before the if, one call after it: 98-202 diff (sched / default+override)
 * - the call and the vadd that follows written out in both arms: gcc cross-jumps [call, vadd]: MATCH
 *   (needs --flags=-mvu0-use-vf0-vf2 --as ps2as)
 */
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern s32 func_0037E208(s32, s32);
extern void particle_spawn_ash_flake_us(void *, void *, s32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_packed_frames_us(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);
extern vu0_v4 D_L30_001E2110_00350E00[];
extern f32 vidcomic_flame_trail_puff_rise_speed_us;
extern f32 vidcomic_flame_trail_puff_y_offset_us;
extern f32 D_L30_001DDA40;
extern f32 D_L30_001DDA1C_00350E00;
extern s32 vidcomic_flame_flake_life_min_us;
extern s32 vidcomic_flame_flake_life_max_us;
extern f32 vidcomic_flame_nozzle_spray_speed_scale_us;
extern f32 vidcomic_flame_nozzle_spray_side_speed_us;
extern u8 vidcomic_flame_nozzle_spray_enabled_us;
extern s32 vidcomic_flame_nozzle_spray_life_us;
extern f32 D_L30_001DDA44;
extern u8 D_L30_001DDA54;

__asm__(".extern D_L30_001DD9AC, 4");
__asm__(".extern D_L30_001DD9B0, 4");
__asm__(".extern D_L30_001DDA40, 4");
__asm__(".extern D_L30_001DDA1C_00350E00, 4");
__asm__(".extern D_L30_001DD99C, 4");
__asm__(".extern D_L30_001DD998, 4");
__asm__(".extern D_L30_001DDA48, 4");
__asm__(".extern D_L30_001DDA4C, 4");
__asm__(".extern D_L30_001DD9B8, 1");
__asm__(".extern D_L30_001DDA50, 4");
__asm__(".extern D_L30_001DDA44, 4");
__asm__(".extern D_L30_001DDA54, 1");

void vidcomic_flamethrower_nozzle_effects(void *a0, void *a1, void *a2) {
    vu0_v4 c;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 e;
    vu0_v4 d;
    f32 s;
    u8 *p;
    s32 col;
    u8 lo;

    func_003886E8(&a, a2, func_0037E250(2.0f, 3.0f));
    a.z += vidcomic_flame_trail_puff_rise_speed_us;
    func_003886E8(&b, &D_L30_001E2110_00350E00[1], -0.3f);
    vec_add_ab(&c, &b, a1);
    c.y += vidcomic_flame_trail_puff_y_offset_us;
    func_003886E8(&b, &D_L30_001E2110_00350E00[1], D_L30_001DDA40);
    vec_add_ba(&a, &b, &a);
    func_003BF6A8(&a, D_L30_001DDA1C_00350E00);
    particle_spawn_ash_flake_us(&c, &a, func_0037E208(vidcomic_flame_flake_life_min_us, vidcomic_flame_flake_life_max_us));
    func_003886E8(&d, &D_L30_001E2110_00350E00[1], -0.2f);
    vec_add_ba(&c, &d, a1);
    b = *(vu0_v4 *)a2;
    func_003886E8(&e, a2, vidcomic_flame_nozzle_spray_speed_scale_us);
    func_003886E8(&d, &D_L30_001E2110_00350E00[0], func_0037E250(1.2f, 2.0f));
    vec_add_ba(&e, &d, &e);
    func_003886E8(&d, &D_L30_001E2110_00350E00[1], 0.15f);
    vec_add_ab(&b, &d, &b);
    if (func_0037E1D8(2)) {
        s = 103.0f;
        func_003886E8(&d, &D_L30_001E2110_00350E00[0], vidcomic_flame_nozzle_spray_side_speed_us);
        vec_add_ab(&b, &d, &b);
    } else {
        s = 110.0f;
        func_003886E8(&d, &D_L30_001E2110_00350E00[0], -vidcomic_flame_nozzle_spray_side_speed_us);
        vec_add_ab(&b, &d, &b);
    }
    if (vidcomic_flame_nozzle_spray_enabled_us) {
        col = func_0037E1D8(2) ? 0x48 : 0x44;
        lo = (s32)(func_0037E250(0.05f, 0.15f) * 128.0f);
        p = particle_spawn_packed_frames_us(&c, &b, &e, col, vidcomic_flame_nozzle_spray_life_us, lo,
                          (s32)(func_0037E250(0.7f, 1.3f) * 128.0f), (s32)s,
                          D_L30_001DDA44 * 0.0166666675f, D_L30_001DDA54, 1);
        if (p != 0) {
            p[3] = func_0037E1D8(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L30_00350E00 */
