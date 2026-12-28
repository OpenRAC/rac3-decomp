#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/particles/particle_update_fire_puff.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"
#include "structs/particles_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_00465878 */
extern s32 level_custom_gravity;
extern u32 frame_counter;
/* Updates a type-0x0F fire or smoke puff: ages it, shrinks its size and lerps its color by the
   life left, then moves it under gravity. With shedding on it throws a child puff on odd frames,
   otherwise it keeps 0.96 of its velocity. */
void particle_update_fire_puff(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 colour_lerp_forward_00465878(s32, s32, f32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    extern f32 rand_range(f32, f32);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern s32 rand_int(s32,s32);
    extern void particle_spawn_fire_puff(void *,void *,s32,s32,s32,s32,s32,s32,s32,f32);
    FirePuffData *data = &particle->data.fire_puff;
    vu0_v4 *position;
    struct { vu0_v4 copy,gravity,jitter,random; } v;
    f32 length;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    position=&particle->position;
    particle->size=(f32)particle->timer*data->start_size/(f32)data->total_life;
    particle->color=colour_lerp_forward_00465878(data->end_color,data->start_color,(f32)particle->timer/(f32)data->total_life);
    vec_add_ab(position,position,&data->velocity);
    if (level_custom_gravity) {
        gravity_direction(position,&v.gravity,0);
        vec_scale(&v.gravity,&v.gravity,data->velocity.w);
        vec_add_ab(&data->velocity,&data->velocity,&v.gravity);
    } else {
        data->velocity.z -= data->velocity.w;
    }
    v.copy=particle->position;
    /* A nonzero position w makes the particle follow the moving platform, starting from its
       second frame. */
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) vec_copy_unless_flag(position,position);
        particle->position.w=2.0f;
    }
    if (data->sheds && (frame_counter & 1)) {
        *(vu0_q *)&v.random=0;
        v.random.x=rand_range(-1.0f,1.0f);
        v.random.y=rand_range(-1.0f,1.0f);
        v.random.z=rand_range(-1.0f,1.0f);
        v.jitter=v.random;
        length=vec_length(&data->velocity);
        vec_set_length(&v.jitter,&v.jitter,length*rand_range(0.15f,0.25f));
        vec_add_ab(&v.jitter,&v.jitter,&data->velocity);
        vec_scale(&v.jitter,&v.jitter,rand_range(0.75f,0.95f));
        particle_spawn_fire_puff(position,&v.jitter,particle->color,data->end_color,(rand_int(15,30)*5+2)/6,0,particle->texture,particle->blend,(s32)particle->position.w,particle->size);
    } else {
        vec_scale(&data->velocity,&data->velocity,0.96f);
    }
}
/* localdecomp:end func_L01_00465878 */

/* localdecomp:start func_L01_00465B30 */

extern f32 frame_load_ratio_l01;
extern u8 *particle_falling_drop_textures[];
extern s32 rand_below(s32);
extern Particle *particle_alloc(s32);
extern u8 random_next(void);

/* Spawns a type-0x10 falling drop at a position with a velocity, start and end colors, size and
   life; kind picks its gravity and texture. Returns it, or 0 if life is 0, the pool is full, or
   it is randomly skipped because the pool is nearly full (probably what `frame_load_ratio_l01`
   measures). */
