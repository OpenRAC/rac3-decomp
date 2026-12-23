#include "common.h"

/* localdecomp:start func_L40_004311A8 */
#include "vu0.h"
extern void func_00382580(void *, f32, f32);
extern s32 func_0038DC20(f32 *, f32);
extern void func_L40_00430DD0(f32, u8 *, s32, s32, s32);
extern s32 D_L40_00247A0C;
__asm__(".extern D_L40_00247A0C, 4");

/* explosion_cluster_effect: when the object is in view (sphere test), spawns D_L40_00247A0C
   explosion bursts, each at a random point around one random base point above the object.
   base_height and base_spread place the base point, burst_spread scatters the bursts around it
   and scale sizes them. Each burst gets sprite_pairs sprite pairs and a 1 in explosion_chance
   chance of a full explosion. view_radius is used for the view test (0x1FF means 0xFF). */
void func_L40_004311A8(u8 *obj, f32 base_height, f32 base_spread, f32 burst_spread, f32 scale, s32 sprite_pairs, s32 view_radius, s32 explosion_chance) {
    vu0_v4 view_sphere;
    vu0_v4 base_point;
    vu0_v4 burst_point;
    f32 test_radius;
    s32 i;
    s32 capped_radius;

    capped_radius = view_radius;
    if (capped_radius == 0x1FF) {
        capped_radius = 0xFF;
    }
    *(vu0_q *)&view_sphere = *(vu0_q *)(obj + 0x10);
    view_sphere.w = scale + scale;
    test_radius = 128.0f;
    if (capped_radius > 0x80) {
        test_radius = (f32)capped_radius;
    }
    if (func_0038DC20(&view_sphere.x, test_radius) >= 0) {
        func_00382580(&base_point, base_spread * 0.8f, base_spread * 1.2f);
        base_point.z += base_height;
        vec_add_ba(&base_point, &base_point, obj + 0x10);
        for (i = 0; i < D_L40_00247A0C; i++) {
            func_00382580(&burst_point, burst_spread * 0.7f, burst_spread * 1.3f);
            vec_add_ab(&burst_point, &base_point, &burst_point);
            func_L40_00430DD0(scale * 0.75f, (u8 *)&burst_point, sprite_pairs, capped_radius, explosion_chance);
        }
    }
}
/* localdecomp:end func_L40_004311A8 */
