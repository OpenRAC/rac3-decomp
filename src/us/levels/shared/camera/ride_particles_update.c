#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
extern s32 level_cuboids_l01_us;
#include "vu0.h"
extern s32 D_L01_001DFBC0_003D04B0;
#include "vu0.h"
#include "structs/cuboid.h"


/* localdecomp:start func_L01_003D04B0 */
#include "vu0.h"
extern struct Hero hero_us;
extern vu0_v4 camera_transform_us;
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
/* Recycles particles that have risen above the camera and spins and fades in the rest. While the
   hero is in state 0xB0 it also spawns one below the camera at intervals that depend on progress
   along the path. */
void ride_particles_update_us(u8 *m, struct RideParticlesRecord *d) {
    extern f32 angle_add_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void vec_scale_us(void *, void *, f32);
    extern u8 *ride_particle_spawn_us(u8 *, struct RideParticlesRecord *, f32 *, f32);
    vu0_v4 p, v;
    struct RideParticlesRecord2 *prev = 0;
    struct RideParticlesRecord2 *node = d->node_13C;
    f32 t, fr, speed, radius, f;
    s32 delay;
    while (node) {
        if (node->unk_08 > camera_transform_us.z) {
            if (prev) prev->node = node->node;
            else d->node_13C = node->node;
            node->node = d->node_138;
            d->node_138 = node;
            if (prev) node = prev->node;
            else node = d->node_13C;
        } else {
            node->angle = angle_add_us(node->angle, node->angle2);
            if (node->unk_14 < 1.0f) {
                node->unk_14 += ride_particle_fade_in_step_us;
                if (node->unk_14 > 1.0f) node->unk_14 = 1.0f;
            }
            prev = node;
            node = node->node;
        }
    }
    if (hero_us.state != 0xB0) return;
    if (D_L01_001DFBC0_003D04B0 < d->next_frame) return;
    t = d->progress;
    if (t > ride_particle_end_progress_us) return;
    if (t < ride_particle_mid_progress_us) {
        fr = t / ride_particle_mid_progress_us;
        delay = ((s32)(D_L01_001DF340 + (ride_particle_mid_interval_us - D_L01_001DF340) * fr));
    } else {
        fr = (t - ride_particle_mid_progress_us) / (ride_particle_end_progress_us - ride_particle_mid_progress_us);
        delay = ((s32)(ride_particle_mid_interval_us + (ride_particle_end_interval_us - ride_particle_mid_interval_us) * fr));
    }
    speed = ride_particle_spawn_opacity_start_us + (ride_particle_spawn_opacity_end_us - ride_particle_spawn_opacity_start_us) * fr;
    d->next_frame = D_L01_001DFBC0_003D04B0 + delay;
    if (d->unk_20 < 40.0f) {
        d->unk_20 += 0.5f;
        if (d->unk_20 > 40.0f) d->unk_20 = 40.0f;
    }
    f = rand_range_us(0.0f, 1.0f);
    radius = (1.0f - f*f*f)*10.0f + 5.0f;
    p.x = fast_cos_us(rand_angle_us()) * radius;
    p.y = fast_sin_us(rand_angle_us()) * radius;
    p.z = 0.0f;
    vec_add_ba(&p, &p, &camera_transform_us);
    p.z -= rand_range_us(d->unk_20, d->unk_20 + 8.0f);
    vec_scale_us(&v, m + 0xC0, 8.0f);
    vec_add_ab(&p, &v, &p);
    if (((Cuboid *)level_cuboids_l01_us)[d->unk_04].position.z + ride_particle_min_height_us < p.z)
        ride_particle_spawn_us(m, d, (f32 *)&p, speed);
}
/* localdecomp:end func_L01_003D04B0 */
