#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L01_004622D0 */
extern s32 D_L01_001D673C_004622D0;
extern u32 D_L01_001DFBC0_004622D0;
/* Updates a type-0x0F fire or smoke puff: ages it, shrinks its size and lerps its color by the
   life left, then moves it under gravity. With shedding on it throws a child puff on odd frames,
   otherwise it keeps 0.96 of its velocity. */
void particle_update_fire_puff_us(Particle *particle) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(Particle *);
    extern s32 func_L01_00444338_004622D0(s32, s32, f32);
    extern void gravity_direction_us(void *, void *, s32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern f32 vec_length_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 rand_int_us(s32,s32);
    extern void particle_spawn_fire_puff_us(void *,void *,s32,s32,s32,s32,s32,s32,s32,f32);
    FirePuffData *data = &particle->data.fire_puff;
    vu0_v4 *pos;
    struct { vu0_v4 copy,gravity,jitter,random; } v;
    f32 length;
    if (timer_tick_short_us(&particle->timer)) {
        particle_free_us(particle);
        return;
    }
    pos=&particle->position;
    particle->size=(f32)particle->timer*data->start_size/(f32)data->total_life;
    particle->color=func_L01_00444338_004622D0(data->end_color,data->start_color,(f32)particle->timer/(f32)data->total_life);
    vec_add_ab(pos,pos,&data->velocity);
    if (D_L01_001D673C_004622D0) {
        gravity_direction_us(pos,&v.gravity,0);
        vec_scale_us(&v.gravity,&v.gravity,data->velocity.w);
        vec_add_ab(&data->velocity,&data->velocity,&v.gravity);
    } else {
        data->velocity.z -= data->velocity.w;
    }
    v.copy=particle->position;
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) vec_copy_unless_flag(pos,pos);
        particle->position.w=2.0f;
    }
    if (data->sheds && (D_L01_001DFBC0_004622D0 & 1)) {
        *(vu0_q *)&v.random=0;
        v.random.x=rand_range_us(-1.0f,1.0f);
        v.random.y=rand_range_us(-1.0f,1.0f);
        v.random.z=rand_range_us(-1.0f,1.0f);
        v.jitter=v.random;
        length=vec_length_us(&data->velocity);
        vec_set_length_us(&v.jitter,&v.jitter,length*rand_range_us(0.15f,0.25f));
        vec_add_ab(&v.jitter,&v.jitter,&data->velocity);
        vec_scale_us(&v.jitter,&v.jitter,rand_range_us(0.75f,0.95f));
        particle_spawn_fire_puff_us(pos,&v.jitter,particle->color,data->end_color,rand_int_us(15,30),0,particle->texture,particle->blend,(s32)particle->position.w,particle->size);
    } else {
        vec_scale_us(&data->velocity,&data->velocity,0.96f);
    }
}
/* localdecomp:end func_L01_004622D0 */
