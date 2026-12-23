#include "common.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L05_003C2D08 (src/levels/shared/L05_003C0EA8.c): 0.02 -> 0.0166667 */
#include "vu0.h"

/* localdecomp:start func_L05_003C0C98 */
extern s32 func_00388398(void *);
extern s32 func_003883C8(void *);
extern void draw_callback2_add(void *, void *);
extern void zapper_glow_draw_us(void);
extern void joint_layer_target_scale_by_flag_us(u8 *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 camera_position_l05_us;
__asm__(".extern D_L05_001DEB48, 4");
extern s32 zapper_exhaust_particle_count_us;
__asm__(".extern D_L05_001DEB4C, 4");
extern f32 zapper_exhaust_position_jitter_us;
__asm__(".extern D_L05_001DEB58, 4");
extern f32 zapper_exhaust_speed_min_us;
__asm__(".extern D_L05_001DEB5C, 4");
extern f32 zapper_exhaust_speed_max_us;
__asm__(".extern D_L05_001DEB90, 8");
extern u8 zapper_exhaust_particle_spec_us[8];

/* Steps an enemy moby: ticks its timers, counts frames, adds a draw callback, applies hit
 * reactions, triggers `moby_ground_probe` when the hero is close, and spawns a few jittered particles
 * along its facing. */
void zapper_effects_update(u8 *a0) {
    u8 *v;
    s32 i;
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 d;
    vu0_v4 m[4];

    v = *(u8 **)(a0 + 0x68);
    func_00388398(v + 0x2D0);
    func_003883C8(v + 0x2D4);
    if (*(u16 *)(a0 + 0x96) < 0xFFFF) {
        *(u16 *)(a0 + 0x96) += 1;
    }
    draw_callback2_add(zapper_glow_draw_us, a0);
    joint_layer_target_scale_by_flag_us(a0, v + 0x240, 2, 1, 2.5f);
    if (a0[0x31] != 0 && vec_distance_squared(&camera_position_l05_us, a0 + 0x10) < 1024.0f) {
        moby_ground_probe(a0);
        a0[0x6F] = 0x1E;
    }
    *(vu0_q *)&p = *(vu0_q *)(a0 + 0x10);
    func_00388830(&d, a0 + 0xE0, 0.6f);
    vec_add_ab(&p, &p, &d);
    for (i = 0; i < zapper_exhaust_particle_count_us; i++) {
        func_003BF6A8(&p, zapper_exhaust_position_jitter_us);
        func_00388830(&r, a0 + 0xE0, func_0037E250(zapper_exhaust_speed_min_us, zapper_exhaust_speed_max_us) * 0.0166666675f);
        particle_spawn_type_56(&p, &r, zapper_exhaust_particle_spec_us, func_0037E1D8(2), func_0037E1D8(3) - 1);
    }
}
/* localdecomp:end func_L05_003C0C98 */
