#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003D1E30 (src/levels/shared/L01_003D0D48.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 level_cuboids_l01_us;
#include "vu0.h"
extern s32 D_L01_001DFBC0_003D04B0;
#include "vu0.h"
extern s32 level_cuboids_l01_us;
extern s32 D_L01_001DFBC0_003D04B0;


/* localdecomp:start func_L01_003D04B0 */
#include "vu0.h"
typedef struct { u8 pad[0x25C4]; s32 state; } Hero_003D1E30;
extern Hero_003D1E30 hero_us;
extern vu0_v4 camera_transform_us;
extern s32 D_L01_001DFBC0_003D04B0;
extern s32 level_cuboids_l01_us;
extern f32 ride_particle_fade_in_step_us, D_L01_001DF340, ride_particle_mid_interval_us, ride_particle_end_interval_us;
extern f32 ride_particle_mid_progress_us, ride_particle_end_progress_us, ride_particle_min_height_us, ride_particle_spawn_opacity_start_us, ride_particle_spawn_opacity_end_us;
__asm__(".extern D_L01_001DF338, 4");
__asm__(".extern D_L01_001DF340, 4");
__asm__(".extern D_L01_001DF344, 4");
__asm__(".extern D_L01_001DF348, 4");
__asm__(".extern D_L01_001DF34C, 4");
__asm__(".extern D_L01_001DF350, 4");
__asm__(".extern D_L01_001DF354, 4");
__asm__(".extern D_L01_001DF358, 4");
__asm__(".extern D_L01_001DF35C, 4");
void ride_particles_update(u8 *m, u8 *d) {
    extern f32 func_00389380(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern f32 func_0037E2A8(void);
    extern f32 func_00388960(f32);
    extern f32 func_00388978(f32);
    extern void func_003886E8(void *, void *, f32);
    extern u8 *ride_particle_spawn(u8 *, u8 *, f32 *, f32);
    vu0_v4 p, v;
    u8 *prev = 0;
    u8 *node = *(u8 **)(d + 0x13C);
    f32 t, fr, speed, radius, f;
    s32 delay;
    while (node) {
        if (*(f32 *)(node + 8) > camera_transform_us.z) {
            if (prev) *(u8 **)(prev + 0x28) = *(u8 **)(node + 0x28);
            else *(u8 **)(d + 0x13C) = *(u8 **)(node + 0x28);
            *(u8 **)(node + 0x28) = *(u8 **)(d + 0x138);
            *(u8 **)(d + 0x138) = node;
            if (prev) node = *(u8 **)(prev + 0x28);
            else node = *(u8 **)(d + 0x13C);
        } else {
            *(f32 *)(node + 0x18) = func_00389380(*(f32 *)(node + 0x18), *(f32 *)(node + 0x1C));
            if (*(f32 *)(node + 0x14) < 1.0f) {
                *(f32 *)(node + 0x14) += ride_particle_fade_in_step_us;
                if (*(f32 *)(node + 0x14) > 1.0f) *(f32 *)(node + 0x14) = 1.0f;
            }
            prev = node;
            node = *(u8 **)(node + 0x28);
        }
    }
    if (hero_us.state != 0xB0) return;
    if (D_L01_001DFBC0_003D04B0 < *(s32 *)(d + 0x1C)) return;
    t = *(f32 *)(d + 0x30);
    if (t > ride_particle_end_progress_us) return;
    if (t < ride_particle_mid_progress_us) {
        fr = t / ride_particle_mid_progress_us;
        delay = ((s32)(D_L01_001DF340 + (ride_particle_mid_interval_us - D_L01_001DF340) * fr));
    } else {
        fr = (t - ride_particle_mid_progress_us) / (ride_particle_end_progress_us - ride_particle_mid_progress_us);
        delay = ((s32)(ride_particle_mid_interval_us + (ride_particle_end_interval_us - ride_particle_mid_interval_us) * fr));
    }
    speed = ride_particle_spawn_opacity_start_us + (ride_particle_spawn_opacity_end_us - ride_particle_spawn_opacity_start_us) * fr;
    *(s32 *)(d + 0x1C) = D_L01_001DFBC0_003D04B0 + delay;
    if (*(f32 *)(d + 0x20) < 40.0f) {
        *(f32 *)(d + 0x20) += 0.5f;
        if (*(f32 *)(d + 0x20) > 40.0f) *(f32 *)(d + 0x20) = 40.0f;
    }
    f = func_0037E250(0.0f, 1.0f);
    radius = (1.0f - f*f*f)*10.0f + 5.0f;
    p.x = func_00388960(func_0037E2A8()) * radius;
    p.y = func_00388978(func_0037E2A8()) * radius;
    p.z = 0.0f;
    vec_add_ba(&p, &p, &camera_transform_us);
    p.z -= func_0037E250(*(f32 *)(d + 0x20), *(f32 *)(d + 0x20) + 8.0f);
    func_003886E8(&v, m + 0xC0, 8.0f);
    vec_add_ab(&p, &v, &p);
    if (*(f32 *)((*(s32 *)(d + 4) << 7) + level_cuboids_l01_us + 0x38) + ride_particle_min_height_us < p.z)
        ride_particle_spawn(m, d, (f32 *)&p, speed);
}
/* localdecomp:end func_L01_003D04B0 */
