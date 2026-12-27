#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern void particle_free_us(Particle *);
extern void func_L01_004C6EC8_00471040(void *, void *);
extern void particle_free_us(Particle *a0);

/* localdecomp:start func_L01_00471040 */
extern f32 streak_tail_speed_scale;
__asm__(".extern D_L01_001D7F88, 4");

/*
 * Update of particle type 0x77, the streak: blends its width towards the end width factor over its
 * life, moves the head by the speed (which drops a little each frame) and the tail by a scaled
 * share of it, and fades in the last frames.
 */
void particle_update_streak_us(Particle *particle) {
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void func_L01_004C6EC8_00471040(void *, void *);
    vu0_v4 delta;
    MovingRayMotion *data = &particle->data.moving_ray.motion;
    vu0_v4 *pos;
    vu0_v4 *tail;
    f32 t, blend;
    s32 alpha;
    if (timer_tick_short_us(&particle->timer)) { particle_free_us(particle); return; }
    t = (f32)particle->timer / (f32)data->fade_frames;
    blend = data->velocity[2] + (1.0f - data->velocity[2]) * t;
    pos = &particle->position;
    particle->position.w = data->velocity[1] * blend;
    data->velocity[0] -= 0.00972222257f;
    tail = &particle->data.moving_ray.tail;
    vec_sub_ba(&delta, pos, tail);
    delta.w = 0;
    vec_set_length_us(&delta, &delta, data->velocity[0]);
    vec_add_ba(pos, pos, &delta);
    vec_set_length_us(&delta, &delta, data->velocity[0] * streak_tail_speed_scale);
    vec_add_ba(tail, tail, &delta);
    func_L01_004C6EC8_00471040(pos, pos);
    func_L01_004C6EC8_00471040(tail, tail);
    if (particle->timer < particle->spin) {
        alpha = (s32)((f32)particle->timer / (f32)particle->spin * 127.0f);
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00471040 */
