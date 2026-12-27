#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern void particle_free_us(Particle *);
extern void func_L01_004C6EC8_00470D50(void *, void *);
extern void particle_free_us(Particle *a0);

/* localdecomp:start func_L01_00470D50 */
void particle_update_slowing_ray_us(Particle *particle)
{
    extern s32 timer_tick_short_us(void *);
    extern void particle_free_us(Particle *);
    extern void vec_set_length_us(void *,void *,f32);
    extern void func_L01_004C6EC8_00470D50(void *,void *);
    vu0_v4 v;
    MovingRayMotion *data=&particle->data.moving_ray.motion;
    u8 *b,*a;
    f32 t;
    s32 alpha;
    if (timer_tick_short_us(&particle->timer)) {particle_free_us(particle);return;}
    if (particle->timer<10) particle->data.moving_ray.motion.velocity[0]-=0.0694444478f;
    vec_sub_ba(&v, &particle->position, &particle->data.moving_ray.tail);
    v.w=0;
    vec_set_length_us(&v,&v,particle->data.moving_ray.motion.velocity[0]);
    a=&particle->position;
    vec_add_ba(a, a, &v);
    vec_set_length_us(&v,&v,particle->data.moving_ray.motion.velocity[0]);
    b=&particle->data.moving_ray.tail;
    vec_add_ba(b, b, &v);
    func_L01_004C6EC8_00470D50(a,a);
    func_L01_004C6EC8_00470D50(b,b);
    t=(f32)particle->timer/(f32)data->fade_frames;
    particle->position.w=data->velocity[1]*(1.0f+(data->velocity[2]-1.0f)*t);
    if (particle->timer<particle->spin) {
        alpha=(s32)(((f32)particle->timer/(f32)particle->spin)*127.0f)<<24;
        particle->color=alpha|(particle->color&0xFFFFFF);
        particle->tail_color=alpha|(particle->tail_color&0xFFFFFF);
    }
}
/* localdecomp:end func_L01_00470D50 */
