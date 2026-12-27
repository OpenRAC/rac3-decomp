#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_005D50A0 */
#include "vu0.h"

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void vec_jitter(f32 *v, f32 r);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern Particle *particle_spawn_damaging_flame(s32, void *, void *, u32, f32, f32, f32, s32, s32, s32, s32);

extern u8 D_001D7EC0_sda;
extern s32 D_001D7EBC_sda;
extern s32 D_001D7EB4_sda;
extern s32 D_001D7EB8_sda;
extern f32 D_001D7EA8_sda;
extern f32 D_001D7EAC_sda;
extern f32 D_001D7EB0_sda;
__asm__(".extern D_001D7EA8_sda, 4");
__asm__(".extern D_001D7EAC_sda, 4");
__asm__(".extern D_001D7EB0_sda, 4");
__asm__(".extern D_001D7EB4_sda, 4");
__asm__(".extern D_001D7EB8_sda, 4");

/* Updates a type 124 particle (probably a burning fragment): fades and resizes it over its life,
   moves it and settles it on its floor height, sometimes sheds smoke or sparks, and can damage
   what it touches while still visible. */
void particle_update_damaging_fragment_mp(Particle *particle) {
    DamagingFlameData *data;
    f32 inv_life;
    f32 life_frac;
    f32 radius;
    f32 floor_top;
    u8 alpha;
    Particle *child;
    s32 count;
    s32 i;
    vu0_v4 spawn_pos;
    vu0_v4 spawn_vel;

    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.damaging_flame;
    particle->spin += D_001D7EC0_sda;
    /* The quadword position adds below also overwrite this fourth word (1 over the total
       lifetime), so it is saved and put back. */
    inv_life = particle->position.w;
    life_frac = (f32)particle->timer * inv_life;
    alpha = (s32)((f32)data->alpha * life_frac);
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    particle->size = data->end_size + (data->start_size - data->end_size) * life_frac;
    radius = particle->size / 500000.0f;
    if (0.0f < data->velocity.w && data->velocity.z < 0.0f) {
        f32 dz;
        floor_top = data->velocity.w + radius;
        dz = floor_top - particle->position.z;
        if (data->velocity.z * 5.0f < dz) {
            data->velocity.z = dz / 5.0f;
        }
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(particle->position) : "m"(particle->data.damaging_flame.velocity));
        if (particle->position.z < floor_top) {
            particle->position.z = floor_top;
        }
    } else {
        __asm__ __volatile__(
            "lqc2 $vf1, %0\n"
            "lqc2 $vf2, %1\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2 $vf1, %0\n"
            : "+m"(particle->position) : "m"(data->velocity));
    }
    if (data->child_chance != 0 && rand_below_mp(data->child_chance) == 0) {
        if (rand_below_mp(D_001D7EBC_sda) == 0) {
            *(vu0_q *)&spawn_pos = 0;
            spawn_pos.z = radius * 0.20000002f;
            child = particle_spawn_damaging_flame(data->owner, &particle->position.x, &spawn_pos, ((s32)(life_frac * 64.0f) << 24) | 0x202020,
                                  0.0f, particle->size, particle->size * 0.8f, 0x21, 0, 0, 1);
            if (child != 0) {
                child->blend = 0x44;
            }
        } else {
            vu0_v4 *spawn_vel_ptr;
            f32 speed;
            f32 deg_to_rad;
            f32 yaw;
            f32 yaw2;
            f32 pitch;

            spawn_pos = particle->position;
            vec_jitter(&spawn_pos.x, radius);
            deg_to_rad = 0.017453292f;
            spawn_vel_ptr = &spawn_vel;
            speed = D_001D7EAC_sda * 1.2f * radius;
            yaw = fast_atan2(data->velocity.x, data->velocity.y);
            yaw2 = angle_add(yaw, rand_range_mp(-(D_001D7EB0_sda * deg_to_rad), D_001D7EB0_sda * deg_to_rad));
            pitch = fast_atan2(vec_length_xy(&data->velocity), data->velocity.z);
            pitch = angle_add(pitch, rand_range_mp(0.0f, D_001D7EB0_sda * deg_to_rad));
            dir_from_angles(spawn_vel_ptr, speed, yaw2, pitch);
            count = rand_int_mp((D_001D7EB4_sda * 5 + 2) / 6, (D_001D7EB8_sda * 5 + 2) / 6);
            child = particle_spawn_damaging_flame(data->owner, &spawn_pos, spawn_vel_ptr, particle->color, 0.0f, particle->size, particle->size * D_001D7EA8_sda, count, 0, 0, 0);
            if (child != 0) {
                child->texture = particle->texture;
            }
        }
    }
    if (data->damages != 0 && alpha >= 15) {
        count = ball_damage(&particle->position.x, 1, (void *)data->owner, 0, radius);
        for (i = 0; i < count; i++) {
        }
    }
    particle->position.w = inv_life;
}
/* localdecomp:end func_L39_005D50A0 */