Particle *particle_spawn_falling_drop(vu0_q *position, vu0_q *velocity, s32 rgba, s32 rgba_end, f32 size, s32 life, s32 kind) {
    Particle *particle;
    FallingDropData *data;
    u8 *texture_entry;

    if (life == 0) {
        return 0;
    }
    {
        if (0.9f < frame_load_ratio_l01) {
            if (rand_below(3) == 0) {
                return 0;
            }
        }
        if (0.95f < frame_load_ratio_l01) {
            if (rand_below(2) == 0) {
                return 0;
            }
        }
        if (1.0f < frame_load_ratio_l01) {
            /* BUG: a random number below 1 is always 0. */
            if (rand_below(1) == 0) {
                return 0;
            }
        }
    }
    particle = particle_alloc(16);
    if (particle != 0) {
        *(vu0_q *)&particle->position = *position;
        particle->color = rgba;
        particle->shape = 0;
        particle->size = size;
        particle->draw_range = 68;
        particle->blend = 68;
        particle->spin = random_next();
        texture_entry = particle_falling_drop_textures[0] + kind;
        if (kind == 3) {
            texture_entry = particle_falling_drop_textures[0];
        }
        data = &particle->data.falling_drop;
        particle->texture = *texture_entry;
        particle->timer = life;
        data->total_life = life;
        data->start_size = size;
        data->start_color = rgba;
        data->end_color = rgba_end;
        data->kind = kind;
        *(vu0_q *)&data->velocity = *velocity;
        data->velocity.w = ((vu0_v4 *) position)->z - 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_00465B30 */

/* localdecomp:start func_L01_00465CD0 */
extern DropGravityTable particle_drop_gravity_table;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DFB4C,4");
/* Updates a type-0x10 falling drop: lerps its color, fades it out near the camera and lets it
   fall. It is freed when its life ends or it drops below its floor height; a kind-1 drop then
   throws a kind-3 drop as a splash. */
void particle_update_falling_drop(Particle *particle)
{
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 colour_lerp_forward_00465CD0(s32,s32,f32);
    extern f32 vec_distance(void *,void *);
    extern f32 rand_range(f32,f32);
    extern s32 rand_int(s32,s32);
    extern Particle *particle_spawn_falling_drop(vu0_q *,vu0_q *,s32,s32,f32,s32,s32);
    struct { vu0_q pos; DropGravityTable gravity; } saved;
    FallingDropData *data=&particle->data.falling_drop;
    s32 alpha,rgba,rgba_end;
    f32 distance,size;
    saved.gravity=particle_drop_gravity_table;
    if(data->kind==3 && frame_load_ratio_l01>0.95f) timer_tick_short(&particle->timer);
    if(timer_tick_short(&particle->timer)) goto destroy;
    particle->color=colour_lerp_forward_00465CD0(data->end_color,data->start_color,(f32)particle->timer/(f32)data->total_life);
    alpha=particle->color>>24;
    distance=vec_distance(&particle->position,&camera_position);
    if(particle->timer<5) alpha=alpha*particle->timer/5;
    if(distance<4.0f) goto destroy;
    if(distance<8.0f) alpha=(s32)((f32)alpha*(distance-4.0f)*0.25f);
    particle->color=(alpha<<24)|(particle->color&0xffffff);
    vec_add_ab(&particle->position,&particle->position,&data->velocity);
    data->velocity.z-=saved.gravity.f[data->kind];
    saved.pos=*(vu0_q *)&particle->position;
    if(particle->position.z<data->velocity.w) {
        if(data->kind==1) {
            rgba=colour_lerp_forward_00465CD0(0x7f000000,0x7f182030,rand_range(0.25f,1.0f));
            rgba_end=colour_lerp_forward_00465CD0(0,0x5f5f5f,rand_range(0.5f,1.0f));
            data->velocity.z=0.0f;
            size=rand_range(200000.0f,300000.0f);
            { s32 life=rand_int(75,125);
            particle_spawn_falling_drop(&particle->position,&data->velocity,rgba,rgba_end,size,life,3); }
        }
        goto destroy;
    }
    goto moved;
destroy:
    particle_free(particle);
    goto done;
moved:
    particle->spin++;
done:;
}
/* localdecomp:end func_L01_00465CD0 */

/* localdecomp:start func_L01_00465F88 */
/* Does nothing; probably the update of a particle type that needs none. */
void particle_update_noop(void) {

}
/* localdecomp:end func_L01_00465F88 */

/* localdecomp:start func_L01_00465F90 */
extern s32 timer_tick_short(void *);
extern void particle_free(Particle *);

/* Updates a flickering particle: its alpha swings up to 0.22 and back, it grows, sinks 0.02 a
   frame and cycles its spin byte. It is freed when the alpha reaches 0 or its life ends. */
void particle_update_sinking_flicker(Particle *particle)
{
    SinkingFlickerData *data = &particle->data.sinking_flicker;
    f32 value;
    f32 alpha_step;

    value = data->alpha + data->alpha_step * 0.0156000007f;
    data->alpha = value;
    if (value <= 0.0f || timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    } else {
        value = data->alpha;
        if (0.22f <= value) {
            alpha_step = data->alpha_step;
            alpha_step = -alpha_step;
            data->alpha_step = alpha_step;
            data->alpha = value + alpha_step * 0.0156000007f;
        }
        particle->size = particle->size + 9828.0f;
        particle->color = (particle->color & 0xFFFFFFu) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase = data->spin_phase + 0.0144000009f;
        if (data->spin_phase > 1.0f)
            data->spin_phase = data->spin_phase - 1.0f;
        particle->spin = (u8)(data->spin_phase * 255.0f);
        particle->position.z = particle->position.z - 0.02f;
    }
}
/* localdecomp:end func_L01_00465F90 */

/* localdecomp:start func_L01_004660F8 */
extern u8 *particle_fire_streak_textures[];
/* Spawns a type-0x13 fire streak at a position moving at a velocity, with its tail two steps
   behind the head and a random brightness. Returns it, or 0 if the pool is full. */
Particle *particle_spawn_fire_streak(vu0_v4 *position, vu0_v4 *velocity) {
    extern Particle *particle_alloc(s32);
    extern s32 rand_below(s32);
    Particle *particle = particle_alloc(19);
    if (particle != 0) {
        u32 rgba = ((rand_below(6) * 6) + 64) | 0x78404000;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        particle->color = rgba;
        particle->tail_color = rgba;
        particle->texture = *particle_fire_streak_textures[0];
        particle->position = *position;
        particle->data.fire_streak.velocity = *velocity;
        vec_sub_ba(&particle->data.fire_streak.tail, position, &particle->data.fire_streak.velocity);
        vec_sub_ab(&particle->data.fire_streak.tail, &particle->data.fire_streak.tail, &particle->data.fire_streak.velocity);
        particle->data.fire_streak.velocity.w = 6.0f;
        particle->position.w = 0.09f;
        particle->data.fire_streak.tail.w = 0.5f;
    }
    return particle;
}
/* localdecomp:end func_L01_004660F8 */

/* localdecomp:start func_L01_004661F0 */
extern void vec_copy_unless_flag(void *, void *);

/* Updates a type-0x13 fire streak: moves both ends by the velocity and takes the velocity's w
   off the alpha, freeing it once the alpha wraps below zero. */
void particle_update_fire_streak(Particle *particle) {
    vu0_v4 *head = &particle->position;
    vu0_v4 *tail = &particle->data.fire_streak.tail;
    vu0_v4 *velocity = &particle->data.fire_streak.velocity;
    s32 rgba;

    vec_add_ba(head, head, velocity);
    vec_add_ba(tail, tail, velocity);
    vec_copy_unless_flag(head, head);
    vec_copy_unless_flag(tail, tail);
    rgba = particle->color - ((s32)velocity->w << 24);
    particle->color = rgba;
    particle->tail_color = rgba;
    if (rgba < 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004661F0 */

/* localdecomp:start func_L01_00466290 */
/* Updates a flickering particle that can home in on a joint of a moby while circling its path on
   a shrinking radius; it is freed once it passes the joint. Otherwise it flickers like its
   neighbors, shrinking until its alpha or life runs out. */
void particle_update_homing_flicker(Particle *particle)
{
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void vec4_transform(void *, void *, void *);
    extern void moby_point_position(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern f32 vec_local_axis_offset(void *, void *, void *, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    vu0_v4 joint_pos, offset, orbit;
    vu0_q matrix[4];
    HomingFlickerData *data = &particle->data.homing_flicker;
    f32 alpha;
    if (data->radius != 0.0f) {
        vu0_v4 *basis = data->axes;
        vu0_v4 *position = &particle->position;
        matrix[0] = *(vu0_q *)&basis[0];
        matrix[1] = *(vu0_q *)&basis[1];
        matrix[2] = *(vu0_q *)&basis[2];
        offset.y = fast_sin(data->angle) * data->radius;
        offset.z = fast_cos(data->angle) * data->radius;
        offset.x = 0.0f;
        offset.w = 0.0f;
        vec4_transform(&orbit, &offset, matrix);
        vec_sub_ba(position, position, &orbit);
        data->speed += 0.07201200723648071f;
        moby_point_position(data->moby, 0, &joint_pos);
        vec_sub_ab(&offset, &joint_pos, position);
        vec_set_length(&offset, &offset, data->speed);
        vec_add_ba(position, position, &offset);
        data->angle = angle_add(data->angle, 0.6283185482025146f);
        data->radius *= 0.88f;
        offset.y = fast_sin(data->angle) * data->radius;
        offset.z = fast_cos(data->angle) * data->radius;
        offset.x = 0.0f;
        offset.w = 0.0f;
        vec4_transform(&orbit, &offset, matrix);
        vec_add_ab(position, position, &orbit);
        if (vec_local_axis_offset(&joint_pos, &data->moby->matrix[0].x, position, 1) > 0.0f) {
            particle_free(particle);
            return;
        }
    }
    data->alpha += data->alpha_step * 0.013200000859797f;
    if (data->alpha <= 0.0f || timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        alpha = data->alpha;
        if (alpha >= 1.0f) {
            f32 alpha_step = -data->alpha_step;
            data->alpha_step = alpha_step;
            data->alpha = alpha + alpha_step * 0.013200000859797f;
        }
        particle->size += -3528.000244140625f;
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase += 0.007200000341981649f;
        if (data->spin_phase > 1.0f) data->spin_phase -= 1.0f;
        particle->spin = (s32)(data->spin_phase * 255.0f);
    }
}
/* localdecomp:end func_L01_00466290 */

/* localdecomp:start func_L01_00466588 */
extern u8 *particle_trailing_spark_textures[];
/* Spawns a type-0x15 trailing spark at a position with a velocity, start and end colors, life
   and size; a nonzero sheds flag makes it drop smaller sparks. Returns it, or 0 if life is 0 or
   the pool is full. */
Particle *particle_spawn_trailing_spark(vu0_q *position, vu0_q *velocity, s32 rgba, s32 rgba_end, s32 life, s32 sheds, f32 size) {
    Particle *particle;
    FirePuffData *data;
    if (life == 0) {
        return 0;
    }
    particle = particle_alloc(21);
    if (particle != 0) {
        *(vu0_q *)&particle->position = *position;
        particle->color = rgba;
        particle->shape = 0;
        particle->size = size;
        particle->draw_range = 164;
        particle->blend = 72;
        particle->spin = random_next();
        particle->texture = *particle_trailing_spark_textures[0];
        data = &particle->data.fire_puff;
        particle->timer = life;
        data->total_life = life;
        data->start_size = size;
        data->start_color = rgba;
        data->end_color = rgba_end;
        data->sheds = sheds;
        *(vu0_q *)&data->velocity = *velocity;
    }
    return particle;
}
/* localdecomp:end func_L01_00466588 */

/* localdecomp:start func_L01_00466678 */
/* Updates a type-0x15 trailing spark: shrinks it and lerps its color by the life left, then
   moves it under gravity. With shedding on it throws a smaller spark on odd frames, otherwise it
   keeps 0.96 of its velocity. */
void particle_update_trailing_spark(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 colour_lerp_forward_00466678(s32, s32, f32);
    extern f32 rand_range(f32 low, f32 high);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_int(s32, s32);
    extern Particle *particle_spawn_trailing_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);
    vu0_v4 position_copy;
    vu0_v4 velocity;
    vu0_v4 random;
    FirePuffData *data = &particle->data.fire_puff;
    f32 inverse_life;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    inverse_life = 1.0f / data->total_life;
    particle->size = particle->timer * data->start_size * inverse_life;
    particle->color = colour_lerp_forward_00466678(data->end_color, data->start_color, particle->timer * inverse_life);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z -= 0.001440000138245523f;
    position_copy = particle->position;
    if (data->sheds && (frame_counter & 1)) {
        f32 speed;
        *(vu0_q *)&random = 0;
        random.x = rand_range(-1.0f, 1.0f);
        random.y = rand_range(-1.0f, 1.0f);
        random.z = rand_range(-1.0f, 1.0f);
        velocity = random;
        speed = vec_length(&data->velocity);
        vec_set_length(&velocity, &velocity, speed * rand_range(0.21f, 0.25f));
        vec_add_ab(&velocity, &velocity, &data->velocity);
        vec_scale(&velocity, &velocity, rand_range(0.75f, 0.95f));
        particle_spawn_trailing_spark(&particle->position, (vu0_q *)&velocity, particle->color, data->end_color, (rand_int(15,20) * 5 + 2) / 6, 0, particle->size);
    } else {
        vec_scale(&data->velocity, &data->velocity, 0.96f);
    }
}
/* localdecomp:end func_L01_00466678 */

/* localdecomp:start func_L01_004668A0 */
extern u8 *particle_growing_puff_textures[];
/* Spawns a type-0x16 puff at a position with a velocity, start and end colors and a life; it
   starts at a fifth of the given size and grows to it over its life. */
void particle_spawn_growing_puff(vu0_v4 *position, vu0_v4 *velocity, s32 rgba, s32 rgba_end, s32 life, f32 size) {
    extern Particle *particle_alloc(s32);
    extern u8 random_next(void);
    Particle *particle = particle_alloc(0x16);
    GrowingPuffData *data;
    if (particle != 0) {
        particle->color = rgba;
        particle->shape = 0;
        particle->draw_range = 0x74;
        particle->blend = 0x44;
        particle->size = size * 0.2f;
        particle->spin = random_next();
        particle->texture = *particle_growing_puff_textures[0];
        data = &particle->data.growing_puff;
        particle->timer = life;
        data->total_life = life;
        data->size_step = (size - particle->size) / life;
        data->start_color = rgba;
        data->end_color = rgba_end;
        particle->data.growing_puff.velocity = *velocity;
        particle->position = *position;
        data->velocity.w = 0.0004960000514984131f;
    }
}
/* localdecomp:end func_L01_004668A0 */

/* localdecomp:start func_L01_004669B0 */

extern u8 *particle_smoke_textures[];
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);

/*
 * A type 0x17 particle, the dark smoke: it appears at position jittered by up to jitter, grows by
 * a factor from grow_min to grow_max a frame and fades in before it fades out.
 */
Particle *particle_spawn_smoke(vu0_v4 *position, s32 spin_rate, vu0_v4 *drift, u32 rgba, s32 fade_start,
                                f32 jitter, f32 grow_min, f32 grow_max, f32 size) {
    Particle *particle = particle_alloc(0x17);
    SmokeData *data;

    if (particle != 0) {
        particle->position = *position;
        particle->shape = 0;
        particle->draw_range = 0x74;
        particle->blend = 0x48;
        particle->color = rgba | 0x20000000;
        data = &particle->data.smoke;
        particle->size = size;
        particle->spin = 0;
        particle->texture = *particle_smoke_textures[0];
        particle->position.x += rand_range_signed(0.0f, jitter);
        particle->position.y += rand_range_signed(0.0f, jitter);
        particle->position.z += rand_range_signed(0.0f, jitter);
        particle->position.w = fade_start;
        particle->timer = 8;
        data->state = 0;
        data->color = rgba;
        if (rand_below(2) != 0) data->spin = spin_rate * 1.2f;
        else data->spin = -spin_rate * 1.2f;
        data->growth = rand_range(grow_min, grow_max);
        data->drift = *drift;
        data->drift.w = 25.0f;
    }
    return particle;
}
/* localdecomp:end func_L01_004669B0 */

/* localdecomp:start func_L01_00466B78 */
/* Updates a type-0x17 smoke particle: moves, spins and grows it and runs its alpha through
   fade-in, fade-out and hold states, freeing it when the last one ends. */
void particle_update_smoke(Particle *particle) {
 extern void vec_copy_unless_flag(void *,void *);
 extern s32 timer_tick_short(void *);
 extern void particle_free(Particle *);
 SmokeData *data=&particle->data.smoke;
 f32 fade;
 s32 elapsed;
 particle->spin+=data->spin;
 vec_add_ab(&particle->position,&particle->position,&particle->data.smoke.drift);
 if(particle->position.w!=0.0f) {
  if(particle->position.w==2.0f) vec_copy_unless_flag(&particle->position,&particle->position);
  particle->position.w=2.0f;
 }
 particle->size*=(data->growth-1.0f)*1.2f+1.0f;
 if(data->state==0) {
  if(timer_tick_short(&particle->timer)) {
   data->state=1;
   particle->timer=17;
   particle->color=data->color|0x7f000000;
  } else {
   particle->color=(((s32)((8-particle->timer)*12.0f)+32)<<24)|data->color;
  }
 } else if(data->state==2) {
  if(timer_tick_short(&particle->timer)) {
   particle_free(particle);
  } else {
   particle->color=((s32)(data->alpha*((f32)particle->timer/data->fade_frames)+0.0f)<<24)|(data->color&0xffffff);
  }
 } else if(data->state==3) {
  timer_tick_short(&particle->timer);
  elapsed=data->fade_frames-particle->timer;
  fade=(f32)elapsed / data->drift.w;
  if(fade>1.0f) fade=1.0f;
  particle->color=((s32)(data->alpha*fade+0.0f)<<24)|(data->color&0xffffff);
  if(data->fade_frames-particle->timer>=(s32)data->drift.w) {
   data->fade_frames-=(s32)data->drift.w;
   data->state=2;
  }
 } else {
  if(timer_tick_short(&particle->timer)) {
   particle_free(particle);
  } else {
   particle->color=((s32)(particle->timer*7.470588207244873f)<<24)|data->color;
  }
 }
}
/* localdecomp:end func_L01_00466B78 */

LINKER_REMNANT("asm/levels", func_L01_00466E38);

/* localdecomp:start func_L01_00466E40 */
/* Updates a particle that follows another: copies the parent's position and spin, derives its
   size from the parent's and its alpha from the parent's alpha plus a ramping bias. It is freed
   when the parent is gone. */
void particle_update_follow_parent(Particle *particle) {
    extern void particle_free(Particle *);
    Particle *parent;
    FollowParentData *data;
    if (particle != 0) {
        parent = particle->data.follow_parent.parent;
        data = &particle->data.follow_parent;
        if (parent == 0 || (parent->shape & 0x80)) {
            particle_free(particle);
        } else {
            particle->position = parent->position;
            particle->spin = parent->spin;
            particle->size = parent->size * data->size_scale + data->size_add;
            data->alpha_add += data->alpha_add_step;
            if (data->alpha_add < 0.0f) {
                data->alpha_add = 0.0f;
            } else {
                if (data->alpha_add > 1.0f) data->alpha_add = 1.0f;
#ifdef VERSION_KR
                {
                    f32 alpha = particle->data.follow_parent.parent->rgba[3];
                    f32 part = alpha * 0.00390625f;
                    alpha = part * data->alpha_scale;
                    alpha = alpha + data->alpha_add;
                    alpha = alpha * 256.0f;
                    particle->color = (particle->color & 0xFFFFFF) |
                        ((s32)alpha << 24);
                }
#else
                particle->color = (particle->color & 0xFFFFFF) |
                    ((s32)((particle->data.follow_parent.parent->rgba[3] * (data->alpha_scale * 0.00390625f) + data->alpha_add) * 256.0f) << 24);
#endif
            }
        }
    }
}
/* localdecomp:end func_L01_00466E40 */

/* localdecomp:start func_L01_00466F50 */

extern u8 *particle_spark_textures[];
extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
extern f32 rand_range(f32 low, f32 high);

/*
 * A type 0x19 particle, a drop or spark at position moving at velocity that falls by gravity,
 * shrinks and stops where it meets the world: white at alpha 0.6 going to red, or to green if
 * green is set; a negative size is a random 5000-30000.
 */
void particle_spawn_spark(vu0_v4 *position, vu0_v4 *velocity, s32 green, f32 size, f32 gravity) {
    Particle *particle = particle_alloc(0x19);

    if (particle != 0) {
        CoolingDropData *data;

        particle->position = *position;
        data = &particle->data.cooling_drop;
        if (!green) {
            particle->color = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            data->red = 1.0f;
            data->green = 1.0f;
            data->blue = 1.0f;
        } else {
            particle->color = colour_from_floats(1.0f, 1.0f, 1.0f, 0.6f);
            data->red = -1.0f;
            data->green = -1.0f;
            data->blue = -1.0f;
        }
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        if (size < 0.0f) particle->size = rand_range(5000.0f, 30000.0f);
        else particle->size = size;
        particle->spin = 0;
        particle->texture = *particle_spark_textures[0];
        data->alpha = 0.6f;
        particle->timer = 0x43;
        data->velocity = *velocity;
        data->velocity.w = gravity;
    }
}
/* localdecomp:end func_L01_00466F50 */

/* localdecomp:start func_L01_004670C8 */
extern u8 *hero_moby[];
extern u8 coll_hit_point_l01[];
__asm__(".extern D_L01_001D673C, 16");
/* Updates a type-0x19 drop or spark: moves it under gravity, shrinks it and fades its color
   toward red, or toward green when the color rates are negative. Where it meets the world it
   stops and doubles in size. */
void particle_update_drop(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void gravity_direction(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern u32 colour_from_floats(f32, f32, f32, f32);
    vu0_v4 next_position, normal;
    CoolingDropData *data;
    f32 r, g, b;
    s32 to_green;
    if (particle == 0) return;
    data = &particle->data.cooling_drop;
    r = data->red; g = data->green; b = data->blue;
    to_green = 0;
    if (r < 0.0f || g < 0.0f || b < 0.0f) {
        r = -r; to_green = 1; g = -g; b = -b;
    }
    vec_copy_unless_flag(&particle->position, &particle->position);
    particle->position.z -= data->velocity.w;
    data->alpha += 0.0f;
    particle->size += -120.00000762939453f;
    vec_add_ab(&next_position, &particle->position, &data->velocity);
    if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
        if (coll_line(&particle->position, &next_position, 6, hero_moby[0], 0)) {
            *(vu0_q *)&particle->position = *(vu0_q *)coll_hit_point_l01;
            qzero(&data->velocity);
            particle->size = particle->size + particle->size;
        } else {
            particle->position = *(vu0_v4 *)&next_position;
            if (level_custom_gravity) {
                gravity_direction(&particle->position, &normal, 0);
                if (data->velocity.w != 0.0f) {
                    vec_scale(&normal, &normal, -data->velocity.w);
                    vec_add_ab(&data->velocity, &data->velocity, &normal);
                } else {
                    vec_scale(&normal, &normal, 0.00907200016f);
                    vec_add_ab(&data->velocity, &data->velocity, &normal);
                }
            } else {
                if (data->velocity.w != 0.0f) data->velocity.z = data->velocity.z + data->velocity.w;
                else data->velocity.z = data->velocity.z + -0.00907200016f;
            }
        }
    }
    if (data->alpha <= 0.0f || timer_tick_short(&particle->timer) || particle->size < 0.0f || next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        particle_free(particle);
        return;
    }
    if (!to_green) {
        r += -0.012f;
        if (r < 0.0f) r = 0.0f;
        g += -0.0360120013f;
        if (g < 0.0f) g = 0.0f;
    } else {
        g += -0.012f;
        if (g < 0.0f) g = 0.0f;
        r += -0.0360120013f;
        if (r < 0.0f) r = 0.0f;
    }
    b += -0.0600000024f;
    if (b < 0.0f) b = 0.0f;
    data->alpha += 0.0f;
    if (data->alpha < 0.0f) data->alpha = 0.0f;
    particle->color = colour_from_floats(r, g, b, data->alpha);
    if (to_green > 0) {
        data->red = -r; data->green = -g; data->blue = -b;
    } else {
        data->red = r; data->green = g; data->blue = b;
    }
    particle->spin--;
}
/* localdecomp:end func_L01_004670C8 */

LINKER_REMNANT("asm/levels", func_L01_004674D0);

/* localdecomp:start func_L01_004674D8 */
/* Updates a particle held on a moby, at its position or just camera-side of one of its joints,
   with a random spin each frame and a fade over the last fifth of its life. It is freed when its
   time runs out or the moby is gone. */
void particle_update_joint_glow(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 rand_int(s32, s32);
    extern void moby_point_position(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    JointGlowData *data;
    vu0_v4 joint_pos, toward_camera;
    if (particle) {
        data = &particle->data.joint_glow;
        if (timer_tick_short(&particle->data.joint_glow.timer) || !particle->data.joint_glow.moby || (s8)particle->data.joint_glow.moby->state < 0) {
            particle_free(particle);
            return;
        }
        if (data->timer < data->total_life/5) {
            particle->color = (particle->color&0xFFFFFF) + ((data->max_alpha * data->timer / (data->total_life/3)) << 24);
        }
        particle->spin = rand_int(0,255);
        if (data->joint == -1) {
            particle->position = particle->data.joint_glow.moby->position;
        } else {
            moby_point_position(particle->data.joint_glow.moby,data->joint,&joint_pos);
            vec_sub_ba(&toward_camera,&camera_position,&joint_pos);
            vec_set_length(&toward_camera,&toward_camera,0.4f);
            vec_add_ab(&particle->position,&joint_pos,&toward_camera);
        }
    }
}
/* localdecomp:end func_L01_004674D8 */

/* localdecomp:start func_L01_00467608 */
extern s32 timer_tick(void *);

/* Moves a particle by its velocity and sets its alpha in proportion to the frames left, freeing
   it when the frame timer runs out. */
void particle_update_linear_fade(Particle *particle) {
    LinearFadeData *data = &particle->data.linear_fade;
    s32 alpha;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    alpha = data->start_alpha * data->frames_left / data->total_life;
    particle->color = (particle->color & 0xFFFFFF) + (alpha << 24);
    if (timer_tick(&particle->data.linear_fade.frames_left) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00467608 */

/* localdecomp:start func_L01_00467688 */
extern u8 *particle_warm_spark_textures[];
/* Spawns a type-0x1C particle near a position with a small random offset and a random warm tint.
   With an orientation it is thrown along that frame's x axis at speed spread, otherwise in a
   random horizontal direction. */
void particle_spawn_warm_spark(void *position, void *orientation, f32 spread) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range(f32, f32);
    extern u8 random_next(void);
    extern void mat4_from_mat3(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    vu0_v4 rotated, offset, velocity;
    vu0_v4 matrix[4];
    Particle *particle = particle_alloc(0x1C);
    WarmSparkData *data;
    s32 r, g, b;
    if (particle) {
        f32 min_jitter = -0.03f;
        data = &particle->data.warm_spark;
        offset.x = rand_range(min_jitter, 0.03f);
        offset.y = rand_range(min_jitter, 0.03f);
        offset.z = 0;
        if (orientation) {
            mat4_from_mat3(matrix, orientation);
            vec4_transform(&rotated, &offset, matrix);
            vec_add_ba(&particle->position, &rotated, position);
        } else {
            vec_add_ba(&particle->position, &offset, position);
        }
        particle->position.z -= 0.05f;
        /* The divisor sign does not change the remainder. */
        r = (s32)random_next() % -96;
        if (!r) r = 1;
        g = ((s32)random_next() % r) % 64;
        if (!g) g = 1;
        b = ((s32)random_next() % g) % 48;
        particle->color = (r + 143) | ((g + 143) << 8) | ((b + 111) << 16);
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *particle_warm_spark_textures[0];
        data->alpha = rand_range(0.0f, 0.0223456006f) + 0.00001f;
        particle->size = rand_range(10080.0f, 19950.0f);
        data->spin_phase = 0;
        particle->timer = 210;
        data->alpha_step = 1.0f;
        qzero(&velocity);
        if (orientation) {
            velocity.x = spread;
            velocity.z = -0.0025f;
            vec_rotate_by_matrix(&data->velocity, &velocity, orientation);
        } else {
            data->velocity.x = rand_range(-spread, spread);
            data->velocity.y = rand_range(-spread, spread);
            data->velocity.z = -0.0025f;
        }
    }
}
/* localdecomp:end func_L01_00467688 */

/* localdecomp:start func_L01_00467910 */
/* Updates a type-0x1C particle: moves it and swings its alpha up to 0.12 and back, growing it
   and cycling its spin byte. It is freed when the alpha drops to 0.0244 or its life ends. */
void particle_update_warm_spark(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    WarmSparkData *data = &particle->data.warm_spark;
    if (data->alpha_step > 0.0f) {
        data->alpha += data->alpha_step * 0.008400000631809235f;
    } else if (data->alpha > 0.03f) {
        data->alpha += data->alpha_step * 0.008400000631809235f;
    } else {
        data->alpha += data->alpha_step * 0.008400000631809235f * 0.2f;
        particle->size += 6552.00048828125f;
    }
    if (data->alpha <= 0.024399999529123306f || timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        if (data->alpha >= 0.12f) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step * 0.008400000631809235f;
        }
        particle->size += 6552.00048828125f;
        particle->color = (particle->color & 0xFFFFFFu) | ((s32)(data->alpha * 255.0f) << 24);
        data->spin_phase += 0.002400000113993883f;
        if (data->spin_phase > 1.0f) data->spin_phase -= 1.0f;
        particle->spin = (s32)(data->spin_phase * 255.0f);
        vec_add_ba(&particle->position, &particle->position, &data->velocity.x);
    }
}
/* localdecomp:end func_L01_00467910 */

/* localdecomp:start func_L01_00467B20 */

extern u8 *particle_joint_glow_textures[];
extern void moby_point_position(void *, s32, void *);

/* Updates a glow attached to a moby's joint: eases its size to 159600, animates a 16-frame
   texture, swings its alpha and pulls it from the joint toward the camera. It is freed when the
   moby is gone, its timer ends or the alpha runs out. */
void particle_update_joint_anim_glow(Particle *particle) {
    extern void vec_set_length(void *, void *, f32);
    PointGlowData *data;
    vu0_v4 joint_pos;
    vu0_v4 toward_camera;

    if (particle == 0) {
        return;
    }
    data = &particle->data.point_glow;
    if (timer_tick_short(&particle->timer) != 0 || particle->data.point_glow.moby == 0 || (s8)particle->data.point_glow.moby->state < 0) {
        particle_free(particle);
        return;
    }
    data->frame = (data->frame + 1) & 0xF;
    if (particle->size < 159600.0f) {
        particle->size += 4788.0f;
        if (159600.0f < particle->size) {
            particle->size = 159600.0f;
        }
    } else if (159600.0f < particle->size) {
        particle->size -= 19152.0f;
        if (particle->size < 159600.0f) {
            particle->size = 159600.0f;
        }
    }
    data->spin_phase += 0.0012f;
    particle->spin = (s32)(data->spin_phase * 255.0f);
    particle->texture = particle_joint_glow_textures[0][data->frame];
    if (particle->size <= 159600.0f || data->alpha_step > 0.0f) {
        data->alpha += data->alpha_step;
    }
    if (particle->size <= 159600.0f) {
        if (0.3f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free(particle);
            return;
        }
    } else {
        if (0.15f < data->alpha) {
            data->alpha_step = -data->alpha_step;
            data->alpha += data->alpha_step;
        } else if (data->alpha < 0.0f) {
            particle_free(particle);
            return;
        }
    }
    particle->color = (particle->color & 0xFFFFFF) + ((s32)(data->alpha * 256.0f) << 24);
    data->camera_pull += (1.0f - data->camera_pull) * 0.21000001f;
    if (data->point == -1) {
        return;
    }
    moby_point_position(data->moby, data->point, &joint_pos);
    vec_sub_ba(&toward_camera, &camera_position, &joint_pos);
    vec_set_length(&toward_camera, &toward_camera, data->camera_pull);
    vec_add_ab(&particle->position, &joint_pos, &toward_camera);
}
/* localdecomp:end func_L01_00467B20 */

LINKER_REMNANT("asm/levels", func_L01_00467DC0);

/* localdecomp:start func_L01_00467DC8 */
extern vu0_v4 coll_resolved_position, coll_hit_normal;
/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and
   world collision, holds it within reach of the link it hangs from and turns its sprite to face
   that link on screen. A flagged link fades out and is freed once nothing follows it. */
void particle_update_chain_link(Particle *particle) {
    extern void vec_set_length(void *,void *,f32);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_length(void *);
    extern s32 coll_sphere_push(void *,s32,s32,f32);
    extern void vec_reflect(void *,void *,void *);
    extern void particle_free(Particle *);
    extern void vec4_transform(void *,void *,void *);
    extern f32 fast_atan2(f32,f32);
    vu0_v4 position, delta, pull;
    ChainLinkData *data = &particle->data.chain_link;
    ChainLinkVars *link_vars;
    u8 *link;
    f32 distance, damping, gain, angle;
    s32 alpha;
    if (data->flags != 255) {
        if ((((u8)data->flags ^ 1) & 1)) {
            link_vars = 0;
            link = data->next;
            qzero(&pull);
            distance = 2.0f;
            damping = 0.15f;
            if (link) link_vars = (ChainLinkVars *)(link + 0x20);
            if (!data->collision) {
                while (link && !(*(unsigned long *)&link_vars->unk_18 & 0x1FFFF00000000UL)) {
                    vec_sub_ab(&position,link + 0x10,&particle->position);
                    vec_set_length(&position,&position,0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.9990000128746033f;
                    vec_add_ab(&pull,&pull,&position);
                    link = link_vars->next;
                    if (link) link_vars = (ChainLinkVars *)(link + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.0700000524520874f;
            if (!link_vars || !link_vars->collision) vec_add_ab(&data->velocity,&data->velocity,&pull);
            else vec_scale(&data->velocity,&data->velocity,0.5f);
            if (data->next) vec_scale(&data->velocity,&data->velocity,damping);
            else vec_scale(&data->velocity,&data->velocity,0.9700000286102295f);
            data->velocity.z -= 0.028800001367926598f;
            vec_add_ab(&position,&particle->position,&data->velocity);
        } else {
            position = particle->position;
        }
        if (data->anchor) {
            vec_sub_ba(&pull,&position,&data->anchor->position);
            if (fabs_asm(vec_length(&pull) - 0.15f) > 0.1f) {
                vec_set_length(&pull,&pull,0.15f);
                vec_add_ab(&position,&pull,&data->anchor->position);
            }
            if (coll_sphere_push(&position,0,0,0.15f)) {
                if (!data->collision) position = coll_resolved_position;
                else position = particle->position;
                data->collision = 1;
            } else data->collision = 0;
            if (data->collision) {
                vec_reflect(&data->velocity,&data->velocity,&coll_hit_normal);
                vec_scale(&data->velocity,&data->velocity,0.95f);
            } else {
                vec_sub_ba(&delta,&position,&particle->position);
                vec_add_ab(&data->velocity,&data->velocity,&delta);
                vec_scale(&data->velocity,&data->velocity,0.5f);
            }
            vec_sub_ba(&delta,&position,&particle->position);
            vec_add_ab(&data->velocity,&data->velocity,&delta);
            vec_scale(&data->velocity,&data->velocity,0.5f);
        }
        particle->position = position;
        if (data->flags & 2) {
            alpha = ((u32)particle->color >> 24) - 2;
            if (alpha > 0) particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
            else if (!data->next) {
                if (data->anchor) data->anchor->data.smoke_puff.end_color = 0;
                particle_free(particle);
                return;
            }
        }
    }
    if (data->anchor) {
        vec_sub_ab(&position,&data->anchor->position,&camera_position);
        vec4_transform(&position,&position,(u8 *)&camera_position - 0x80);
        vec_scale(&position,&position,1.0f / position.w);
        vec_sub_ba(&delta,&particle->position,&camera_position);
        vec4_transform(&delta,&delta,(u8 *)&camera_position - 0x80);
        vec_scale(&delta,&delta,1.0f / delta.w);
        vec_sub_ab(&position,&position,&delta);
        angle = fast_atan2(position.x,position.y);
        particle->spin = (s32)(angle * 128.0f / 3.1415927410125732f) - 32;
    }
}
/* localdecomp:end func_L01_00467DC8 */

LINKER_REMNANT("asm/levels", func_L01_004682B0);

/* localdecomp:start func_L01_004682B8 */
__asm__(".extern D_L01_001D7F14, 4");
__asm__(".extern D_L01_001D7F18, 4");
extern f32 particle_absorb_head_factor __attribute__((section(".sdata")));
extern f32 particle_absorb_tail_factor __attribute__((section(".sdata")));
/* Updates a streak being drawn into a moby: pulls both of its ends toward the moby's position
   and frees it when the ends meet, the head arrives, its life ends or the moby is gone. */
void particle_update_absorbed_streak(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_distance(void *, void *);
    vu0_v4 scaled[2], offset;
    u8 *head, *tail;
    if (!particle->data.absorbed_streak.moby || (u8)particle->data.absorbed_streak.moby->state == 254 || (u8)particle->data.absorbed_streak.moby->state == 253 || timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    vec_sub_ba(&offset, &particle->data.absorbed_streak.moby->position, &particle->position);
    head=&particle->position;
    tail=&particle->data.absorbed_streak.tail;
    scaled[0]=scaled[1]=offset;
    vec_scale(scaled,scaled,(particle_absorb_head_factor-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,&particle->data.absorbed_streak.moby->position);
    particle->position=scaled[1]=offset;
    vec_sub_ba(&offset,&particle->data.absorbed_streak.moby->position,&particle->data.absorbed_streak.tail);
    scaled[0]=scaled[1]=offset;
    vec_scale(scaled,scaled,(particle_absorb_tail_factor-1.0f)*1.2f+1.0f);
    vec_add_ab(&offset,scaled,&particle->data.absorbed_streak.moby->position);
    particle->data.absorbed_streak.tail=scaled[1]=offset;
    if (vec_distance(head,tail)<0.1f || vec_distance(head,&particle->data.absorbed_streak.moby->position)<1.0f) particle_free(particle);
}
/* localdecomp:end func_L01_004682B8 */

LINKER_REMNANT("asm/levels", func_L01_00468460);

/* localdecomp:start func_L01_00468468 */

/* Updates a particle that stays on a moby: swings its alpha, fades its color channels, cycles
   its spin byte and sizes it from the moby's scale. It is freed when the moby is gone or the
   alpha runs out. */
void particle_update_moby_fading_glow(Particle *particle) {
    extern void particle_free(Particle *);
    extern u32 colour_from_floats(f32 r, f32 g, f32 b, f32 a);
    f32 flipped_step;
    f32 red;
    f32 green;
    f32 blue;
    f32 spin_phase;
    f32 alpha;
    f32 alpha_step;
    MobyFadingGlowData *data;
    struct Moby *moby;

    if (particle != 0) {
        moby = (particle->data.moby_fading_glow.moby);
        data = &particle->data.moby_fading_glow;
        if ((moby == 0) || ((((u8)moby->state) & 0xF0) == 0xF0) || ((*(vu0_q *)&particle->position) = (vu0_q) (*(vu0_q *)&moby->position), alpha_step = (data->alpha_step), alpha = (data->alpha) + alpha_step, (data->alpha) = alpha, (alpha < 0.0f))) {
            particle_free(particle);
            return;
        }
        if (alpha > 0.6f) {
            flipped_step = -alpha_step;
            (data->alpha_step) = flipped_step;
            (data->alpha) = (f32) (alpha + flipped_step);
        }
        red = (data->red) + -0.02088f;
        (data->red) = red;
        if (red < 0.0f) {
            (data->red) = 0.0f;
        }
        green = (data->green) + -0.017352002f;
        (data->green) = green;
        if (green < 0.0f) {
            (data->green) = 0.0f;
        }
        blue = (data->blue) + -0.0018000001f;
        (data->blue) = blue;
        if (blue < 0.0f) {
            (data->blue) = 0.0f;
        }
        (particle->color) = colour_from_floats((data->red), (data->green), (data->blue), (data->alpha));
        spin_phase = (data->spin_phase) + 0.00132f;
        (data->spin_phase) = spin_phase;
        if (spin_phase > 1.0f) {
            (data->spin_phase) = (f32) (spin_phase - 1.0f);
        }
        ((s8)particle->spin) = (s8) (s32) ((data->spin_phase) * 255.0f);
        (particle->size) = (f32) (((particle->data.moby_fading_glow.moby->scale) * 100000.0f * 30.0f) + 50000.0f);
    }
}
/* localdecomp:end func_L01_00468468 */

/* localdecomp:start func_L01_00468640 */
/* Frees the particle when its frame timer runs out. */
void particle_update_expire(Particle *particle) {
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00468640 */

/* localdecomp:start func_L01_00468678 */
#include "structs/hero.h"

extern u8 *particle_bubble_textures[];
extern struct Hero hero;
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);

/*
 * A type 0x22 particle, a bubble rising from position at velocity; surface_z is where it pops (-1
 * for the hero's water height, or his z + 0.4 in state 0x30).
 */
Particle *particle_spawn_bubble(vu0_v4 *position, f32 *velocity, u32 rgba, f32 scale, f32 surface_z) {
    Particle *particle = particle_alloc(0x22);
    BubbleData *data;

    if (particle != 0) {
        particle->color = rgba;
        particle->shape = 0;
        data = &particle->data.bubble;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data->wobble_size = rand_range(0.75f, 1.25f) * scale;
        particle->size = 5250.0f;
        particle->spin = rand_int(-10, 10) - 0x80;
        particle->texture = *particle_bubble_textures[0];
        particle->timer = rand_int(0x3A, 0x75);
        if (surface_z == -1.0f) {
            if (hero.state == 0x30) data->surface_z = hero.pos.z + 0.4f;
            else data->surface_z = hero.water_height;
        } else {
            data->surface_z = surface_z;
        }
        data->wobble_phase = rand_angle();
        data->wobble_speed = rand_range(0.03490659f /* 2 degrees */, 0.13962636f /* 8 degrees */);
        data->wobble_amplitude = rand_range(0.010000001f, 0.028f);
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        particle->position = *position;
    }
    return particle;
}
/* localdecomp:end func_L01_00468678 */

/* localdecomp:start func_L01_00468828 */
extern f32 camera_position_yaw[];
/* Updates a type-0x22 bubble: grows it, damps its sideways speed, raises it and wobbles it
   across the camera's view. Above the water height, or at random just below it, its life is cut
   to 10 frames, and it fades over its last 12. */
void particle_update_bubble(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 rand_below(s32);
    extern f32 vec_length_xy(void *);
    extern void set_vector_length_xy(void *, void *, f32);
    extern void approach_float(f32 *, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    BubbleData *data = &particle->data.bubble;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 wobble_bearing, wobble_offset;
    s32 alpha;
    if (timer_tick_short(&particle->timer)) { particle_free(particle); return; }
    if (particle->position.z > data->surface_z) {
        data->velocity[2] = 0;
        if (particle->timer > 10) particle->timer = 10;
    }
    if (particle->position.z + 1.0399999618530273f > data->surface_z) {
        if (rand_below(20) == 0 && particle->timer > 10) particle->timer = 10;
    }
    if (particle->timer < 12) {
        alpha = (u32)particle->color >> 24;
        particle->color = ((alpha * particle->timer / 12) << 24) | (particle->color & 0xFFFFFF);
    }
    particle->size += 1008.0001220703125f;
    if (particle->size > data->wobble_size) particle->size = data->wobble_size;
    velocity[0] = data->velocity[0];
    velocity[1] = data->velocity[1];
    velocity[2] = data->velocity[2];
    set_vector_length_xy(velocity, velocity, vec_length_xy(velocity) * 0.9640000462532043f);
    vec_add_ba(&particle->position, &particle->position, velocity);
    approach_float(&velocity[2], 0.026000000536441803f, 0.0020000000949949026f);
    data->velocity[1] = velocity[1];
    data->velocity[0] = velocity[0];
    data->velocity[2] = velocity[2];
    data->wobble_phase = angle_add(data->wobble_phase, data->wobble_speed);
    wobble_bearing = angle_add(camera_position_yaw[0], 1.5707963705062866f);
    wobble_offset = fast_sin(data->wobble_phase) * data->wobble_amplitude;
    velocity[0] = fast_cos(wobble_bearing) * wobble_offset;
    velocity[1] = fast_sin(wobble_bearing) * wobble_offset;
    velocity[2] = 0.0f;
    vec_add_ab(&particle->position, &particle->position, velocity);
}
/* localdecomp:end func_L01_00468828 */

/* localdecomp:start func_L01_00468A68 */
extern u8 *particle_falling_textures[];

/* Spawns a type-0x23 falling particle at a position with a velocity; mode picks what ends it and
   life is its frame count before it fades. Returns it, or 0 if the pool is full. */
Particle *particle_spawn_falling(vu0_v4 *position, vu0_v4 *velocity, s32 mode, s32 life) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range(f32 low, f32 high);
    Particle *particle = particle_alloc(0x23);
    FallingData *data;

    if (particle != 0) {
        data = &particle->data.falling;
        particle->position = *position;
        particle->shape = 0;
        particle->color = 0x80808080;
        particle->draw_range = 0x12;
        particle->blend = 0x44;
        particle->size = rand_range(10500.0f, 16800.0f);
        particle->texture = *particle_falling_textures[0];
        particle->data.falling.velocity = *velocity;
        data->frames_left = life;
        data->mode = mode;
        data->floor_z = particle->position.z;
        if (mode == 2) {
            data->floor_z = 0;
        }
        data->gravity = rand_range(0.0042000003f, 0.0072000003f);
    }
    return particle;
}
/* localdecomp:end func_L01_00468A68 */

/* localdecomp:start func_L01_00468B70 */
extern f32 hero_water_height[];
extern s32 D_L01_001D7BE4;
extern struct CollResult coll_result[];
/* Updates a type-0x23 falling particle: moves it under gravity and, by mode, ends it on the
   world or at the water height with a ripple or splash. When its life runs out or it sinks below
   its floor it fades out. */
void particle_update_falling(Particle *particle) {
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern s32 collision_hit_material(void);
    extern void particle_spawn_ripple(void *, f32, s32, f32, s32);
    extern void particle_spawn_drifting_puff(void *, s32, f32, f32);
    vu0_q next_position;
    FallingData *data=&particle->data.falling;
    s32 mode=data->mode;
    if (mode==0) {
        vec_add_ab(&particle->position,&particle->position,&particle->data.falling.velocity);
        goto update;
    } else if (mode==1) {
        vec_add_ab(&next_position,&particle->position,&particle->data.falling.velocity);
        if (coll_line(&particle->position,&next_position,2,0,0)) {
            if (!collision_hit_material()) particle_spawn_ripple(coll_hit_point_l01,0.2f,D_L01_001D7BE4,5250.0f,-1);
            goto destroy;
        }
        goto moved;
    } else if (mode==3) {
        vec_add_ab(&particle->position,&particle->position,&particle->data.falling.velocity);
        if (particle->position.z<hero_water_height[0]) {
            s32 texture=D_L01_001D7BE4;
            particle->position.z=hero_water_height[0];
            particle_spawn_ripple(&particle->position,0.2f,texture,5250.0f,-1);
            goto destroy;
        }
        goto update;
    } else {
        vec_add_ab(&next_position,&particle->position,&particle->data.falling.velocity);
        if (coll_line(&particle->position,&next_position,2,0,0)) {
            if (collision_hit_material()) {
                struct CollResult *hit=coll_result;
                hit->pos.z+=0.05f;
                particle_spawn_drifting_puff(&hit->pos,-1,0.25f,3150.0f);
            }
            goto destroy;
        }
        goto moved;
    }
    goto update;
destroy:
    particle_free(particle);
    return;
moved:
    *(vu0_q *)&particle->position=next_position;
update:
    data->velocity.z-=data->gravity;
    particle->spin+=2;
    if (--data->frames_left<=0 || particle->position.z<data->floor_z) {
        s32 rgba=particle->color+0xF0000000;
        particle->color=rgba;
        if (rgba<0) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_00468B70 */

/* localdecomp:start func_L01_00468D98 */
/* Updates a pulsing glow placed just camera-side of its anchor: its color follows the sine of a
   phase above a threshold. It is freed when its owner's flag clears, or after its time ends once
   the pulse is low. */
void particle_update_pulsing_glow(Particle *particle) {
    extern f32 vec_length(f32 *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(f32 *, f32 *, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 colour_lerp_forward_00468D98(s32, s32, f32);
    vu0_v4 toward_camera;
    PulsingGlowData *data = &particle->data.pulsing_glow;
    f32 pulse;
    vec_sub_ab(&toward_camera, &camera_position, &particle->data.pulsing_glow.anchor);
    if (vec_length(&toward_camera.x) > 1.0f) {
        vec_set_length(&toward_camera.x, &toward_camera.x, 0.25f);
    } else {
        vec_scale(&toward_camera.x, &toward_camera.x, 0.25f);
    }
    vec_add_ab(&particle->position, &data->anchor, &toward_camera);
    data->phase = angle_add(data->phase, data->anchor.w);
    pulse = fast_sin(data->phase);
    if (timer_tick_short(&particle->timer)) {
        if (pulse < data->threshold || pulse < -0.9f) goto kill;
    }
    if (*data->active == 0) {
kill:
        *data->active = 0;
        particle_free(particle);
        return;
    }
    if (data->threshold < pulse) {
        particle->color = colour_lerp_forward_00468D98(0, data->color,
            (pulse - data->threshold) / (1.0f - data->threshold));
    } else {
        particle->color = 0;
    }
}
/* localdecomp:end func_L01_00468D98 */

LINKER_REMNANT("asm/levels", func_L01_00468F00);

/* localdecomp:start func_L01_00468F08 */
/* Updates a glow placed just camera-side of its anchor, fading its color up and then back down
   around the middle of its life, and frees it when the timer ends. */
void particle_update_fade_in_out_glow(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_lerp_forward_00468F08(s32, s32, f32);
    extern s32 abs(s32);
    vu0_v4 toward_camera;
    FadeInOutData *data = &particle->data.fade_in_out;
    s32 half_life;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    vec_sub_ba(&toward_camera, &camera_position, &data->anchor);
    if (vec_length(&toward_camera) > 5.0f) {
        vec_set_length(&toward_camera, &toward_camera, 1.25f);
    } else {
        vec_scale(&toward_camera, &toward_camera, 0.25f);
    }
    vec_add_ab(&particle->position, &data->anchor, &toward_camera);
    half_life = data->half_life;
    particle->color = colour_lerp_forward_00468F08(0, data->color, (f32)(half_life - abs(particle->timer - half_life)) / (f32)half_life);
}
/* localdecomp:end func_L01_00468F08 */

LINKER_REMNANT("asm/levels", func_L01_00469010);

/* localdecomp:start func_L01_00469018 */
/* Updates a fading puff: grows and spins it, takes 0.012 off its alpha each frame and moves it
   with velocity damped to 0.976. It is freed when its life or alpha runs out. */
void particle_update_fading_puff(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_scale(void *, void *, f32);
    FadingSmokeData *data = &particle->data.fading_smoke;
    if (timer_tick_short(&particle->timer)) goto destroy;
    particle->size += data->size_step;
    particle->spin++;
    data->alpha -= 0.012f;
    data->alpha = data->alpha < 0.0f ? 0.0f : data->alpha;
    particle->color &= 0xFFFFFF;
    particle->color |= (s32)(data->alpha * 255.0f) << 24;
    if (data->alpha <= 0.0f) {
destroy:
        particle_free(particle);
    } else {
        vec_add_ab(&particle->position, &particle->position, &particle->data.fading_smoke.velocity);
        vec_scale(&data->velocity, &data->velocity, 0.976f);
    }
}
/* localdecomp:end func_L01_00469018 */

LINKER_REMNANT("asm/levels", func_L01_00469128);

/* localdecomp:start func_L01_00469130 */
__asm__(".extern D_L01_001D7F24, 4");
__asm__(".extern D_L01_001D7F20, 4");
__asm__(".extern D_L01_001D7F2C, 1");
__asm__(".extern D_L01_001D7F28, 4");
extern s32 particle_moby_glow_rgba __attribute__((section(".sdata")));
extern f32 particle_moby_glow_size __attribute__((section(".sdata")));
extern u8 particle_moby_glow_spin_step __attribute__((section(".sdata")));
extern f32 particle_moby_glow_camera_pull __attribute__((section(".sdata")));
extern u8 *particle_moby_glow_textures[];
/* Updates a glow held on a moby, just camera-side of it, with color and size from tuning globals
   and a looping animated texture. It is freed when its life is 0. */
void particle_update_moby_anim_glow(Particle *particle) {
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 toward_camera;
    Particle *sprite = particle;
    MobyAnimGlowData *data = &particle->data.moby_anim_glow;
    sprite->color = particle_moby_glow_rgba;
    sprite->size = particle_moby_glow_size;
    sprite->spin += particle_moby_glow_spin_step;
    vec_sub_ba(&toward_camera, &data->moby->position, &camera_position);
    vec_set_length(&toward_camera, &toward_camera, particle_moby_glow_camera_pull);
    vec_add_ba(&particle->position, &data->moby->position, &toward_camera);
    sprite->texture = particle_moby_glow_textures[0][data->frame / 2];
    if (++data->frame >= 31) data->frame = 0;
    if (sprite->timer == 0) particle_free(particle);
}
/* localdecomp:end func_L01_00469130 */

/* localdecomp:start func_L01_00469210 */
extern u8 *particle_split_smoke_textures[];
extern u32 colour_from_floats(f32, f32, f32, f32);

/* Spawns a type-0x28 puff of grey translucent smoke at a position with a velocity, sized by
   scale; flags steer how its update moves and collides it, and skip_moby is left out of its
   collision tests. Returns it, or 0 if the pool is full. */
Particle *particle_spawn_scaled_smoke(vu0_q *position, vu0_q *velocity, u8 flags, s32 skip_moby, u8 scale, s32 render) {
    Particle *particle = particle_alloc(0x28);
    SplitSmokeData *data;
    if (particle) {
        *(vu0_q *)&particle->position = *position;
        data = &particle->data.split_smoke;
        *(vu0_q *)&data->velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = ((render >> 5) << 4) + 4;
        particle->blend = 0x44;
        data->spin_phase = rand_angle();
        particle->spin = (s32)(data->spin_phase * 256.0f);
        particle->texture = particle_split_smoke_textures[0][random_next() & 7];
        data->scale = scale;
        data->flags = flags;
        data->age = 0;
        data->settled_frames = 0;
        if (flags < 5) {
            particle->size = rand_range((data->scale * 0.03125f) * 21000.0f, (data->scale * 0.03125f) * 30000.0f);
            particle->timer = 15 - ((s32 (*)(void))random_next)() % 12;
        } else {
            particle->size = (data->scale * 0.03125f) * 30000.0f;
            particle->timer = 15;
        }
        data->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_00469210 */

/* localdecomp:start func_L01_004693D8 */

extern vu0_v4 coll_hit_point_l01_004693D8[];
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern Particle *particle_spawn_scaled_smoke(vu0_q *, vu0_q *, u8, s32, u8, s32);
extern s32 coll_line(void *, void *, s32, s32, void *);

/* Updates a type-0x28 smoke puff: when its timer ends it breaks into two, and on hitting the
   world it settles on the surface. A settled puff shrinks until it is freed; until then it
   grows. */
void particle_update_splitting_smoke(Particle *particle)
{
    SplitSmokeData *data = &particle->data.split_smoke;
    vu0_v4 next_position, prev_position;
    SmokeCollQuery collision;
    vu0_v4 normal_step;
    Particle *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->timer != 0 && timer_tick_short(&particle->timer)) {
        data->flags |= 0x88;
        spread = particle->size / ((f32)data->scale * 0.03125f * 900000.0f);
        particle->size *= 0.8f;
        vec_scale(&next_position, &data->velocity, rand_range(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->position.x + rand_range(neg_spread, spread);
        prev_position.y = particle->position.y + rand_range(neg_spread, spread);
        prev_position.z = particle->position.z + rand_range(neg_spread, spread);
        next_position.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        next_position.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        next_position.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        child = particle_spawn_scaled_smoke((vu0_q *)&prev_position, (vu0_q *)&next_position, (data->flags & 0x10) | 0x88, data->skip_moby, data->scale, 0x80);
        if (child) {
            child->timer = 2;
            child->size = particle->size;
        }
        vec_scale(&data->velocity, &data->velocity, rand_range(0.5f, 0.7f));
        data->velocity.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        data->velocity.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        data->velocity.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        particle->position.x += rand_range(neg_spread, spread);
        particle->position.y += rand_range(neg_spread, spread);
        particle->position.z += rand_range(neg_spread, spread);
    }
    hit = 0;
    textures = particle_split_smoke_textures[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->timer + data->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->position, &data->velocity);
    if (data->age > 2) {
        vec_sub_ab(&prev_position, &particle->position, &data->velocity);
    } else {
        prev_position = particle->position;
    }
    vec_scale(&collision, &collision, 0.01f);
    flags = data->flags;
    if (flags & 8) {
        if (!(particle->color & 0xFF000000)) goto kill;
        data->flags = flags | 8;
        if (!(data->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 4, data->skip_moby, 0) != 0;
    } else {
        collision.skip_moby = data->skip_moby;
        collision.unk_14 = 0x10001;
        collision.unk_1C = 1.0f;
        collision.velocity = data->velocity;
        if (flags & 0x40) qzero(&collision.velocity);
        collision.unk_20 = 1;
        if (!(flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, data->skip_moby, &collision) != 0;
    }
    if (hit) {
        vec_set_length(&normal_step, &coll_hit_point_l01_004693D8[2], 1.0f);
        vec_reflect(&data->velocity, &data->velocity, &coll_hit_point_l01_004693D8[2]);
        vec_scale(&data->velocity, &data->velocity, 0.02f);
        vec_set_length(&normal_step, &coll_hit_point_l01_004693D8[2], 0.055f);
        vec_add_ab(&particle->position, &coll_hit_point_l01_004693D8[0], &normal_step);
        if (particle->size < 200000.0f && !(data->flags & 8)) particle->size += particle->size;
        data->flags |= 8;
    } else {
        particle->position = next_position;
    }
    if (data->flags & 8) {
        data->settled_frames++;
        particle->size -= ((f32)data->scale * 0.03125f * 270000.0f - (f32)data->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f * 1.25f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free(particle);
            return;
        }
    } else {
        particle->size += ((f32)data->scale * 0.03125f * 270000.0f - (f32)data->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f;
    }
    alpha = (f32)data->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (data->flags & 8) alpha /= (f32)data->settled_frames / 7.0f + 1.0f;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    data->velocity.z += 0.011520001f;
    if (data->age > 21 || (data->flags & 8)) {
        data->velocity.x *= 0.95f;
        data->velocity.y *= 0.95f;
    }
    { u8 flags_now = data->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        data->velocity.z += 0.011520001f;
        data->spin_phase += spin_direction * -0.012f / (f32)data->settled_frames;
    } else {
        data->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < data->spin_phase) data->spin_phase -= 1.0f;
    if (data->spin_phase < 0.0f) data->spin_phase += 1.0f;
    particle->spin = (s32)(data->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_004693D8 */

/* localdecomp:start func_L01_00469BD0 */

/* Frees the particle when its frame timer runs out; a timer of -1 never does. */
void particle_update_expire_unless_permanent(Particle *particle) {
    if (particle->timer != -1 && timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00469BD0 */

/* localdecomp:start func_L01_00469C18 */

static __inline__ s32 remainder_00469C18(s32 value, s32 divisor) {
    return value % divisor;
}
/* Spawns a type-0x2A puff of grey translucent smoke at a position with a velocity; flags steer
   how its update treats it, and skip_moby is left out of its collision tests. Returns it, or 0
   if the pool is full. */
Particle *particle_spawn_fading_split_smoke(vu0_q *position, vu0_q *velocity, u8 flags, s32 skip_moby) {
    extern Particle *particle_alloc(s32);
    extern u32 colour_from_floats(f32, f32, f32, f32);
    extern f32 rand_range(f32, f32);
    extern u8 random_next(void);
    Particle *particle = particle_alloc(42);
    SplitSmokeData *data;
    if (particle != 0) {
        *(vu0_q *)&particle->position = *position;
        data = &particle->data.split_smoke;
        *(vu0_q *)&particle->data.split_smoke.velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data->spin_phase = rand_range(0.0f, 1.0f);
        particle->spin = (s32)(data->spin_phase * 256.0f);
        particle->texture = particle_split_smoke_textures[0][random_next() & 7];
        data->flags = flags;
        data->age = 0;
        data->settled_frames = 0;
        if (flags < 5) {
            particle->size = rand_range(7000.0f, 10000.0f);
            particle->timer = 15 - remainder_00469C18(random_next(), 12);
        } else {
            particle->timer = 15;
            particle->size = 10000.0f;
        }
        data->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_00469C18 */

/* localdecomp:start func_L01_00469D88 */

extern Particle *particle_spawn_fading_split_smoke(vu0_q *, vu0_q *, u8, s32);

/* Updates a type-0x2A smoke puff: when its timer ends it throws off a child puff, and it may
   stop where it meets the world. A stopped puff shrinks until it is freed; until then it grows. */
/* The scratch c is read by `vec_scale` before any field is set (retail's own uninitialised
 * read): the same as rac2 src/pal/game/002C19C0-flags.c part_update_fading_split_spark_pal,
 * whose FastVecScale(&c, &c, 0.01f) is the precedent. */
void particle_update_fading_split_smoke(Particle *particle)
{
    SplitSmokeData *data = &particle->data.split_smoke;
    vu0_v4 next_position, prev_position;
    SmokeCollQuery c;
    Particle *child;
    f32 spread, neg_spread, alpha, s, lo, hi, spin_direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (particle->timer != 0 && timer_tick_short(&particle->timer)) {
        data->flags |= 0x88;
        spread = particle->size / 900000.0f;
        particle->size *= 0.8f;
        vec_scale(&next_position, &data->velocity, rand_range(0.5f, 0.7f));
        neg_spread = -spread;
        prev_position.x = particle->position.x + rand_range(neg_spread, spread);
        prev_position.y = particle->position.y + rand_range(neg_spread, spread);
        prev_position.z = particle->position.z + rand_range(neg_spread, spread);
        next_position.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        next_position.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        next_position.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        child = particle_spawn_fading_split_smoke((vu0_q *)&prev_position, (vu0_q *)&next_position, (data->flags & 0x10) | 0x88, data->skip_moby);
        if (child) {
            child->timer = 2;
            child->size = particle->size;
        }
        vec_scale(&data->velocity, &data->velocity, rand_range(0.5f, 0.7f));
        data->velocity.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        data->velocity.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        data->velocity.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        particle->position.x += rand_range(neg_spread, spread);
        particle->position.y += rand_range(neg_spread, spread);
        particle->position.z += rand_range(neg_spread, spread);
    }
    hit = 0;
    textures = particle_split_smoke_textures[0];
    { s32 frame = particle->texture - textures[0];
    particle->texture = textures[(particle->timer + data->settled_frames + frame) & 7]; }
    vec_add_ab(&next_position, &particle->position, &data->velocity);
    if (data->age > 2) {
        vec_sub_ab(&prev_position, &particle->position, &data->velocity);
    } else {
        prev_position = particle->position;
    }
    vec_scale(&c, &c, 0.01f);
    flags = data->flags;
    if (flags & 8) {
        if (!(particle->color & 0xFF000000)) goto kill;
        data->flags = flags | 8;
        if (!rand_below(3) && !(data->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, data->skip_moby, 0) != 0;
    } else {
        c.skip_moby = data->skip_moby;
        c.unk_1C = 1.0f;
        c.velocity = data->velocity;
        c.unk_14 = 1;
        c.unk_20 = 1;
        if (!rand_below(3) && !(data->flags & 0x10)) hit = coll_line(&prev_position, &next_position, 0, data->skip_moby, &c) != 0;
    }
    if (hit) data->flags |= 8;
    else particle->position = next_position;
    if (data->flags & 8) {
        data->settled_frames++;
        particle->size -= 26000.002f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free(particle);
            return;
        }
    } else {
        particle->size += 20800.002f;
    }
    alpha = (f32)data->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) alpha = 0.0f;
    if (0.08f < alpha) alpha = 0.08f;
    if (data->flags & 8) alpha /= (f32)data->settled_frames / 7.0f + 1.0f;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    data->velocity.z += 0.011520001f;
    if (data->age > 21 || (data->flags & 8)) {
        data->velocity.x *= 0.95f;
        data->velocity.y *= 0.95f;
    }
    { u8 flags_now = data->flags;
    spin_direction = -1.0f;
    if (flags_now & 1) spin_direction = 1.0f;
    if (flags_now & 8) {
        data->velocity.z += 0.011520001f;
        data->spin_phase += spin_direction * -0.012f / (f32)data->settled_frames;
    } else {
        data->spin_phase += spin_direction * -0.012f;
    } }
    if (1.0f < data->spin_phase) data->spin_phase -= 1.0f;
    if (data->spin_phase < 0.0f) data->spin_phase += 1.0f;
    particle->spin = (s32)(data->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_00469D88 */

LINKER_REMNANT("asm/levels", func_L01_0046A428);

/* localdecomp:start func_L01_0046A430 */
/* Updates a particle that drifts upward: spins it, rebuilds its color from the stored channels,
   fades its alpha in over 25 frames and out over the rest of its life, then frees it. */
void particle_update_rising_fade(Particle *particle)
{
    extern void particle_free(Particle *);
    RisingFadeData *data = &particle->data.rising_fade;
    s32 age, life;
    f32 ratio, blue_value, red_value, green_value, total;
    u8 green_byte, red_byte, blue_byte, alpha;
    ++particle->timer;
    age = particle->timer;
    life = data->total_life;
    if (age > life) {
        particle_free(particle);
        return;
    }
    total = life;
    ratio = (f32)age / total;
    ratio = 1.0f - ratio;
    red_value = data->rgba[0] + -0.001f * ratio;
    green_value = data->rgba[1] + -0.0011f * ratio;
    blue_value = data->rgba[2] + -0.00111f * ratio;
    blue_byte = blue_value;
    red_byte = red_value;
    green_byte = green_value;
    if (age < 25) {
        ratio = (f32)age / 25.0f;
        alpha = data->rgba[3] * ratio;
    } else {
        ratio = (f32)(age - 25) / (f32)(life - 25);
        ratio = 1.0f - ratio;
        alpha = data->rgba[3] * ratio;
    }
    particle->color = (alpha << 24) | (blue_byte << 16) | (green_byte << 8) | red_byte;
    particle->spin++;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z += 0.0007200000691227615f;
}
/* localdecomp:end func_L01_0046A430 */

/* localdecomp:start func_L01_0046A610 */

extern u8 *particle_ember_textures[];

/*
 * A type 0x2C particle, an ember or spark that fades to nothing over its life, grows a set step a
 * frame, keeps drag of its velocity and falls by gravity; the per-frame rates are scaled by 1.2
 * for PAL's 50 Hz.
 */
Particle *particle_spawn_ember(vu0_v4 *position, f32 *velocity, s32 life, s32 alpha, s32 rgb, s32 spin_step,
                                   f32 size, f32 size_step, f32 drag, f32 gravity, f32 w) {
    Particle *particle = particle_alloc(0x2C);

    if (particle != 0) {
        EmberData *data;

        particle->position = *position;
        particle->size = size;
        particle->position.w = w;
        particle->shape = 0;
        particle->color = (alpha << 24) | rgb;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->spin = rand_below(0xFF);
        particle->texture = *particle_ember_textures[0];
        particle->timer = life;
        data = &particle->data.ember;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        data->spin = spin_step * 1.2f;
        data->size_step = size_step * 1.2f;
        data->drag = (drag - 1.0f) * 1.2f + 1.0f;
        data->rgb[0] = rgb;
        data->rgb[1] = rgb >> 8;
        data->rgb[2] = rgb >> 16;
        data->total_life = life;
        data->start_alpha = alpha;
        data->gravity = gravity;
    }
    return particle;
}
/* localdecomp:end func_L01_0046A610 */

/* localdecomp:start func_L01_0046A798 */
extern f32 hero_gravity_down[];
/* Updates a type-0x2C ember: fades it over its life, moves it with drag and gravity along the
   hero's down direction, and spins and resizes it by its per-frame steps. */
void particle_update_ember(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_copy_unless_flag(void *, void *);
    extern void vec_scale(void *, void *, f32);
    EmberData *data;
    f32 life_left;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 fall[4] __attribute__((aligned(16)));
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    data = &particle->data.ember;
    life_left = (f32)particle->timer / (f32)data->total_life;
    particle->color = ((s32)((f32)data->start_alpha * life_left) << 24) | (data->rgb[2] << 16) | (data->rgb[1] << 8) | data->rgb[0];
    velocity[0] = particle->data.ember.velocity[0];
    velocity[3] = 0.0f;
    velocity[1] = data->velocity[1];
    velocity[2] = data->velocity[2];
    vec_add_ab(&particle->position, &particle->position, velocity);
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) vec_copy_unless_flag(&particle->position, &particle->position);
        particle->position.w = 2.0f;
    }
    vec_scale(fall, hero_gravity_down, data->gravity);
    vec_add_ab(velocity, velocity, fall);
    vec_scale(velocity, velocity, data->drag);
    data->velocity[0] = velocity[0];
    data->velocity[1] = velocity[1];
    data->velocity[2] = velocity[2];
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_0046A798 */
