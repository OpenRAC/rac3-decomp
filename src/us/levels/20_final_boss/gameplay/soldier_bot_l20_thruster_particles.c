#include "common.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L20_003FF448 (src/levels/20_final_boss/L20_003FF448.c): 1/60 for 0.02, data +0x40 */
/* localdecomp:start func_L20_003FD138 */
#include "vu0.h"

/* follows func_L05_00361498 (level 5, the same particle loop) */
extern void func_003BDA38(void *, s32, void *);
extern void func_003BD9A0(void *, s32, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E1D8(s32);
extern u8 *particle_spawn_type_56(void *, void *, void *, s32, s32);
extern vu0_v4 final_boss_camera_position_us;
__asm__(".extern D_L20_001DF6D8, 8");
extern u8 soldier_bot_l20_thruster_particle_spec_us[8];
__asm__(".extern D_L20_001DF710, 8");
extern u8 soldier_bot_l20_thruster_offsets_us[8];
__asm__(".extern D_L20_001DF6F0, 4");
extern s32 soldier_bot_l20_thruster_particle_count_us;
__asm__(".extern D_L20_001DF6F4, 4");
extern f32 soldier_bot_l20_thruster_position_jitter_us;
__asm__(".extern D_L20_001DF6F8, 4");
extern f32 soldier_bot_l20_thruster_side_speed_min_us;
__asm__(".extern D_L20_001DF6FC, 4");
extern f32 soldier_bot_l20_thruster_side_speed_max_us;
__asm__(".extern D_L20_001DF700, 4");
extern f32 soldier_bot_l20_thruster_z_speed_min_us;
__asm__(".extern D_L20_001DF704, 4");
extern f32 soldier_bot_l20_thruster_z_speed_max_us;
__asm__(".extern D_L20_001DF708, 4");
extern f32 soldier_bot_l20_thruster_camera_pull_us;

void soldier_bot_l20_thruster_particles_us(u8 *a0) {
    u8 *s = *(u8 **)(a0 + 0x68);
    vu0_v4 r;
    vu0_v4 p;
    u8 m[0x40] __attribute__((aligned(16)));
    vu0_v4 o;
    vu0_v4 d;
    s32 i;
    s32 j;

    *(vu0_q *)&r = 0;
    for (i = 0; i < 2; i++) {
        func_003BDA38(*(void **)(s + 0x3EC), 2, &p);
        func_003BD9A0(*(void **)(s + 0x3EC), 2, m);
        func_003888F0(&o, soldier_bot_l20_thruster_offsets_us + i * 16, m);
        vec_add_ab(&p, &p, &o);
        vec_sub_ba(&d, &final_boss_camera_position_us, &p);
        func_00388830(&d, &d, soldier_bot_l20_thruster_camera_pull_us);
        vec_add_ab(&p, &p, &d);
        for (j = 0; j < soldier_bot_l20_thruster_particle_count_us; j++) {
            func_003BF6A8(&p, soldier_bot_l20_thruster_position_jitter_us);
            r.x = func_0037E250(soldier_bot_l20_thruster_side_speed_min_us, soldier_bot_l20_thruster_side_speed_max_us) * 0.016666668f;
            r.y = func_0037E250(soldier_bot_l20_thruster_side_speed_min_us, soldier_bot_l20_thruster_side_speed_max_us) * 0.016666668f;
            r.z = func_0037E250(soldier_bot_l20_thruster_z_speed_min_us, soldier_bot_l20_thruster_z_speed_max_us) * 0.016666668f;
            particle_spawn_type_56(&p, &r, soldier_bot_l20_thruster_particle_spec_us, func_0037E1D8(2), func_0037E1D8(3) - 1);
        }
    }
}
/* localdecomp:end func_L20_003FD138 */
