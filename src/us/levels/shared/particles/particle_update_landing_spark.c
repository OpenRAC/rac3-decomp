#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_00470348 */
extern u8 *hero_moby[];
extern vu0_q coll_hit_point_us_l01[];
extern s32 level_custom_gravity_us;
extern vu0_v4 D_001A4EC0_00470348;
/* Update of particle type 0x72: falls (or follows the level's gravity) while blending its color.
   Where its path hits something it stops, grows to twice the size, brightens its color to full
   intensity and, by landing mode, makes a ripple or five smoke puffs. Freed when its life or size
   runs out or it leaves the world. */
void particle_update_landing_spark_us(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line_us(void *, void *, s32, u8 *, s32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern void gravity_direction_us(void *, void *, s32);
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    vu0_v4 next, at, velocity;
    LandingSparkData *data;
    Particle *p = particle;
    s32 hit;

    if (particle == 0) return;
    data = &particle->data.landing_spark;
    vec_copy_unless_flag(&particle->position, &particle->position);
    particle->size += -100.0f;
    vec_add_ba(&next, &particle->position, &data->velocity);
    hit = coll_line_us(&particle->position, &next, 2, hero_moby[0], 0) != 0;
    particle->color = colour_lerp_us(data->start_color, data->end_color, 1.0f - (f32)particle->timer / (f32)data->total_life);
    if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max;
            f32 scale;
            s32 color;
            *(vu0_q *)&particle->position = coll_hit_point_us_l01[0];
            qzero(&data->velocity);
            color = particle->color;
            particle->size += particle->size;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = p->rgba[0];
            if (g < r) {
                max = b < r ? r : b;
            } else {
                max = b < g ? g : b;
            }
            scale = 255.0f / (f32)max;
            data->start_color = (alpha << 24) | ((s32)((f32)b * scale) << 16) | ((s32)((f32)g * scale) << 8) |
                     (s32)((f32)r * scale);
            data->total_life = particle->timer;
            switch (data->landing_mode) {
            case 0: break;
            case 1: {
                vu0_v4 *pos = &at;
                f32 size;
                at.x = particle->position.x;
                at.y = particle->position.y;
                at.z = particle->position.z + 0.01f;
                size = rand_range_us(0.01f, 0.15f);
                particle_spawn_ripple(pos, size, 5250.0f, 0, ((rand_below_us(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_v4 *pos = &at;
                vu0_v4 *vel = &velocity;
                s32 i, spin;
                Particle *created;
                f32 speed, size;
                at.x = particle->position.x;
                at.y = particle->position.y;
                at.z = particle->position.z + 0.02f;
                for (i = 0; i < 5; i++) {
                    speed = rand_range_us(0.1f, 0.2f) * 0.0166666675f;
                    vec_scale_us(vel, &D_001A4EC0_00470348, -speed);
                    spin = (s32)rand_range_signed_us(1.0f, 2.0f);
                    size = rand_range_us(0.15f, 0.25f) * 210000.0f;
                    created = particle_spawn_smoke_us(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (created) {
                        SmokeData *extra = &created->data.smoke;
                        created->blend = 0x44;
                        created->timer = 90;
                        created->draw_range = 0x44;
                        extra->drift.w = 5.0f;
                        extra->state = 3;
                        extra->alpha = 48;
                        extra->fade_frames = created->timer;
                    }
                }
                break;
            }
            }
        } else {
            particle->position = next;
            if (level_custom_gravity_us) {
                f32 accel;
                gravity_direction_us(&particle->position, &at, 0);
                accel = data->velocity.w;
                if (accel != 0.0f) {
                    vec_scale_us(&at, &at, -accel);
                    vec_add_ab(&data->velocity, &data->velocity, &at);
                } else {
                    vec_scale_us(&at, &at, 0.00630000001f);
                    vec_add_ab(&data->velocity, &data->velocity, &at);
                }
            } else {
                f32 accel = data->velocity.w;
                if (accel != 0.0f) {
                    data->velocity.z += accel;
                } else {
                    data->velocity.z += -0.00630000001f;
                }
            }
        }
    }
    if (timer_tick_short_us(&particle->timer) || particle->size < 0.0f || next.x < 0.01f || next.y < 0.01f || next.z < 0.01f) {
        particle_free_us(p);
    } else {
        particle->spin--;
    }
}
/* localdecomp:end func_L01_00470348 */
