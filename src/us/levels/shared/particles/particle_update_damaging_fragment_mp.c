#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D2B70 */
#include "vu0.h"

extern s32 timer_tick_short_us(void *);
extern void particle_free_us(void *);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_jitter_us(f32 *v, f32 r);
extern f32 vec_length_xy_us(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern Particle *particle_spawn_damaging_flame(s32, void *, void *, u32, f32, f32, f32, s32, s32, s32, s32);

extern u8 D_001D7E80_sda;
extern s32 D_001D7E7C_sda;
extern s32 D_001D7E74_sda_005D2B70;
extern s32 D_001D7E78_sda;
extern f32 D_001D7E68_sda;
extern f32 D_001D7E6C_sda;
extern f32 D_001D7E70_sda;
__asm__(".extern D_001D7E68_sda, 4");
__asm__(".extern D_001D7E6C_sda, 4");
__asm__(".extern D_001D7E70_sda, 4");
__asm__(".extern D_001D7E74_sda_005D2B70, 4");
__asm__(".extern D_001D7E78_sda, 4");

/* Updates a type 124 particle (probably a burning fragment): fades and resizes it over its life,
   moves it and settles it on its floor height, sometimes sheds smoke or sparks, and can damage
   what it touches while still visible. */
void particle_update_damaging_fragment_mp_us(Particle *particle) {
    DamagingFlameData *data;
    f32 save;
    f32 t;
    f32 scale;
    f32 top;
    u8 alpha;
    Particle *r;
    s32 n;
    s32 i;
    vu0_v4 v;
    vu0_v4 d;

    if (timer_tick_short_us(&particle->timer) != 0) {
        particle_free_us(particle);
        return;
    }
    data = &particle->data.damaging_flame;
    particle->spin += D_001D7E80_sda;
    save = particle->position.w;
    t = (f32)particle->timer * save;
    alpha = (s32)((f32)data->alpha * t);
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    particle->size = data->end_size + (data->start_size - data->end_size) * t;
    scale = particle->size / 500000.0f;
    if (0.0f < data->velocity.w && data->velocity.z < 0.0f) {
        f32 dz;
        top = data->velocity.w + scale;
        dz = top - particle->position.z;
        if (data->velocity.z * 5.0f < dz) {
            data->velocity.z = dz / 5.0f;
        }
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(particle->position) : "m"(particle->data.damaging_flame.velocity));
        if (particle->position.z < top) {
            particle->position.z = top;
        }
    } else {
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(particle->position) : "m"(data->velocity));
    }
    if (data->child_chance != 0 && rand_below_mp_us(data->child_chance) == 0) {
        if (rand_below_mp_us(D_001D7E7C_sda) == 0) {
            *(vu0_q *)&v = 0;
            v.z = scale * 0.16666667f;
            r = particle_spawn_damaging_flame(data->owner, &particle->position.x, &v, ((s32)(t * 64.0f) << 24) | 0x202020,
                                  0.0f, particle->size, particle->size * 0.8f, 0x28, 0, 0, 1);
            if (r != 0) {
                r->blend = 0x44;
            }
        } else {
            vu0_v4 *dp;
            f32 spread;
            f32 rad;
            f32 yaw;
            f32 yaw2;
            f32 pitch;

            v = particle->position;
            vec_jitter_us(&v.x, scale);
            rad = DEG_TO_RAD(1.0f);
            dp = &d;
            spread = D_001D7E6C_sda * scale;
            yaw = fast_atan2_us(data->velocity.x, data->velocity.y);
            yaw2 = angle_add_us(yaw, rand_range_mp_us(-(D_001D7E70_sda * rad), D_001D7E70_sda * rad));
            pitch = fast_atan2_us(vec_length_xy_us(&data->velocity), data->velocity.z);
            pitch = angle_add_us(pitch, rand_range_mp_us(0.0f, D_001D7E70_sda * rad));
            dir_from_angles_us(dp, spread, yaw2, pitch);
            n = rand_int_mp_us(D_001D7E74_sda_005D2B70, D_001D7E78_sda);
            r = particle_spawn_damaging_flame(data->owner, &v, dp, particle->color, 0.0f, particle->size, particle->size * D_001D7E68_sda, n, 0, 0, 0);
            if (r != 0) {
                r->texture = particle->texture;
            }
        }
    }
    if (data->damages != 0 && alpha >= 15) {
        n = ball_damage_us(&particle->position.x, 1, (void *)data->owner, 0, scale);
        for (i = 0; i < n; i++) {
        }
    }
    particle->position.w = save;
}
/* localdecomp:end func_L39_005D2B70 */
