#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/particles/particle_spawn_ripple.h"
#include "pvars/shared_gameplay.h"
#include "pvars/shared_particles.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/shared_particles_records.h"
#include "vu0.h"
#include "structs/globals_effects.h"
#include "structs/particles_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L01_0046A938 */

extern u8 *ripple_textures[];
extern Particle *particle_alloc(s32 size);
extern s32 rand_below(s32);
extern s32 random_next(void);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Spawns a water ripple (particle type 0x2D) drifting slowly in a random direction across. color
   -1 picks grey with a random low alpha; height, if not null, is a surface the ripple stays on;
   growth is added to its size each frame. Returns the particle, or 0. */
Particle *particle_spawn_ripple(vu0_v4 *pos, s32 height, s32 color, f32 size, f32 growth) {
    Particle *particle = particle_alloc(45);
    if (particle != 0) {
        RippleData *data;
        f32 angle;
        f32 speed;
        s32 rgba;

        particle->position = *pos;
        if (color == -1) {
            rgba = ((rand_below(6) + 20) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        particle->color = rgba;
        particle->draw_range = 33;
        particle->blend = 72;
        particle->shape = 1;
        data = &particle->data.ripple;
        particle->texture = *ripple_textures[0];
        particle->spin = random_next();
        particle->timer = 4;
        particle->size = size * 210000.0f;
        angle = rand_angle();
        speed = rand_range(0.0015f, 0.0025f);
        particle->data.ripple.velocity.x = fast_cos(angle) * speed;
        data->velocity.y = fast_sin(angle) * speed;
        data->surface_height = height;
        data->growth = growth;
        data->velocity.z = 0;
    }
    return particle;
}
/* localdecomp:end func_L01_0046A938 */

/* localdecomp:start func_L01_0046AA88 */

__asm__(".extern D_L01_001D7F30, 4");
extern f32 ripple_surface_lift;
extern void particle_free(Particle *);

/* Update of the water ripple (particle type 0x2D): moves and grows it, holds it just above the
   surface if it has one, takes 1 off its alpha every 4 frames and frees it when the alpha is
   gone or it leaves the 2 to 1021 range on any axis. */
void particle_ripple_update(Particle *particle) {
    RippleData *data = &particle->data.ripple;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f || particle->position.y < 2.0f || particle->position.y > 1021.0f || particle->position.z < 2.0f || particle->position.z > 1021.0f) {
        particle_free(particle);
        return;
    }
    particle->size += data->growth;
    particle->spin++;
    if (data->surface_height != 0) {
        particle->position.z = *data->surface_height + ripple_surface_lift;
    }
    particle->timer--;
    if (particle->timer == 0) {
        particle->color += 0xFF000000;
        particle->timer = 4;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046AA88 */

/* localdecomp:start func_L01_0046ABC0 */

extern u8 *spinning_puff_textures[];

/* Spawns particle type 0x2E at pos, moving by dir each frame, with a random starting roll, grey
   at a random alpha of 38 to 47. surface_height is the height it snaps to when close; spin is
   its roll speed. Returns the particle, or 0. */
Particle *particle_spawn_spinning_puff(vu0_v4 *pos, vu0_v4 *dir, int surface_height, f32 size, f32 spin) {
    Particle *particle = particle_alloc(46);
    SpinningPuffData *data;

    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.spinning_puff;
        particle->color = ((rand_below(10) + 38) << 24) | 0x808080;
        particle->draw_range = 33;
        particle->blend = 72;
        particle->shape = 1;
        particle->texture = *spinning_puff_textures[0];
        particle->timer = 5;
        particle->size = size * 210000.0f;
        data->velocity = *dir;
        data->spin_phase = rand_range(0.0f, 256.0f);
        particle->spin = (int)data->spin_phase;
        data->spin_speed = spin;
        data->surface_height = surface_height;
    }
    return particle;
}
/* localdecomp:end func_L01_0046ABC0 */

/* localdecomp:start func_L01_0046ACD0 */


/* Update of particle type 0x2E: moves and grows it while its spin slowly dies down, snaps it
   just above the surface when within 0.2 of it, fades its alpha and frees it when the alpha is
   gone. */
void particle_spinning_puff_update(Particle *particle) {
    SpinningPuffData *data = &particle->data.spinning_puff;
    f32 surface_z;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->size += 5880.0f;
    data->spin_speed = data->spin_speed * 0.98f;
    data->spin_phase = data->spin_phase + data->spin_speed;
    particle->spin = (s32)data->spin_phase;
    if (data->surface_height != 0) {
        surface_z = *data->surface_height;
        if (fabs_asm(particle->position.z - surface_z) < 0.2f) {
            particle->position.z = surface_z + 0.02f;
        }
    }
    particle->timer--;
    if (particle->timer == 0) {
        particle->color += 0xFF000000;
        particle->timer = 1;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046ACD0 */

/* localdecomp:start func_L01_0046ADE0 */

extern u8 *fading_puff_textures[];

/* Spawns particle type 0x2F at a, moving by b each frame, grey at a random alpha of 40 to 47 and
   with a random roll. Returns the particle, or 0. */
Particle *particle_spawn_fading_puff(vu0_v4 *pos, vu0_v4 *velocity, f32 size) {
    Particle *particle;

    particle = particle_alloc(47);
    if (particle != 0) {
        particle->position = *pos;
        particle->color = ((rand_below(8) + 40) << 24) | 0x808080;
        particle->draw_range = 34;
        particle->blend = 72;
        particle->shape = 0;
        particle->texture = *fading_puff_textures[0];
        particle->size = size;
        particle->data.fading_puff.velocity = *velocity;
        particle->spin = rand_below(256);
    }
    return particle;
}
/* localdecomp:end func_L01_0046ADE0 */

/* localdecomp:start func_L01_0046AE98 */

extern void vec_scale(void *, void *, f32);

/* Update of particle type 0x2F: slows it, moves and grows it, takes 2 off its alpha each frame
   and frees it once the alpha wraps below zero. */
void particle_fading_puff_update(Particle *particle) {
    FadingPuffData *data = &particle->data.fading_puff;
    vec_scale(&data->velocity, &data->velocity, 0.975f);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->size += 14700.0f;
    particle->spin += data->spin;
    particle->color += 0xFE000000;
    if (particle->color < 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046AE98 */

LINKER_REMNANT("asm/levels", func_L01_0046AF30);

/* localdecomp:start func_L01_0046AF38 */

extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick_short(void *);

/* Update of particle type 0x30: rolls and moves it, blends its color between two values
   according to |life x rate - 1|, and frees it when its timer runs out. */
void particle_color_pulse_update(Particle *particle) {
    ColorPulseData *data = &particle->data.color_pulse;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->color = colour_lerp(data->middle_color, data->start_color, fabs_asm((f32)particle->timer * data->blend_rate - 1.0f));
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046AF38 */

LINKER_REMNANT("asm/levels", func_L01_0046AFD0);

/* localdecomp:start func_L01_0046AFD8 */

extern int coll_line(void *, void *, int, int, int);
extern vu0_v4 coll_hit_point_l01_0046AFD8;
/* Update of particle type 0x31, a particle with two ends (probably a streak): moves both, frees
   it when its timer runs out, and when the line between them hits the world puts one end on the
   hit point so it dies on the next tick. */
void particle_two_point_streak_update(Particle *particle) {
    struct ParticleArrayLink *data = &particle->data.two_point_streak.motion;
    vu0_v4 *other_end = &particle->data.two_point_streak.tail;
    vu0_v4 *head = &particle->position;
    vu0_v4 step;

    step.x = *(f32 *)&data->moby;
    step.y = data->point;
    step.z = data->moby_class;
    step.w = 0.0f;
    vec_add_ab(head, head, &step);
    vec_add_ab(other_end, other_end, &step);
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    } else if (coll_line(other_end, head, 0x10, *(s32 *)&data->width, 0) != 0) {
        *head = coll_hit_point_l01_0046AFD8;
        particle->timer = 0;
    }
}
/* localdecomp:end func_L01_0046AFD8 */

/* localdecomp:start func_L01_0046B0B8 */
extern u8 *delayed_gravity_textures[];
extern f32 delayed_gravity_growth_scale;
__asm__(".extern D_L01_001D7F34, 4");

/* Update of particle type 0x32: moves and rolls it, starts applying gravity once its timer has
   run out, grows it when it uses the first texture of its list, and frees it below the floor
   height. */
void particle_delayed_gravity_update(Particle *particle)
{
    DelayedGravityData *data = &particle->data.delayed_gravity;
    if (timer_tick_short(&particle->timer)) {
        data->velocity.z -= data->gravity;
    }
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->spin += data->spin;
    if (particle->texture == delayed_gravity_textures[0][0]) {
        particle->size += delayed_gravity_growth_scale * 0.020000001f * 210000.0f;
    }
    if (particle->position.z < data->floor_z) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046B0B8 */

LINKER_REMNANT("asm/levels", func_L01_0046B190);

/* localdecomp:start func_L01_0046B198 */
extern void vec3_scale_in_place(void *, void *, f32);

/* Update of particle type 0x33: damps its velocity while it rises a little faster each frame,
   takes 2 off its alpha, and frees it when the alpha leaves 1 to 0x5F or its timer runs out.
   Otherwise rolls it and eases its size toward 210000. */
void particle_rising_fade_update(Particle *particle)
{
    vu0_v4 position;
    vu0_q qa;
    vu0_q qb;
    vu0_q qr;
    u32 rgba;
    vu0_v4 *velocity = &particle->data.velocity_only.velocity.x;

    vec3_scale_in_place(&position, velocity, 0.95f);
    velocity->z += 0.002f;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(particle->data.velocity_only.velocity));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qr));
    __asm__("sqc2 %1, %0" : "=m"(position) : "j"(qr));
    rgba = particle->color + 0xFE000000;
    particle->color = rgba;
    if ((rgba & 0xFF000000) - 1 > 0x5EFFFFFF || timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    } else {
        f32 size = particle->size;
        particle->spin++;
        particle->size = size + (210000.0f - size) * 0.07f;
    }
}
/* localdecomp:end func_L01_0046B198 */

/* localdecomp:start func_L01_0046B288 */

extern u8 *gas_cloud_textures[];

/* Spawns a gas cloud (particle type 0x34) just above pos that does not move; its update lerps
   from color and size to end_color and end_size over life frames. Returns the particle, or 0. */
Particle *particle_spawn_gas_cloud(vu0_v4 *pos, s32 color, s32 end_color, s32 life, f32 size, f32 end_size) {
    Particle *particle = particle_alloc(0x34);
    struct ParticleArrayVelocity *data;
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = 0x44;
        particle->draw_range = 0x22;
        particle->shape = 1;
        particle->color = color;
        particle->position.z += 0.05f;
        particle->texture = *gas_cloud_textures[0];
        particle->timer = life;
        particle->size = size * 210000.0f;
        data = &particle->data.gas_cloud;
        particle->spin = rand_below(255);
        *(s32 *)&data->z = color;
        *(s32 *)&data->target = end_color;
        *(f32 *)&data->velocity = size;
        *(f32 *)&data->y = end_size;
        *(f32 *)&data->spin_phase = 1.0f / (f32)life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046B288 */

/* localdecomp:start func_L01_0046B3A8 */

extern void vec_copy_unless_flag(void *, void *);

/* Update of the gas cloud (particle type 0x34): frees it when its timer runs out, else carries
   it with any moving platform and lerps its size and color by the share of life left. */
void particle_update_gas_cloud(Particle *particle) {
    struct ParticleArrayVelocity *data;
    f32 life_left;

    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.gas_cloud;
    vec_copy_unless_flag(&particle->position, &particle->position);
    life_left = particle->timer * *(f32 *)&data->spin_phase;
    particle->color = colour_lerp((s32)data->target, *(s32 *)&data->z, life_left);
    /* t goes from 1 to 0, so target is the starting size and base the final one. */
    particle->size = ((particle->data.gas_cloud.start_size - *(f32 *)&data->y) * life_left + *(f32 *)&data->y) * 210000.0f;
}
/* localdecomp:end func_L01_0046B3A8 */

/* localdecomp:start func_L01_0046B458 */

extern u8 *sparkle_textures[];

/* Spawns a sparkle (particle type 0x35) that goes from start_size at full alpha toward size and
   alpha 0. roll_mode picks the starting roll (0: none, 1: 32, else random), spin is added each
   frame, gravity comes off the vertical speed; a non-zero carry lets moving platforms carry it.
   Returns the particle, or 0. */
Particle *particle_spawn_sparkle(vu0_v4 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, struct VidcomicShot3Vars *velocity, s32 carry, f32 size, f32 start_size, f32 gravity) {
    Particle *particle;
    SparkleData *data;
    f32 *data_velocity;
    u8 texture;

    particle = particle_alloc(53);
    if (particle != 0) {
        data = &particle->data.sparkle;
        particle->position = *pos;
        particle->position.w = (f32)carry;
        particle->position.z += 0.05f;
        particle->blend = 72;
        particle->color = color;
        particle->draw_range = 32;
        particle->shape = 0;
        texture = *sparkle_textures[0];
        particle->timer = life;
        particle->texture = texture;
        particle->size = size * 210000.0f;
        if (roll_mode == 0) {
            particle->spin = 0;
        } else if (roll_mode == 1) {
            particle->spin = 32;
        } else {
            particle->spin = rand_below(255);
        }
        data->end_size = particle->size;
        data->total_life = life;
        data->start_size = start_size * 210000.0f;
        data->spin = spin;
        data->start_alpha = color >> 24;
        data->gravity = gravity;
        data_velocity = data->velocity;
        data_velocity[0] = velocity->velocity.x;
        data_velocity[1] = velocity->velocity.y;
        data_velocity[2] = velocity->velocity.z;
    }
    return particle;
}
/* localdecomp:end func_L01_0046B458 */

/* localdecomp:start func_L01_0046B5F0 */


/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_0046B5F0(vu0_v4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of the sparkle (particle type 0x35): over the first 5 frames goes from its starting
   size to halfway and its alpha to half, then on to the final size and alpha 0. Moves it with
   gravity and frees it outside the 2 to 1021 range or when its timer runs out. */
void particle_sparkle_update(Particle *particle) {
    SparkleData *data = &particle->data.sparkle;
    s32 age;
    s32 alpha;
    s32 base_alpha;
    s32 half_alpha;
    f32 blend;
    vu0_v4 step;

    particle->spin += data->spin;
    age = data->total_life - particle->timer;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * blend;
        half_alpha = data->start_alpha >> 1;
        base_alpha = data->start_alpha;
        alpha = (s32)((f32)base_alpha + (f32)(half_alpha - base_alpha) * blend);
    } else {
        blend = (f32)particle->timer / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
        alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    vcopy3_0046B5F0(&step, data->velocity);
    vec_add_ba(&particle->position, &particle->position, &step);
    data->velocity[2] -= data->gravity;
    if (particle->position.w != step.w) {
        if (particle->position.w == 2.0f) {
            vec_copy_unless_flag(&particle->position, &particle->position);
        }
        particle->position.w = 2.0f;
    }
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f || particle->position.y < 2.0f || particle->position.y > 1021.0f || particle->position.z < 2.0f || particle->position.z > 1021.0f) {
        particle_free(particle);
        return;
    }
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046B5F0 */

LINKER_REMNANT("asm/levels", func_L01_0046B890);

/* localdecomp:start func_L01_0046B898 */
extern u8 ball_touched_mobys[];
extern void func_L01_00477888_0046B898(s32 a0, f32 *a1, f32 *a2, void *a3, f32 f12, f32 f13);
extern s32 colour_from_floats(f32 a, f32 b, f32 c, f32 d);
extern s32 ball_damage_0046B898(void *, s32, void *, s32, f32);
extern void blast_damage_apply(s32 a0, void *a1, void *a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 stack0, f32 f12, f32 f13, f32 f14);
/* Update of particle type 0x36: advances a parameter and passes it with the position to
   func_L01_00477888, fades it over its last 6 frames, damages what it touches (ignoring its
   owner) and applies a blast there. */
void particle_damage_blast_update(Particle *particle) {
    struct ParticleArrayVelocity *data = &particle->data.damage_blast;
    vu0_v4 *pos = &particle->position;
    s32 hit;
    f32 frames_left;
    vu0_v4 old_pos;
    vu0_v4 blast_pos;
    f32 loc30;
    f32 loc34;
    old_pos = *pos;
    *(f32 *)&data->y = *(f32 *)&data->y + data->z;
    func_L01_00477888_0046B898(particle->data.damage_blast.unk_00, &loc30, &loc34, pos, *(f32 *)&data->y, *(f32 *)&data->target);
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    frames_left = (f32)particle->timer;
    if (frames_left < 6.25f) {
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, frames_left * 0.08f / 6.25f);
    }
    hit = ball_damage_0046B898(pos, 0x10, (void *)data->state, 0, 0.15f);
    blast_pos = *pos;
    blast_damage_apply((s32)data->state, &blast_pos, ball_touched_mobys, hit, 0, 0x01010001, 2, 1, -1, 2.0f, 1.0f, 1.0f);
}
/* localdecomp:end func_L01_0046B898 */

/* localdecomp:start func_L01_0046B9E8 */

extern u8 *moby_strip_textures[];
extern void moby_point_position(void *, s32, void *);

/* Spawns particle type 0x37, a two-ended strip that starts at one of the moby's points (or its
   position when point is 0 or less), with a color and width for each end. Returns the particle,
   or 0. */
Particle *particle_spawn_moby_strip(struct Moby *moby, s32 point, s32 color, f32 width, s32 tail_color, f32 tail_width) {
    Particle *particle = particle_alloc(0x37);
    struct ParticleArrayLink *data;
    if (particle != 0) {
        particle->color = color;
        particle->tail_color = tail_color;
        particle->draw_range = 0x20;
        particle->blend = 0x48;
        particle->shape = 3;
        particle->texture = *moby_strip_textures[0];
        if (point > 0) {
            moby_point_position(moby, point, &particle->position);
        } else {
            particle->position = moby->position;
        }
        particle->data.moby_strip.tail = particle->position;
        particle->position.w = width;
        particle->data.moby_strip.tail.w = tail_width;
        data = &particle->data.moby_strip.link;
        data->moby = moby;
        *(s32 *)&data->moby_class = moby->oclass;
        *(s32 *)&data->point = point;
        data->width = width;
    }
    return particle;
}
/* localdecomp:end func_L01_0046B9E8 */

/* localdecomp:start func_L01_0046BAE0 */

extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Update of particle type 0x37: keeps the head on the moby's point with a flickering width and
   drags the tail behind it, never more than 1.5 units away. Frees it when the moby is gone or
   has changed class. */
void particle_moby_strip_update(Particle *particle) {
    struct ParticleArrayLink *data = &particle->data.moby_strip.link;
    struct Moby *moby = data->moby;
    vu0_v4 offset;
    f32 width;
    f32 tail_width;
    vu0_v4 *head;

    if (moby == 0 || moby->oclass != *(s32 *)&data->moby_class || moby->state == 0xFE || moby->state == 0xFD) {
        particle_free(particle);
        return;
    }
    head = &particle->position;
    width = data->width * rand_range(0.5f, 1.0f);
    tail_width = particle->data.moby_strip.tail.w;
    offset = particle->position;
    if (*(s32 *)&data->point > 0) {
        moby_point_position(data->moby, *(s32 *)&data->point, head);
    } else {
        particle->position = data->moby->position;
    }
    if (vec_distance(head, &particle->data.moby_strip.tail) > 1.5f) {
        vec_sub_ba(&offset, &offset, &particle->position);
        vec_set_length(&offset, &offset, 1.5f);
        vec_add_ab(&particle->data.moby_strip.tail, &particle->position, &offset);
    }
    particle->position.w = width;
    particle->data.moby_strip.tail.w = tail_width;
}
/* localdecomp:end func_L01_0046BAE0 */

LINKER_REMNANT("asm/levels", func_L01_0046BC10);

/* localdecomp:start func_L01_0046BC18 */


/* Update of particle type 0x38: slows, moves and grows it, darkens its grey color by 4 each
   frame and frees it when the color reaches 0. */
void particle_darkening_puff_update(Particle *particle) {
    s32 grey;
    vec_scale(&particle->data.velocity_only.velocity, &particle->data.velocity_only.velocity, 0.975f);
    vec_add_ab(&particle->position, &particle->position, &particle->data.velocity_only.velocity);
    particle->size += 6300.0f;
    grey = particle->rgba[0] - 4;
    if (grey <= 0) {
        particle_free(particle);
    } else {
        particle->color = 0x60000000 | (grey << 16) | (grey << 8) | grey;
    }
}
/* localdecomp:end func_L01_0046BC18 */

/* localdecomp:start func_L01_0046BCB0 */


/* Update of particle type 0x39: moves and grows it with a decaying spin, and sets its alpha from
   the frames left, so it fades in from 128 frames and out below 64. */
void particle_spinning_fade_update(Particle *particle) {
    SpinningFadeData *data = &particle->data.spinning_fade;
    s32 life_left;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    particle->size += 5880.0f;
    data->spin_speed = data->spin_speed * 0.98f;
    data->spin_phase = data->spin_phase + data->spin_speed;
    particle->spin = (s32)data->spin_phase;
    particle->timer--;
    if (particle->timer <= 0) {
        /* BUG: no return here: the freed particle still gets its colour below. */
        particle_free(particle);
    }
    life_left = particle->timer;
    if (life_left > 0x40) {
        particle->color = ((0x80 - life_left) << 24) | 0x808080;
    } else {
        particle->color = (life_left << 24) | 0x808080;
    }
}
/* localdecomp:end func_L01_0046BCB0 */

/* localdecomp:start func_L01_0046BD88 */

extern Particle *particle_alloc_0046BD88(s32 size);
extern u8 *fire_vent_textures_0046BD88[];
extern f32 rand_range_0046BD88(f32, f32);
extern f32 rand_angle_0046BD88(void);
extern void dir_from_angles_0046BD88(void *, f32, f32, f32);

/* Spawns particle type 0x3A, a fire vent or one of its sparks. Kind 0 or 1 is the vent, which
   warms up, then throws sparks (kind 1 skips that); kind 2 is a spark thrown almost straight up.
   attacker and damage are used when the vent burns the hero. Returns the particle, or 0. */
Particle *particle_spawn_fire_vent(void *pos, u8 kind, u8 warmup_frames, u8 emit_frames, u8 sparks_per_frame, u8 spark_life, s32 attacker, f32 damage, f32 speed_scale) {
    Particle *particle = particle_alloc_0046BD88(0x3A);
    if (particle != 0) {
        f32 speed, yaw;
        s32 alpha;
        s32 mode;
        FireVentData *data;

        *(vu0_q *)&particle->position = *(vu0_q *)pos;
        data = &particle->data.fire_vent;
        particle->draw_range = 0x70;
        particle->blend = 0x44;
        particle->shape = 0;
        particle->texture = fire_vent_textures_0046BD88[0][random_next() & 7];
        particle->size = 21000.0f;
        particle->spin = random_next();
        data->kind = kind;
        data->emit_frames = emit_frames;
        data->sparks_per_frame = sparks_per_frame;
        data->attacker = attacker;
        data->damage = damage;
        data->warmup_frames = warmup_frames;
        data->spark_life = spark_life;
        mode = data->kind;
        switch (mode) {
        case 0:
        case 1:
            particle->timer = warmup_frames;
            particle->color = 0xFF808080;
            data->state = 0;
            break;
        case 2:
            speed = rand_range_0046BD88(3.0f, 9.0f) * speed_scale * 0.020000001f;
            yaw = rand_angle_0046BD88();
            dir_from_angles_0046BD88(&data->velocity, speed, yaw, rand_range_0046BD88(1.3439035f, 1.7976891f));
            particle->size = 42000.0f;
            alpha = (random_next() & 0x1F) + 0x10;
            data->alpha = alpha;
            particle->color = (data->alpha << 24) | 0x808080;
            particle->timer = spark_life;
            data->state = mode;
            break;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_0046BD88 */

/* localdecomp:start func_L01_0046BF78 */
extern void vec_jitter(void *, f32);
extern Particle *particle_spawn_fire_vent(void *, u8, u8, u8, u8, u8, s32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern vu0_v4 hero_position;
extern u8 *fire_vent_textures[];
extern Particle *particle_array;

/* Update of particle type 0x3A. State 0 warms up the vent, state 1 throws sparks and damages the
   hero when close, pushing him away, and state 2 is a spark: it moves, changes color, grows then
   shrinks, and flickers between 8 textures. */
void particle_fire_vent_update(Particle *particle)
{
    FireVentData *data = &particle->data.fire_vent;
    struct ParticleFireVentHeroData *hero_data;
    u8 *hero_pos;
    vu0_v4 vec;
    f32 age_fraction;
    f32 spark_scale;
    s32 i;
    s32 random;

    switch (data->state) {
    case 0:
        particle->color = colour_lerp(0xFF4080FF, 0, ((f32)data->warmup_frames - (f32)particle->timer) / (f32)data->warmup_frames);
        if (timer_tick_short(&particle->timer) == 0) {
            return;
        }
        if (data->kind == 1) {
            particle_free(particle);
            return;
        }
        data->state = 1;
        particle->timer = data->emit_frames;
        return;
    case 1:
        i = 0;
        if (data->sparks_per_frame != 0) {
            do {
                vec = particle->position;
                vec_jitter(&vec, 0.05f);
                spark_scale = 1.0f;
                if (particle->timer < 8) {
                    spark_scale = (f32)particle->timer * 0.125f;
                }
                i++;
                particle_spawn_fire_vent(&vec, 2, data->warmup_frames, data->emit_frames, data->sparks_per_frame, data->spark_life, data->attacker, data->damage, spark_scale);
            } while (i < data->sparks_per_frame);
        }
        if (timer_tick_short(&particle->timer) != 0) {
            /* BUG: no return here: the freed vent still hurts the hero below. */
            particle_free(particle);
        }
        if (vec_distance_xy(&particle->position, &hero_position) < 0.3f) {
            hero_pos = (u8 *)&hero_position;
            hero_data = hero_pos - 0x80;
            if (hero_data->unk_88 < particle->position.z + 1.2f) {
                vec_sub_ab(&vec, hero_pos, &particle->position);
                vec_set_length(&vec, &vec, 1.0f);
                vec.z = 1.0f;
                damage_queue_add(hero_data->unk_25C0, data->attacker, 1, &particle->position, &vec, data->damage);
            }
        }
        return;
    case 2:
        vec_add_ab(&particle->position, &particle->position, &particle->data.fire_vent.velocity);
        age_fraction = ((f32)data->spark_life - (f32)particle->timer) / (f32)data->spark_life;
        particle->color = colour_lerp((data->alpha << 24) | 0x4060, 0x8FAFFF, age_fraction);
        if (age_fraction < 0.6f) {
            particle->size = particle->size + 10836.001f;
        } else {
            particle->size = particle->size - 20160.0f;
        }
        random = random_next();
        particle->texture = fire_vent_textures[0][random & 7];
        if ((particle - particle_array) & 1) {
            particle->spin = particle->spin + 1;
        } else {
            particle->spin = particle->spin - 1;
        }
        if (timer_tick_short(&particle->timer) != 0) {
            particle_free(particle);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046BF78 */

/* localdecomp:start func_L01_0046C2E8 */

extern u8 *hero_moby[];
extern u8 *particle_type_textures[];

/* Spawns a still particle (type 0x3B) at pos. In mode 1 it keeps its offset from the hero's body
   moby; blend_flag picks blend 0x44 over 0x48. Returns the particle, or 0. */
Particle *particle_spawn_still(vu0_v4 *pos, s32 color, u8 roll, s32 texture_entry, s32 blend_flag, s32 life, s32 mode, struct Moby *anchor, f32 size) {
    Particle *particle = particle_alloc(0x3B);
    StillData *data;
    struct Moby *ratchet_moby;
    if (particle != 0) {
        data = &particle->data.still;
        data->anchor = anchor;
        data->mode = mode;
        /* The anchor passed in is replaced by the hero's body moby. */
        ratchet_moby = hero_moby[0];
        data->anchor = ratchet_moby;
        if (mode == 1) {
            if (ratchet_moby != 0) {
                vec_sub_ba(&data->offset, pos, &ratchet_moby->position);
            }
        }
        particle->position = *pos;
        particle->color = color;
        particle->draw_range = 0x21;
        if (blend_flag != 0) {
            particle->blend = 0x44;
        } else {
            particle->blend = 0x48;
        }
        particle->spin = roll;
        particle->size = size * 210000.0f;
        particle->shape = 0;
        particle->texture = *particle_type_textures[texture_entry];
        particle->timer = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046C2E8 */

/* localdecomp:start func_L01_0046C418 */
/* Update of particle type 0x3B: in mode 1 keeps it at its stored offset from the hero, and frees
   it when its timer runs out. */
void particle_still_update(Particle *particle) {
    if (particle->data.still.mode == 1) {
        vec_add_ba(&particle->position, &hero_position, &particle->data.still.offset);
    }
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046C418 */

/* localdecomp:start func_L01_0046C470 */


/* Spawns a drifting particle (type 0x3C) with a constant velocity. In mode 1 it moves along with
   the hero. draw_distance is stored in steps of 32. Returns the particle, or 0. */
Particle *particle_spawn_drift(vu0_v4 *pos, f32 *velocity, s32 color, s32 life, u8 roll, s32 mode, s32 draw_distance, s32 t3, f32 world_size) {
    Particle *particle = particle_alloc(60);
    if (particle != 0) {
        struct ParticleArrayVelocity *data = &particle->data.drift;
        particle->position = *pos;
        *(f32 *)&data->velocity = velocity[0];
        *(f32 *)&data->y = velocity[1];
        data->z = velocity[2];
        data->target = t3;
        *(s32 *)&data->moby = mode;
        if (mode == 1) {
            vu0_v4 hero_pos = hero_position;
            *(f32 *)&data->spin_phase = particle->position.x - hero_pos.x;
            *(f32 *)&data->state = particle->position.y - hero_pos.y;
            *(f32 *)&data->flags = particle->position.z - hero_pos.z;
        }
        particle->color = color;
        particle->draw_range = ((draw_distance >> 5) << 4) + 1;
        particle->blend = 72;
        particle->size = world_size * 210000.0f;
        particle->spin = roll;
        particle->shape = 0;
        particle->texture = *sparkle_textures[0];
        particle->timer = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046C470 */

/* localdecomp:start func_L01_0046C5C8 */

/* Update of the drifting particle (type 0x3C): adds its velocity (on top of the hero's movement
   in mode 1), frees it outside the 2 to 1021 range or when its timer runs out, and fades its
   alpha during the last 250 frames. */
void particle_drift_update(Particle *particle)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 hero_pos[4] __attribute__((aligned(16)));
    struct ParticleArrayVelocity *data = &particle->data.drift;
    s32 life;

    velocity[3] = 0.0f;
    velocity[0] = particle->data.drift.velocity[0];
    velocity[1] = *(f32 *)&data->y;
    velocity[2] = data->z;
    if ((s32)data->moby == 1) {
        *(vu0_q *)hero_pos = *(vu0_q *)&hero_position;
        particle->position.x = hero_pos[0] + *(f32 *)&data->spin_phase;
        particle->position.y = hero_pos[1] + *(f32 *)&data->state;
        particle->position.z = hero_pos[2] + *(f32 *)&data->flags;
        vec_add_ab(&particle->position, &particle->position, velocity);
        *(f32 *)&data->spin_phase = particle->position.x - hero_pos[0];
        *(f32 *)&data->state = particle->position.y - hero_pos[1];
        *(f32 *)&data->flags = particle->position.z - hero_pos[2];
    } else {
        vec_add_ab(&particle->position, &particle->position, velocity);
    }
    if (particle->position.x < 2.0f || 1021.0f < particle->position.x ||
        particle->position.y < 2.0f || 1021.0f < particle->position.y ||
        particle->position.z < 2.0f || 1021.0f < particle->position.z ||
        timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    life = particle->timer;
    if (life < 250) {
        particle->color = colour_lerp(particle->color & 0xFFFFFF, particle->color, (f32)(life - 1) / (f32)life);
    }
}
/* localdecomp:end func_L01_0046C5C8 */

LINKER_REMNANT("asm/levels", func_L01_0046C788);

/* localdecomp:start func_L01_0046C790 */

extern u8 *point_glow_textures[];
extern u8 camera_position_0046C790[];

/* Update of particle type 0x3D, a glow on a moby's point pulled toward the camera: eases its
   size toward 159600, cycles 16 texture entries, pulses its alpha and frees it when the alpha
   runs out, its timer ends or the moby is gone. */
void particle_point_glow_update(Particle *particle) {
    PointGlowData *data;
    vu0_v4 point_pos;
    vu0_v4 to_camera;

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
    particle->texture = point_glow_textures[0][data->frame];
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
    moby_point_position(data->moby, data->point, &point_pos);
    vec_sub_ba(&to_camera, camera_position_0046C790, &point_pos);
    vec_set_length(&to_camera, &to_camera, data->camera_pull);
    vec_add_ab(&particle->position, &point_pos, &to_camera);
}
/* localdecomp:end func_L01_0046C790 */

/* localdecomp:start func_L01_0046CA28 */

__asm__(".extern D_L01_001D7F38, 4");
extern f32 follow_sparkle_size;
extern u8 *follow_sparkle_textures[];

/* Spawns a following sparkle (particle type 0x3E) that fades out over life frames. kind 1 does
   not fade and kind 2 follows a moby; a non-zero carry lets moving platforms carry it. Returns
   the particle, or 0. */
Particle *particle_spawn_follow_sparkle(vu0_v4 *pos, s32 life, s32 kind, s32 carry) {
    Particle *particle = particle_alloc(0x3E);
    FollowSparkleData *data;
    if (particle != 0) {
        data = &particle->data.follow_sparkle;
        particle->position = *pos;
        particle->size = 30000.0f;
        particle->color = 0x7F7F4040;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        follow_sparkle_size = 30000.0f;
        particle->spin = rand_below(255);
        data->kind = kind;
        data->carry = carry;
        if (kind >= 2) {
            kind = 0;
        }
        particle->texture = follow_sparkle_textures[0][kind];
        particle->timer = life;
        data->fade_step = (s32)(127.0f / (f32)life);
    }
    return particle;
}
/* localdecomp:end func_L01_0046CA28 */

/* localdecomp:start func_L01_0046CB28 */
typedef struct FollowSparkleParticle FollowSparkleParticle;
struct FollowSparkleParticle {
    u8 unk_00, unk_01, unk_02, unk_03;
    s32 unk_04;
    u8 unk_08, unk_09;
    s16 unk_0A;
    f32 unk_0C;
    f32 pos[4];
    FollowSparkleData q;
};

__asm__(".extern D_L01_001D7F38_0046CB28, 4");
extern f32 follow_sparkle_size_0046CB28;
extern s32 game_mode_current_0046CB28;
extern void vec_copy_unless_flag_0046CB28(void *, void *);

/* Update of the following sparkle (particle type 0x3E): hides it in game mode 7, follows its
   moby in kind 2, fades its alpha (except kind 1) and carries it with moving platforms if asked. */
void particle_follow_sparkle_update(Particle *particle) {
    FollowSparkleData *data = &particle->data.follow_sparkle;
    s32 alpha;

    if (data == 0) {
        return;
    }
    if (game_mode_current_0046CB28 == 7) {
        follow_sparkle_size_0046CB28 = particle->size;
        particle->size = 0.0f;
    } else {
        particle->size = follow_sparkle_size_0046CB28;
    }
    if (data->kind != 1) {
        if (data->kind == 2) {
            FollowSparkleData *follow = &particle->data.follow_sparkle;
            particle->position.x = follow->target->position.x + follow->offset[0];
            particle->position.y = follow->target->position.y + follow->offset[1];
            particle->position.z = follow->target->position.z + follow->offset[2];
        }
        alpha = particle->color >> 24;
        alpha -= data->fade_step;
        if (alpha <= 0) {
            particle_free(particle);
            return;
        }
        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    }
    if (data->carry != 0) {
        vec_copy_unless_flag_0046CB28(&particle->position.x, &particle->position.x);
    }
}
/* localdecomp:end func_L01_0046CB28 */

LINKER_REMNANT("asm/levels", func_L01_0046CC18);

/* localdecomp:start func_L01_0046CC20 */
/* Update of particle type 0x3F: frees it when its timer runs out. */
void particle_timed_free_update(Particle *particle) {
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046CC20 */

/* localdecomp:start func_L01_0046CC58 */

extern u8 *bursting_ember_textures[];

/* Spawns particle type 0x40, a flying ember that bursts into a fire puff when it falls below
   floor_height. gravity applies once its timer runs out; end_color is the puff's. Uses a
   different draw flag within 80 units of the hero. Returns the particle, or 0. */
Particle *particle_spawn_bursting_ember(vu0_q *pos, vu0_q *velocity, s32 life, f32 size, f32 floor_height, s32 color, s32 end_color, s32 blend_flag, f32 gravity) {
    Particle *particle = particle_alloc(0x40);
    BurstingEmberData *data;
    vu0_q vel;
    f32 roll;
    if (particle != 0) {
        *(vu0_q *)&particle->position = *pos;
        data = &particle->data.bursting_ember;
        if (vec_distance_xy(&hero_position, pos) < 80.0f) {
            particle->draw_range = 0x31;
        } else {
            particle->draw_range = 0x21;
        }
        if (blend_flag != 0) {
            particle->blend = 0x48;
        } else {
            particle->blend = 0x44;
        }
        particle->shape = 0;
        particle->texture = bursting_ember_textures[0][1];
        particle->color = color;
        particle->size = size * 210000.0f;
        roll = rand_range(0.0f, 255.0f);
        particle->timer = life;
        particle->spin = (s32)roll;
        vel = *velocity;
        data->end_color = end_color;
        data->floor_z = floor_height;
        data->gravity = gravity;
        *(vu0_q *)&data->velocity = vel;
    }
    return particle;
}
/* localdecomp:end func_L01_0046CC58 */

/* localdecomp:start func_L01_0046CDA8 */
extern s32 ember_big_burst_range;
__asm__(".extern D_L01_001D7F50, 4");
extern s32 rand_int(s32, s32);
extern void *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Update of particle type 0x40: moves it, applies gravity once its timer has run out, and when
   it drops below its floor height replaces it with a fire puff thrown back up, now and then a
   much bigger and faster one. */
void particle_bursting_ember_update(Particle *particle)
{
    BurstingEmberData *data = &particle->data.bursting_ember;
    vu0_v4 *pos;

    if (timer_tick_short(&particle->timer)) {
        data->velocity.z -= data->gravity;
    }
    vec_add_ab(&particle->position, &particle->position, &particle->data.bursting_ember.velocity);
    pos = &particle->position;
    {
        f32 z = particle->position.z;
        particle->spin += 2;
        if (z < data->floor_z) {
            if (!rand_below(ember_big_burst_range - 1)) {
                particle->position.z = data->floor_z;
                particle->data.bursting_ember.velocity.x *= rand_range(1.0f, 3.5f);
                data->velocity.y *= rand_range(1.0f, 3.5f);
                data->velocity.z *= rand_range(-1.0f, -1.5f);
                particle_spawn_fire_puff(pos, &data->velocity, particle->color, data->end_color, rand_int(50, 100), 0, particle->texture, particle->blend, 0, particle->size * 0.5f);
            } else {
                particle->position.z = data->floor_z;
                particle->data.bursting_ember.velocity.x += rand_range(-5.0f, 5.0f) * 0.020000001f;
                data->velocity.y += rand_range(-5.0f, 5.0f) * 0.020000001f;
                data->velocity.z *= rand_range(-0.5f, -1.0f);
                particle_spawn_fire_puff(pos, &data->velocity, particle->color, data->end_color, rand_int(25, 50), 0, particle->texture, particle->blend, 0, particle->size * 0.25f);
            }
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_0046CDA8 */

/* localdecomp:start func_L01_0046CFD8 */

extern s32 colour_from_floats_0046CFD8(f32, f32, f32, f32);
extern vu0_v4 coll_hit_point_l01_0046CFD8;

/* Update of particle type 0x41, probably a hot spark: shrinks it, moves it under gravity until
   it hits the world, where it stops and doubles in size, and dims red, green and blue at
   different rates. Frees it when it is used up. */
void particle_cooling_spark_update(Particle *particle) {
    CoolingSparkData *data;
    vu0_v4 next_pos;

    if (particle == 0) {
        return;
    }
    data = &particle->data.cooling_spark;
    data->alpha += 0.0f;
    particle->size += -120.00001f;
    vec_add_ab(&next_pos, &particle->position, &data->velocity);
    if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
        if (coll_line(&particle->position, &next_pos, 2, (int)particle, 0) != 0) {
            particle->position = coll_hit_point_l01_0046CFD8;
            qzero(&data->velocity);
            particle->size += particle->size;
        } else {
            particle->position = next_pos;
            if (data->velocity.w != 0.0f) {
                data->velocity.z += data->velocity.w;
            } else {
                data->velocity.z += -0.009072f;
            }
        }
    }
    if (data->alpha <= 0.0f || timer_tick_short(&particle->timer) != 0 || particle->size < 0.0f ||
        next_pos.x < 0.01f || next_pos.y < 0.01f || next_pos.z < 0.01f) {
        particle_free(particle);
        return;
    }
    data->red += -0.012f;
    if (data->red < 0.0f) {
        data->red = 0.0f;
    }
    data->green += -0.036012f;
    if (data->green < 0.0f) {
        data->green = 0.0f;
    }
    data->blue += -0.060000002f;
    if (data->blue < 0.0f) {
        data->blue = 0.0f;
    }
    data->alpha += 0.0f;
    if (data->alpha < 0.0f) {
        data->alpha = 0.0f;
    }
    particle->color = colour_from_floats_0046CFD8(data->red, data->green, data->blue, data->alpha);
    particle->spin--;
}
/* localdecomp:end func_L01_0046CFD8 */

/* localdecomp:start func_L01_0046D250 */
extern u8 *drifting_puff_textures[];

/* Spawns particle type 0x42 drifting slowly in a random direction across, with one of two
   textures; growth is added to its size each frame. color -1 picks grey with a random low alpha.
   Returns the particle, or 0. */
Particle *particle_spawn_drifting_puff(vu0_v4 *pos, s32 color, f32 size, f32 growth) {
    Particle *particle = particle_alloc(66);
    struct ParticleArrayVelocity *data;
    f32 angle;
    f32 speed;
    s32 rgba;

    if (particle != 0) {
        particle->position = *pos;
        if (color == -1) {
            rgba = ((rand_below(6) + 20) << 24) | 0x808080;
        } else {
            rgba = color;
        }
        particle->color = rgba;
        particle->draw_range = 33;
        particle->blend = 72;
        particle->shape = 1;
        if (rand_below(256) & 1) {
            particle->texture = drifting_puff_textures[0][0];
        } else {
            particle->texture = drifting_puff_textures[0][1];
        }
        particle->spin = random_next();
        data = &particle->data.drifting_puff;
        particle->timer = 4;
        particle->size = size * 210000.0f;
        angle = rand_angle();
        speed = rand_range(0.0015f, 0.0025f);
        *(f32 *)&data->velocity = fast_cos(angle) * speed;
        *(f32 *)&data->y = fast_sin(angle) * speed;
        data->z = 0;
        *(f32 *)&data->spin_phase = growth;
    }
    return particle;
}
/* localdecomp:end func_L01_0046D250 */

/* localdecomp:start func_L01_0046D3B0 */


/* Update of particle type 0x42: moves, rolls and grows it, takes 1 off its alpha every other
   frame and frees it when the alpha is gone. */
void particle_drifting_puff_update(Particle *particle) {
    vec_add_ab(&particle->position, &particle->position, &particle->data.drifting_puff.velocity);
    particle->size += particle->data.drifting_puff.growth;
    particle->spin++;
    particle->timer--;
    if (particle->timer == 0) {
        particle->color += 0xFF000000;
        particle->timer = 2;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046D3B0 */

/* localdecomp:start func_L01_0046D440 */
extern u8 *orbit_trail_textures[];
/* Spawns particle type 0x43. Mode 0 is a trail piece that fades out over life frames; other
   modes are the light that leaves the trail. color is OR-ed into a fixed tint. Returns the
   particle, or 0. */
Particle *particle_spawn_orbit_trail(s32 target, vu0_v4 *pos, s32 life, f32 angle_a, f32 angle_b, s32 mode, s32 color, f32 *velocity) {
    Particle *particle;
    OrbitTrailData *data;
    particle = particle_alloc(67);
    if (particle) {
        particle->position = *pos;
        data = &particle->data.orbit_trail;
        data->target = target;
        data->angle = angle_a;
        data->wobble_angle = angle_b;
        particle->shape = 0;
        particle->color = color | 0x409B9B00;
        particle->draw_range = 68;
        particle->blend = 72;
        particle->size = 52500.0f;
        particle->spin = rand_below(255);
        data->mode = mode;
        data->distance = 0;
        if (mode == 0) {
            particle->texture = orbit_trail_textures[0][0];
        } else {
            particle->texture = orbit_trail_textures[0][1];
        }
        if (mode == 0) {
            data->fade_step = 127.0f / (f32)life;
        }
        if (velocity) {
            data->velocity[0] = velocity[0];
            data->velocity[1] = velocity[1];
            data->velocity[2] = velocity[2];
        }
        particle->timer = life;
    }
    return particle;
}
/* localdecomp:end func_L01_0046D440 */

/* localdecomp:start func_L01_0046D5A8 */
extern s32 decrement_packed_countdown(s32 *, s32);
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern f32 angle_add(f32, f32);

/* Update of particle type 0x43. A trail piece (mode 0) fades out, following its target if it has
   one. Otherwise it leaves a trail piece each frame, and in mode 1 circles its target on two
   combined orbits. */
void particle_orbit_trail_update(Particle *particle)
{
    OrbitTrailData *data;
    Particle *trail;
    vu0_v4 offset;
    vu0_v4 wobble;
    vu0_v4 angles;
    f32 matrix[16] __attribute__((aligned(16)));

    data = &particle->data.orbit_trail;
    if (data->mode == 0) {
        if (decrement_packed_countdown(particle->rgba, data->fade_step) != 0) {
            particle_free(particle);
            return;
        }
        if (data->target == 0) {
            return;
        }
        offset.x = data->velocity[0];
        offset.y = data->velocity[1];
        offset.z = data->velocity[2];
        vec_scale(&offset, &offset, (f32)data->distance);
        vec_add_ba(&particle->position, &data->target->position, &offset);
        return;
    }
    if (timer_tick_short(&particle->timer) != 0 || (particle->timer < 8 && decrement_packed_countdown(particle->rgba, 0x10) != 0)) {
        particle_free(particle);
        return;
    }
    if (data->mode == 1) {
        particle_spawn_orbit_trail(0, &particle->position, 8, 0.0f, 0.0f, 0, particle->color >> 24, 0);
    } else {
        offset.x = data->velocity[0];
        offset.y = data->velocity[1];
        offset.z = data->velocity[2];
        trail = particle_spawn_orbit_trail((s32)data->target, &particle->position, 8, 0.0f, 0.0f, 0, particle->color >> 24, &offset.x);
        if (trail != 0) {
            trail->data.orbit_trail.distance = data->distance;
        }
    }
    if (data->mode == 1) {
        particle->position = data->target->position;
        offset.x = fast_cos(data->angle) * 2.25f;
        offset.y = fast_sin(data->angle) * 2.25f;
        offset.z = offset.x;
        offset.x = 0.0f;
        wobble.x = fast_cos(data->wobble_angle) * 0.28f;
        wobble.y = fast_sin(data->wobble_angle) * 0.28f;
        wobble.z = wobble.x;
        wobble.x = 0.0f;
        qzero(&angles);
        angles.y = data->angle;
        matrix_from_angles(matrix, &angles);
        vec4_transform(&wobble, &wobble, matrix);
        vec_add_ba(&offset, &offset, &wobble);
        vec_rotate_by_matrix(&offset, &offset, &data->target->matrix[0].x);
        vec_add_ba(&particle->position, &particle->position, &offset);
        data->angle = angle_add(data->angle, 0.019198622f);
        data->wobble_angle = angle_add(data->wobble_angle, 0.0872664675f);
    }
}
/* localdecomp:end func_L01_0046D5A8 */

LINKER_REMNANT("asm/levels", func_L01_0046D848);

/* localdecomp:start func_L01_0046D850 */

extern void moby_joint_matrix(void *, s32, void *);

/* Update of particle type 0x44, a flickering two-ended strip on a moby's joint: puts one end on
   the joint and the other a random length along the joint's first axis. Frees it when the moby
   is gone or has changed class. */
void particle_moby_joint_strip_update(Particle *particle)
{
    JointStripLink *data = &particle->data.joint_strip.link;
    vu0_v4 joint_matrix[4];
    vu0_v4 offset;
    f32 width;
    f32 end_width;
    f32 length;

    if (data->moby == 0 || data->moby->oclass != data->moby_class || (u8)data->moby->state == 0xFE || (u8)data->moby->state == 0xFD) {
        particle_free(particle);
        return;
    }
    width = data->width_scale * rand_range(0.05f, 1.0f);
    end_width = particle->data.joint_strip.tail.w;
    moby_point_position(data->moby, data->joint, &particle->position);
    moby_joint_matrix(data->moby, data->joint, joint_matrix);
    length = (f32)data->length_range;
    length = rand_range(-length, length) / 100.0f;
    length -= 1.0f;
    vec_set_length(&offset, joint_matrix, length * data->length);
    vec_add_ab(&particle->data.joint_strip.tail, &particle->position, &offset);
    particle->position.w = width;
    particle->data.joint_strip.tail.w = end_width;
}
/* localdecomp:end func_L01_0046D850 */

LINKER_REMNANT("asm/levels", func_L01_0046D978);

/* localdecomp:start func_L01_0046D980 */

extern f32 rand_range_signed(f32, f32);

/* Update of particle type 0x45: by kind it follows one of three points in a moby's pvars, sits
   just above the moby, or flies on its velocity. Spins it at random and sets its alpha from the
   frames left. */
void particle_moby_follow_update(Particle *particle) {
    MobyFollowData *data = &particle->data.moby_follow;
    s32 roll;

    if (particle->position.x < 2.0f || particle->position.x > 1021.0f || particle->position.y < 2.0f || particle->position.y > 1021.0f || particle->position.z < 2.0f || particle->position.z > 1021.0f) {
        particle_free(particle);
        return;
    }
    if (data->kind == 1) {
        particle->position = ((struct ParticleMobyFollowVars *)data->moby->pvar)->position;
    } else if (data->kind == 3) {
        particle->position = ((struct ParticleMobyFollowVars *)data->moby->pvar)->position2;
    } else if (data->kind == 2) {
        particle->position = ((struct ParticleMobyFollowVars *)data->moby->pvar)->position3;
    } else if (data->kind == 4) {
        particle->position = data->moby->position;
        particle->position.z += 0.2f;
    } else {
        vec_add_ab(&particle->position, &particle->position, &particle->data.moby_follow.velocity);
    }
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f || particle->position.y < 2.0f || particle->position.y > 1021.0f || particle->position.z < 2.0f || particle->position.z > 1021.0f) {
        particle_free(particle);
        return;
    }
    roll = particle->spin;
    roll += (s32)rand_range_signed(0.0f, 64.0f);
    if (roll > 0xFF) {
        roll -= 0xFF;
    }
    particle->spin = roll;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    particle->color = ((s32)((f32)particle->timer * data->inverse_life * (f32)data->start_alpha) << 24) | data->rgb;
}
/* localdecomp:end func_L01_0046D980 */

/* localdecomp:start func_L01_0046DBE8 */
/* Update of particle type 0x46: takes 1 off its alpha every 2 frames and frees it when the alpha
   is gone. */
void particle_update_slow_fade(Particle *particle) {
    if (--particle->timer == 0) { particle->timer = 2; particle->color += 0xFF000000; }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046DBE8 */

LINKER_REMNANT("asm/levels", func_L01_0046DC48);

/* localdecomp:start func_L01_0046DC50 */
extern s32 frame_counter_0046DC50;
extern u8 hero_pickup_point[];
extern f32 vec_distance_0046DC50(void *, void *);
extern f32 vec_length_0046DC50(void *);
extern void vec_set_length_0046DC50(void *, void *, f32);
extern void vec_pack_scaled_bytes(void *, void *);
extern s32 colour_lerp_0046DC50(s32, s32, f32);
extern void vec_unpack_biased_bytes(void *, void *);
extern s32 timer_tick_short_0046DC50(s16 *);
extern void vec3_lerp(void *, void *, void *, f32);
extern void particle_free_0046DC50(Particle *);

/* Update of particle type 0x47, a three-phase particle: fades in, blends from its first velocity
   to its second, then fades out. Near the hero it brightens and is pulled toward a target point. */
void particle_three_phase_blend_update(Particle *particle) {
    vu0_v4 step;
    vu0_v4 vec_a;
    vu0_v4 vec_b;
    ThreePhaseTargetData *data = &particle->data.three_phase_target;
    f32 distance;

    if (frame_counter_0046DC50 & 1) {
        particle->spin++;
    }
    distance = vec_distance_0046DC50(&particle->position, hero_pickup_point);
    if (distance < 5.0f && 0.0f < data->target->z) {
        vec_sub_ab(&vec_a, data->target, &particle->position);
        if (0.5f < vec_length_0046DC50(&vec_a)) {
            vec_set_length_0046DC50(&vec_a, &vec_a, 0.1f / distance);
            vec_add_ab(&particle->position, &particle->position, &vec_a);
        } else {
            vec_set_length_0046DC50(&vec_a, &vec_a, 0.005f);
            vec_pack_scaled_bytes(&vec_a, data->end_velocity);
        }
    }
    distance = (2.5f - (distance - 0.5f)) / 2.5f;
    if (distance > 1.0f) {
        distance = 1.0f;
    } else if (distance < 0.0f) {
        distance = 0.0f;
    }
    particle->color = colour_lerp_0046DC50(data->far_color, data->near_color, distance);
    if (data->fade_in_frames != 0) {
        vec_unpack_biased_bytes(&step, data->start_velocity);
        vec_add_ab(&particle->position, &particle->position, &step);
        particle->color = colour_lerp_0046DC50(particle->color & 0xFFFFFF, particle->color, 1.0f - (f32)particle->timer / (f32)data->fade_in_frames);
        if (timer_tick_short_0046DC50(&particle->timer)) {
            data->fade_in_frames = 0;
            particle->timer = data->blend_frames;
        }
    } else if (data->blend_frames != 0) {
        vec_unpack_biased_bytes(&vec_a, data->start_velocity);
        vec_unpack_biased_bytes(&vec_b, data->end_velocity);
        vec3_lerp(&step, &vec_b, &vec_a, (f32)particle->timer / (f32)data->blend_frames);
        vec_add_ab(&particle->position, &particle->position, &step);
        if (timer_tick_short_0046DC50(&particle->timer)) {
            data->blend_frames = 0;
            particle->timer = data->fade_out_frames;
        }
    } else {
        vec_unpack_biased_bytes(&step, data->end_velocity);
        vec_add_ab(&particle->position, &particle->position, &step);
        particle->color = colour_lerp_0046DC50(particle->color & 0xFFFFFF, particle->color, (f32)particle->timer / (f32)data->fade_out_frames);
        if (timer_tick_short_0046DC50(&particle->timer)) {
            particle_free_0046DC50(particle);
        }
    }
}
/* localdecomp:end func_L01_0046DC50 */

LINKER_REMNANT("asm/levels", func_L01_0046DF88);

/* localdecomp:start func_L01_0046DF90 */
/* from rac2-decomp's func_002C4B10, renamed */
void particle_roll_until_empty_update(Particle *particle)
{
    f32 size = particle->size;
    particle->spin = particle->spin + particle->data.roll.spin;
    if (size <= 0.0f) {
        particle->size = 0.0f;
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046DF90 */

/* localdecomp:start func_L01_0046DFD0 */

extern f32 sinking_particle_drift;
__asm__(".extern D_L01_001E02A0, 16");
extern f32 sinking_particle_floor_step;

/* Update of particle type 0x49: moves it with its velocity, a small downward pull and a shared
   drift, and frees it below a height (kept in the velocity's w) that itself changes by a shared
   step each frame. */
void particle_sinking_drift_update(Particle *particle)
{
    vu0_v4 step;
    vu0_v4 *velocity = &particle->data.velocity_only.velocity;
    f32 floor_height = velocity->w;

    if (particle->position.z < floor_height) {
        particle_free(particle);
        return;
    }
    step = particle->data.velocity_only.velocity;
    step.w = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &step);
    step.z = -0.00020000001f;
    step.x = 0.0f;
    step.y = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &sinking_particle_drift);
    step.w = 0.0f;
    vec_add_ba(&particle->data.velocity_only.velocity, &step, &particle->data.velocity_only.velocity);
    velocity->w = floor_height + sinking_particle_floor_step;
}
/* localdecomp:end func_L01_0046DFD0 */

/* localdecomp:start func_L01_0046E078 */

extern Particle *particle_alloc_0046E078(s32 size);
extern u8 *D_L01_002211C0_0046E078[];
extern void matrix_transpose_rotation(void *, void *);

/* Spawns a jet puff (particle type 0x4A) at pos with velocity v, taking colors and life from the
   config src. With an owner moby it also stores the position in the owner's frame so the puff
   follows it. Returns the particle, or 0. */
Particle *particle_spawn_jet(struct Moby *owner, vu0_v4 *pos, f32 *velocity, JetPuffConfig *config, s32 blend_flag) {
    Particle *particle = particle_alloc_0046E078(0x4A);
    JetPuffData *data;
    if (particle != 0) {
        particle->draw_range = 0xA0;
        if (blend_flag != 0) {
            particle->blend = 0x48;
        } else {
            particle->blend = 0x44;
        }
        particle->shape = 0;
        data = &particle->data.jet_puff;
        particle->texture = *D_L01_002211C0_0046E078[0];
        particle->spin = random_next();
        particle->size = 0;
        particle->position = *pos;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        if (owner != 0) {
            vu0_v4 local_pos;
            vu0_v4 inverse[4];
            vec_sub_ba(&local_pos, pos, &owner->position);
            qzero(&inverse[0]);
            qzero(&inverse[1]);
            qzero(&inverse[2]);
            qzero(&inverse[3]);
            matrix_transpose_rotation(inverse, &owner->matrix[0].x);
            vec4_transform(&local_pos, &local_pos, inverse);
            data->local_position[0] = local_pos.x;
            data->local_position[1] = local_pos.y;
            data->local_position[2] = local_pos.z;
        }
        data->owner = owner;
        data->config = config;
        particle->timer = *(u16 *)&config->total_life;
        particle->color = config->start_color;
    }
    return particle;
}
/* localdecomp:end func_L01_0046E078 */

/* localdecomp:start func_L01_0046E1B8 */

extern s32 game_mode_current_0046E1B8;
extern s32 colour_lerp_forward_0046E1B8(s32, s32, f32);

/* Update of the jet puff (particle type 0x4A): sets its size and color from its age, damps its
   velocity and moves it, in the owner moby's frame when it has one and the game mode is 0. Frees
   it when the owner is gone or its timer runs out. */
void particle_jet_update(Particle *particle) {
    JetPuffData *data = &particle->data.jet_puff;
    JetPuffConfig *config;
    vu0_v4 velocity;
    vu0_v4 local_pos;
    vu0_v4 world_offset;
    vu0_q qa, qb, qr;

    if (data != 0) {
        config = data->config;
        particle->size = (f32)((config->start_size * (config->total_life - particle->timer)) / config->total_life + config->end_size) * 1000.0f;
        velocity.x = data->velocity[0];
        velocity.y = data->velocity[1];
        velocity.z = data->velocity[2];
        vec_scale(&velocity, &velocity, 0.976f);
        data->velocity[0] = velocity.x;
        data->velocity[1] = velocity.y;
        data->velocity[2] = velocity.z;
        if (game_mode_current_0046E1B8 == 0 && data->owner != 0) {
            if ((u8)data->owner->state == 0xFE) {
                goto kill;
            }
            if ((u8)data->owner->state != 0xFD) {
                local_pos.x = data->local_position[0];
                local_pos.y = data->local_position[1];
                local_pos.z = data->local_position[2];
                vec_add_ba(&local_pos, &local_pos, &velocity);
                data->local_position[0] = local_pos.x;
                data->local_position[1] = local_pos.y;
                data->local_position[2] = local_pos.z;
                vec_rotate_by_matrix(&world_offset, &local_pos, &data->owner->matrix[0].x);
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(world_offset));
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(data->owner->position));
            } else {
kill:
                particle_free(particle);
                return;
            }
        } else {
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(velocity));
        }
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qr));
        particle->spin++;
        particle->color = colour_lerp_forward_0046E1B8(config->end_color, config->start_color, (f32)particle->timer / (f32)config->total_life);
        if (timer_tick_short(&particle->timer) != 0) {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_0046E1B8 */

LINKER_REMNANT("asm/levels", func_L01_0046E378);

/* localdecomp:start func_L01_0046E380 */

extern f32 vec_length_xy(void *);

/* Update of particle type 0x4B: rolls and moves it under gravity with sideways drag. While its
   timer runs the size changes, with a floor of 15000; afterwards it fades out and is freed. */
void particle_gravity_drag_update(Particle *particle) {
    GravityDragData *data = &particle->data.gravity_drag;
    f32 speed;
    f32 drag;
    f32 new_size;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    data->velocity.z = data->velocity.z - 0.0043200003f;
    speed = vec_length_xy(&data->velocity);
    drag = ((speed * 0.97f - 1.0f) * 1.2f + 1.0f) / speed;
    data->velocity.x = data->velocity.x * drag;
    data->velocity.y = data->velocity.y * drag;
    if (timer_tick_short(&particle->timer) == 0) {
        new_size = particle->size + (data->half_growth + data->half_growth);
        particle->size = new_size;
        if (new_size < 15000.0f) {
            particle->size = 15000.0f;
        }
    } else if (decrement_packed_countdown(particle->rgba, data->fade_step) != 0) {
        particle->size = 0;
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046E380 */

/* localdecomp:start func_L01_0046E4A0 */
__asm__(".extern D_L01_001D7F68, 4");
extern s32 alpha_fade_particle_step;
extern s32 timer_tick_short_l01(s16 *);

/* Update of particle type 0x4C: lowers its alpha by a shared step and frees it when its timer
   runs out. */
void particle_alpha_fade_update(Particle *particle) {
    decrement_packed_countdown(particle->rgba, alpha_fade_particle_step);
    if (timer_tick_short_l01(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046E4A0 */

LINKER_REMNANT("asm/levels", func_L01_0046E4E8);

/* localdecomp:start func_L01_0046E4F0 */


/* Update of particle type 0x4D: moves it by its velocity and scales its alpha and roll by the
   share of life left (the velocity's w holds the total life). */
void particle_life_fade_update(Particle *particle) {
    vu0_v4 velocity;
    f32 life_left;
    velocity = particle->data.velocity_only.velocity;
    life_left = (f32)particle->timer / velocity.w;
    velocity.w = 0.0f;
    particle->color = ((s32)(life_left * 38.0f) << 24) | 0x808080;
    particle->spin = (s32)(life_left * 33.0f);
    vec_add_ba(&particle->position, &particle->position, &velocity);
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046E4F0 */

/* localdecomp:start func_L01_0046E5A8 */

extern u8 *homing_spark_textures[];
extern struct DamageRecord *moby_damage_record(s32);

/* Spawns a homing spark (particle type 0x4E): like the sparkle, but it can be given a target
   moby to steer toward. Returns the particle, or 0. */
Particle *particle_spawn_homing_spark(vu0_v4 *pos, s32 life, s32 color, s32 roll_mode, s32 spin, f32 *velocity, s32 target, f32 size, f32 start_size) {
    Particle *particle = particle_alloc(78);
    HomingSparkData *data;
    struct DamageRecord *damage_record;
    f32 *data_velocity;
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = 72;
        particle->draw_range = 36;
        data = &particle->data.homing_spark;
        particle->color = color;
        particle->shape = 0;
        particle->texture = *homing_spark_textures[0];
        particle->timer = life;
        particle->size = size * 210000.0f;
        if (roll_mode == 0) {
            particle->spin = 0;
        } else if (roll_mode == 1) {
            particle->spin = 32;
        } else {
            particle->spin = rand_below(255);
        }
        data->end_size = particle->size;
        data->start_size = start_size * 210000.0f;
        data->total_life = life;
        data->spin = spin;
        data->start_alpha = color >> 24;
        data->target = target;
        data->position_x = 0;
        if (target != 0) {
            damage_record = moby_damage_record(target);
            if (damage_record != 0) {
                data->position_x = damage_record->aim_height;
            }
        }
        data_velocity = data->velocity;
        data_velocity[0] = velocity[0];
        data_velocity[1] = velocity[1];
        data_velocity[2] = velocity[2];
    }
    return particle;
}
/* localdecomp:end func_L01_0046E5A8 */

/* localdecomp:start func_L01_0046E720 */

extern f32 homing_spark_swirl_length;
__asm__(".extern D_L01_001D7F74, 4");
extern u8 hero_gravity_down[];
extern void vec3_cross(void *, void *, void *);
extern f32 vec_length(void *);

/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_0046E720(vu0_v4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of the homing spark (particle type 0x4E): the sparkle's two-stage size and alpha curve,
   moved with any platform. Within 2 units of its target it swirls around it and steers its
   velocity toward it. */
void particle_homing_spark_update(Particle *particle) {
    HomingSparkData *data = &particle->data.homing_spark;
    s32 age;
    s32 alpha;
    s32 base_alpha;
    s32 half_alpha;
    f32 blend;
    vu0_v4 step;
    vu0_v4 to_target;
    vu0_v4 swirl;
    f32 *velocity;

    particle->spin += data->spin;
    age = data->total_life - particle->timer;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = data->start_size + ((data->end_size + data->start_size) * 0.5f - data->start_size) * blend;
        half_alpha = data->start_alpha >> 1;
        base_alpha = data->start_alpha;
        alpha = (s32)((f32)base_alpha + (f32)(half_alpha - base_alpha) * blend);
    } else {
        blend = (f32)particle->timer / (f32)(data->total_life - 6);
        particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
        alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    vcopy3_0046E720(&step, data->velocity);
    vec_add_ba(&particle->position, &particle->position, &step);
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->target != 0) {
        vec_sub_ab(&to_target, &data->target->position, &particle->position);
        if (fabs_asm(to_target.x) <= 2.0f && fabs_asm(to_target.y) <= 2.0f) {
            vec3_cross(&swirl, &to_target, hero_gravity_down);
            vec_set_length(&swirl, &swirl, homing_spark_swirl_length);
            vec_add_ab(&particle->position, &particle->position, &swirl);
            if (to_target.x <= 0.5f && to_target.y <= 0.5f) {
                vec_set_length(&step, &to_target, 0.03f);
            } else {
                vec_set_length(&step, &to_target, vec_length(&step));
            }
            step.z += 0.02f;
            velocity = data->velocity;
            velocity[0] = step.x;
            velocity[1] = step.y;
            velocity[2] = step.z;
        }
    }
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046E720 */

/* localdecomp:start func_L01_0046EA10 */


/* Update of particle type 0x4F: moves it by its velocity, relative to a moby if it has one, and
   fades it out until its timer runs out. */
void particle_moby_relative_fade_update(Particle *particle) {
    struct ParticleArrayVelocity *data = &particle->data.moby_relative;
    if (data->moby != 0) {
        *(f32 *)&data->velocity = *(f32 *)&data->velocity + *(f32 *)&data->spin_phase;
        *(f32 *)&data->y = *(f32 *)&data->y + *(f32 *)&data->state;
        data->z = data->z + *(f32 *)&data->flags;
        vec_add_ab(&particle->position, &data->moby->position, ((f32 *)&data->velocity));
    } else {
        particle->position.x = particle->position.x + *(f32 *)&data->spin_phase;
        particle->position.y = particle->position.y + *(f32 *)&data->state;
        particle->position.z = particle->position.z + *(f32 *)&data->flags;
    }
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    if (data->moby != 0) {
        particle->color = colour_lerp(particle->color & 0xFFFFFF, particle->color, (f32)(particle->timer - 1) / (f32)particle->timer);
    } else {
        particle->color = colour_lerp(0, particle->color, (f32)(particle->timer - 1) / (f32)particle->timer);
    }
}
/* localdecomp:end func_L01_0046EA10 */

/* localdecomp:start func_L01_0046EB58 */


/* Update of particle type 0x50: shrinks it and fades it toward one of two colors, chosen by a
   flag, and frees it outside the 2 to 1021 range or when its timer runs out. */
void particle_shrink_fade_update(Particle *particle) {
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f || particle->position.y < 2.0f || particle->position.y > 1021.0f || particle->position.z < 2.0f || particle->position.z > 1021.0f || timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    if (particle->data.shrink_fade.with_platforms != 0) {
        particle->size = particle->size * 0.99f;
        particle->color = colour_lerp(0x30FFFFFF, particle->color, (f32)(particle->timer - 1) / (f32)particle->timer);
    } else {
        particle->size = particle->size * 0.95f;
        particle->color = colour_lerp(0x603F1008, particle->color, (f32)(particle->timer - 1) / (f32)particle->timer);
    }
}
/* localdecomp:end func_L01_0046EB58 */

/* localdecomp:start func_L01_0046ECB8 */
typedef struct {
    u8 pad00[0x10];
    s16 emit_frames;
    u8 kind;
    u8 sparks_per_frame;
    u8 state;
    u8 spark_life;
    u8 alpha;
    u8 phase;
    s32 attacker;
    f32 damage;
} S_46ECB8_Sub;

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    s32 color;
    u8 roll;
    u8 unk_09;
    s16 life;
    f32 size;
    vu0_q pos;
    S_46ECB8_Sub sub;
} FlameEmitterParticle;

extern void dir_from_angles(void *, f32, f32, f32);

/* Spawns particle type 0x51, a flame emitter (kind 0) or one of its sparks (kind 1), thrown
   almost straight up. phase staggers the emitter's damage ticks. Returns the particle, or 0. */
Particle *particle_spawn_flame_emitter(vu0_v4 *pos, u8 phase, u8 kind, s16 emit_frames, u8 sparks_per_frame, u8 spark_life, s32 attacker, f32 damage, f32 speed_scale) {
    Particle *particle;
    FlameEmitterData *data;
    f32 speed;
    f32 yaw;
    s32 random;
    u8 state_kind;

    particle = particle_alloc(0x51);
    if (particle != 0) {
        data = &particle->data.flame_emitter;
        particle->position = *pos;
        particle->draw_range = 0x70;
        particle->blend = 0x44;
        particle->shape = 0;
        random = random_next();
        particle->texture = fire_vent_textures[0][random & 7];
        particle->size = 21000.0f;
        particle->spin = random_next();
        data->kind = kind;
        data->sparks_per_frame = sparks_per_frame;
        state_kind = data->kind;
        data->attacker = attacker;
        data->damage = damage;
        data->phase = phase;
        data->emit_frames = emit_frames;
        data->spark_life = spark_life;
        switch (state_kind) {
        case 0:
            particle->timer = emit_frames;
            particle->color = 0xFF808080;
            data->state = 0;
            break;
        case 1:
            speed = rand_range(3.0f, 9.0f) * speed_scale * 0.0200000014f;
            yaw = rand_angle();
            dir_from_angles(&data->velocity, speed, yaw, rand_range(1.34390354f, 1.79768908f));
            particle->size = 42000.0f;
            random = random_next();
            data->alpha = (random & 0x1F) + 0x10;
            particle->color = (data->alpha << 24) | 0x808080;
            particle->timer = spark_life;
            data->state = state_kind;
            break;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_0046ECB8 */

/* localdecomp:start func_L01_0046EEA0 */
typedef struct {
    vu0_q q;
    s32 body_moby;
    s32 b;
    u8 c, d;
    s16 e;
    f32 f;
    s32 g;
} FlameDamageInfo;

extern u8 *fire_vent_textures_0046EEA0[];
extern Particle *particle_array_0046EEA0;
extern FlameEmitterParticle *particle_spawn_flame_emitter_0046EEA0(vu0_q *pos, u8 a1, u8 a2, s16 a3, u8 a4, u8 a5, s32 a6, f32 sx, f32 sy);
extern void ball_damage(void *, s32, void *, void *, f32);
extern struct Hero hero;
extern s32 frame_counter_0046EEA0;
__asm__(".extern D_L01_001DFB40_0046EEA0, 16");

static __inline__ s32 read_ratchet_moby(struct Hero *h) { return h->body_moby; }

/* Update of particle type 0x51. The emitter (state 0) throws sparks each frame and every 10th
   frame damages what it touches in the hero's name; a spark (state 1) moves, changes color,
   grows then shrinks and flickers between 8 textures. */
void particle_flame_emitter_update(Particle *particle)
{
    FlameEmitterData *data = &particle->data.flame_emitter;
    vu0_v4 spark_pos;
    FlameDamageInfo damage;
    f32 age_fraction;
    f32 spark_scale;
    s32 i;
    s32 random;

    switch (data->state) {
    case 0:
        i = 0;
        if (data->sparks_per_frame != 0) {
            do {
                spark_pos = particle->position;
                vec_jitter(&spark_pos, 0.05f);
                spark_scale = 1.0f;
                if (particle->timer < 8) {
                    spark_scale = (f32)particle->timer * 0.125f;
                }
                i++;
                particle_spawn_flame_emitter_0046EEA0((vu0_q *)&spark_pos, 0, 1, data->emit_frames, data->sparks_per_frame, data->spark_life, data->attacker, data->damage, spark_scale);
            } while (i < data->sparks_per_frame);
        }
        if (timer_tick_short(&particle->timer) != 0) {
            /* BUG: no return here: the code below still uses the freed particle. */
            particle_free(particle);
        }
        qzero(&damage.q);
        damage.body_moby = read_ratchet_moby(&hero);
        damage.b = 0x10000;
        damage.c = 2;
        damage.e = 0x820;
        damage.d = 1;
        damage.f = 1.0f;
        damage.g = 0;
        if ((frame_counter_0046EEA0 + data->phase) % 10 == 0) {
            ball_damage(&particle->position, 0x10, (void *)damage.body_moby, &damage, 0.2f);
        }
        return;
    case 1:
        vec_add_ab(&particle->position, &particle->position, &particle->data.flame_emitter.velocity);
        age_fraction = ((f32)data->spark_life - (f32)particle->timer) / (f32)data->spark_life;
        particle->color = colour_lerp((data->alpha << 24) | 0x4060, 0x8FAFFF, age_fraction);
        if (age_fraction < 0.6f) {
            particle->size = particle->size + 10836.001f;
        } else {
            particle->size = particle->size - 20160.0f;
        }
        random = random_next();
        particle->texture = fire_vent_textures_0046EEA0[0][random & 7];
        if ((particle - particle_array_0046EEA0) & 1) {
            particle->spin = particle->spin + 1;
        } else {
            particle->spin = particle->spin - 1;
        }
        if (timer_tick_short(&particle->timer) != 0) {
            particle_free(particle);
        }
        return;
    }
}
/* localdecomp:end func_L01_0046EEA0 */

/* localdecomp:start func_L01_0046F148 */

extern s32 colour_from_floats(f32, f32, f32, f32);
extern u8 *wisp_textures[];

/* Spawns a faint grey wisp (particle type 0x52) with a random texture and roll. flags below 5
   give a random size and a short random life, else size 10000 and 15 frames. skip_moby is
   ignored by its collision. Returns the particle, or 0. */
Particle *particle_spawn_wisp(vu0_v4 *pos, vu0_v4 *velocity, u8 flags, s32 skip_moby) {
    Particle *particle = particle_alloc(0x52);
    SplitSmokeData *data;
    if (particle != 0) {
        particle->position = *pos;
        data = &particle->data.split_smoke;
        data->velocity = *velocity;
        particle->color = colour_from_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x44;
        data->spin_phase = rand_range(0.0f, 1.0f);
        particle->spin = (s32)(data->spin_phase * 256.0f);
        particle->texture = wisp_textures[0][random_next() & 7];
        data->flags = flags;
        data->age = 0;
        data->settled_frames = 0;
        if (flags < 5) {
            particle->size = rand_range(7000.0f, 10000.0f);
            particle->timer = 15 - random_next() % 12;
        } else {
            particle->timer = 15;
            particle->size = 10000.0f;
        }
        data->skip_moby = skip_moby;
    }
    return particle;
}
/* localdecomp:end func_L01_0046F148 */

/* localdecomp:start func_L01_0046F2B8 */
typedef struct {
    f32 x, y, z, w;
    f32 roll_turns;
    s16 unk_14;
    s16 unk_16;
    u8 flags;
    s32 skip_moby;
} WispData;

typedef struct {
    u8 unk_00, unk_01, unk_02, unk_03;
    s32 unk_04;
    u8 unk_08, unk_09;
    s16 timer;
    f32 size;
    vu0_v4 pos;
    WispData q;
} WispParticle;


extern u8 *wisp_textures_0046F2B8[];

/* Update of the wisp (particle type 0x52): moves it, rising and spinning, until it hits the
   world, then spreads out, fades and shrinks. When its first timer runs out it also leaves a
   second wisp with a jittered velocity. */
void particle_wisp_update(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 rand_below(s32);
    extern int coll_line(void *, void *, int, int, int);
    extern WispParticle *particle_spawn_wisp_0046F2B8(vu0_q *, vu0_q *, u8, s32);
    SplitSmokeData *data = &particle->data.split_smoke;
    vu0_v4 next_pos;
    vu0_v4 prev_pos;
    WispHitInfo hit_info;
    WispParticle *child;
    u8 *textures;
    f32 spread;
    f32 f;
    f32 spin_direction;
    f32 phase;
    s32 hit_world;
    s32 n;
    u8 flags;
    s32 flag_bits;

    if (particle->timer != 0 && timer_tick_short(&particle->timer)) {
        data->flags |= 0x88;
        spread = particle->size / 900000.0f;
        particle->size *= 0.8f;
        vec_scale(&next_pos, &data->velocity, rand_range(0.5f, 0.7f));
        prev_pos.x = particle->position.x + rand_range(-spread, spread);
        prev_pos.y = particle->position.y + rand_range(-spread, spread);
        prev_pos.z = particle->position.z + rand_range(-spread, spread);
        next_pos.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        next_pos.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        next_pos.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        child = particle_spawn_wisp_0046F2B8((vu0_q *)&prev_pos, (vu0_q *)&next_pos, 0x88, data->skip_moby);
        if (child != 0) {
            child->timer = 2;
            child->size = particle->size;
        }
        vec_scale(&data->velocity, &data->velocity, rand_range(0.5f, 0.7f));
        data->velocity.x += rand_range(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        data->velocity.y += rand_range(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        data->velocity.z += rand_range(-data->velocity.z * 0.2f, 0.0f);
        particle->position.x += rand_range(-spread, spread);
        particle->position.y += rand_range(-spread, spread);
        particle->position.z += rand_range(-spread, spread);
    }
    textures = wisp_textures_0046F2B8[0];
    n = particle->texture - textures[0];
    particle->texture = textures[(particle->timer + data->settled_frames + n) & 7];
    hit_world = 0;
    vec_add_ab(&next_pos, &particle->position, &data->velocity);
    if (data->age >= 3) {
        vec_sub_ab(&prev_pos, &particle->position, &data->velocity);
    } else {
        prev_pos = particle->position;
    }
    vec_scale(&hit_info, &hit_info, 0.01f);
    flags = data->flags;
    if (flags & 8) {
        if ((particle->color & 0xFF000000) == 0) {
            particle_free(particle);
            return;
        }
        data->flags = flags | 8;
        if (rand_below(3) == 0) {
            hit_world = coll_line(&prev_pos, &next_pos, 0, data->skip_moby, 0) != 0;
        }
    } else {
        hit_info.skip_moby = data->skip_moby;
        hit_info.f3C = 1.0f;
        hit_info.v = *(vu0_q *)&data->velocity;
        hit_info.w34 = 1;
        hit_info.w40 = 1;
        if (rand_below(3) == 0) {
            hit_world = coll_line(&prev_pos, &next_pos, 0, data->skip_moby, (int)&hit_info) != 0;
        }
    }
    /* Flag 8 means the wisp has hit the world. */
    if (hit_world) {
        data->flags |= 8;
    } else {
        particle->position = next_pos;
    }
    if (data->flags & 8) {
        data->settled_frames++;
        particle->size -= 26000.002f;
        if (particle->size <= 0.0f) {
            particle_free(particle);
            return;
        }
    } else {
        particle->size += 20800.002f;
    }
    f = (f32)data->age / 15.0f * 0.0064000003f + 0.08f;
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (0.08f < f) {
        f = 0.08f;
    }
    if (data->flags & 8) {
        f = f / ((f32)data->settled_frames / 7.0f + 1.0f);
    }
    particle->color = (particle->color & 0xFFFFFF) | ((s32)(f * 256.0f) << 24);
    data->velocity.z += 0.000288f;
    if (data->age >= 22 || (data->flags & 8)) {
        data->velocity.x *= 0.95f;
        data->velocity.y *= 0.95f;
    }
    flag_bits = data->flags;
    spin_direction = -1.0f;
    if (flag_bits & 1) {
        spin_direction = 1.0f;
    }
    if (flag_bits & 8) {
        data->velocity.z += 0.000288f;
        data->spin_phase += spin_direction * -0.012f / (f32)data->settled_frames;
    } else {
        data->spin_phase += spin_direction * -0.012f;
    }
    if (1.0f < data->spin_phase) {
        data->spin_phase -= 1.0f;
    }
    if (data->spin_phase < 0.0f) {
        data->spin_phase += 1.0f;
    }
    particle->spin = (s32)(data->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_0046F2B8 */

LINKER_REMNANT("asm/levels", func_L01_0046F930);

/* localdecomp:start func_L01_0046F938 */

extern Particle *particle_spawn_ripple(vu0_v4 *, s32, s32, f32, f32);
extern void particle_spawn_falling(void *, void *, s32, s32);

/* Update of particle type 0x53, probably a water spray: grows it and moves it under gravity, now
   and then leaving a ripple below the water height and, after 50 frames, shedding falling drops. */
void particle_water_spray_update(Particle *particle) {
    WaterSprayData *data = &particle->data.water_spray;
    vu0_v4 *pos = &particle->position;
    data->growth_time = data->growth_time + 0.0090000005f;
    data->velocity.z = data->velocity.z - data->velocity.w;
    particle->size = data->growth_rate * data->growth_time * 210000.0f;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (particle->position.z <= data->water_height) {
        if (rand_below(6) == 1) {
            particle_spawn_ripple(pos, 0, -1, 0.4f, 31500.002f);
        }
    }
    if (rand_below(6) == 1 && (s16)(u16)data->age >= 0x32) {
        particle_spawn_falling(&particle->position, &data->velocity, 1, 0x11);
    }
    data->age++;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046F938 */

LINKER_REMNANT("asm/levels", func_L01_0046FA80);

/* localdecomp:start func_L01_0046FA88 */

/* Update of particle type 0x54: pulses its alpha as a sine of the time left, with a set
   amplitude, and frees it when the timer runs out. */
void particle_alpha_sine_update(Particle *particle) {
    if (particle != 0) {
        AlphaSineData *data = &particle->data.alpha_sine;
        if (timer_tick_short(&data->frames_left) != 0) {
            particle_free(particle);
        } else {
            f32 angle = (f32)data->frames_left / (f32)data->total_life * DEG_TO_RAD(360.0f);
            f32 alpha;
            s32 rgba;

            alpha = (f32)data->max_alpha * fast_sin(angle);
            rgba = particle->color;
            particle->color = (rgba & 0xFFFFFF) + ((s32)fabs_asm(alpha) << 24);
        }
    }
}
/* localdecomp:end func_L01_0046FA88 */

/* localdecomp:start func_L01_0046FB40 */
extern void particle_flame_update(Particle *);
/* Retail saves $s3 with a 128-bit sq. SN cc1's register_precision attribute sets that save
   width, as rac2 src/levels/shared/L01_00324550-narrowsave.c does for $ra. */
Particle *particle_spawn_flame(vu0_v4 *start, struct MuseumFlameExhibitVars *velocity, s32 life, s32 color, s32 spin, s32 alpha, s32 end_alpha, s32 carry,
                      f32 size, f32 end_size, f32 gravity) __attribute__((register_precision(s3, 128)));
/* Spawns a flame (particle type 0x55) whose alpha and size go from alpha and size to end_alpha
   and end_size over life frames. spin is added to its roll each frame, gravity comes off the
   vertical speed, and it stores `particle_flame_update` as its update. Returns the particle, or 0. */
Particle *particle_spawn_flame(vu0_v4 *start, struct MuseumFlameExhibitVars *velocity, s32 life, s32 color, s32 spin, s32 alpha, s32 end_alpha, s32 carry,
                      f32 size, f32 end_size, f32 gravity) {
    Particle *particle;
    f32 frames;
    f32 alpha_rate;
    FlameData *data;

    particle = particle_alloc(0x55);
    if (particle != 0) {
        particle->position = *start;
        particle->position.w = (f32)carry;
        particle->color = (alpha << 24) | color;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        particle->size = size;
        particle->spin = rand_below(0xFF);
        particle->texture = particle_type_textures[0x55][0];
        frames = (f32)life;
        alpha_rate = (f32)(end_alpha - alpha) / frames * 0.05f;
        data = &particle->data.flame;
        data->velocity[0] = velocity->velocity;
        data->velocity[1] = velocity->unk_04;
        data->velocity[2] = velocity->unk_08;
        data->gravity = gravity;
        data->spin = spin;
        if (alpha_rate > 1.0f) alpha_rate = 1.0f;
        data->alpha = (f32)alpha;
        data->alpha_rate = alpha_rate * 32767.0f;
        data->size_step = (end_size - size) / frames;
        particle->timer = abs_asm(life);
        data->update = particle_flame_update;
    }
    return particle;
}
/* localdecomp:end func_L01_0046FB40 */

/* localdecomp:start func_L01_0046FD18 */
/* Update of the flame: steps its alpha and size, moves it under gravity, carries it with moving
   platforms when asked, and frees it when its timer runs out. */
void particle_flame_update(Particle *particle) {
    FlameData *data;
    vu0_v4 velocity;
    f32 alpha;
    f32 carry;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.flame;
    alpha = data->alpha + (f32)data->alpha_rate * 0.00061037f;
    data->alpha = alpha;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)alpha << 24);
    velocity.x = data->velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    velocity.w = 0.0f;
    vec_add_ab(&particle->position, &particle->position, &velocity);
    data->velocity[2] = data->velocity[2] - data->gravity;
    carry = particle->position.w;
    if (carry != 0.0f) {
        if (carry == 2.0f) {
            vec_copy_unless_flag(&particle->position, &particle->position);
        }
        particle->position.w = 2.0f;
    }
    particle->spin = particle->spin + data->spin;
    particle->size = particle->size + data->size_step;
}
/* localdecomp:end func_L01_0046FD18 */

LINKER_REMNANT("asm/levels", func_L01_0046FE58);

/* localdecomp:start func_L01_0046FE60 */

extern s32 colour_lerp_forward_0046FE60(s32, s32, f32);

/* Update of particle type 0x56, a keyframed particle: damps and moves it, and lerps its color
   and size between the keys of its animation by age. Frees it when its timer runs out. */
void particle_keyframe_update(Particle *particle)
{
    KeyframeData *data;
    ParticleKeyframes *anim;
    s32 age;
    f32 blend;

    data = &particle->data.keyframe;
    anim = data->keyframes;
    vec_scale(&data->velocity, &data->velocity, (anim->drag - 1.0f) * 1.2f + 1.0f);
    vec_add_ab(&particle->position, &particle->position, &particle->data.keyframe.velocity);
    particle->spin = particle->spin + (u8)data->spin;
    age = (s16)((u16)anim->total_life - (u16)particle->timer);
    if (anim->frames[data->key + 1] < age && data->key < (s16)anim->last_key) {
        data->key = (u16)data->key + 1;
    }
    blend = (f32)(age - anim->frames[data->key]) / (f32)(anim->frames[data->key + 1] - anim->frames[data->key]);

    particle->color = colour_lerp_forward_0046FE60(anim->colors[data->key], anim->colors[data->key + 1], blend);
    particle->size = ((f32)anim->sizes[data->key] + blend * (f32)(anim->sizes[data->key + 1] - anim->sizes[data->key])) * 1000.0f;

    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_0046FE60 */

LINKER_REMNANT("asm/levels", func_L01_0046FFF8);

/* localdecomp:start func_L01_00470000 */

extern s32 decrement_packed_countdown_00470000(s32 *, s32);
extern vu0_v4 camera_position_00470000;

/* Update of particle type 0x57, a glow on a moby: fades its alpha up to a set level while a byte
   at the moby's +0x31 is set (probably drawn) and down otherwise, and keeps it on the moby or a
   point of it, pulled toward the camera. Fades out and frees it once the moby is gone. */
void particle_moby_glow_update(Particle *particle) {
    vu0_v4 point_pos;
    vu0_v4 to_camera;
    MobyGlowData *data;
    struct Moby *moby;
    s32 alpha;
    s32 max_alpha;

    if (particle == 0) {
        return;
    }
    data = &particle->data.moby_glow;
    particle->spin++;
    moby = data->moby;
    if (moby == 0 || (u8)moby->state == 0xFE || (u8)moby->state == 0xFD) {
        if (decrement_packed_countdown_00470000(particle->rgba, 4)) {
            particle_free(particle);
        }
        return;
    }
    alpha = particle->color >> 24;
    max_alpha = data->max_alpha;
    if (moby->in_view != 0 && !(moby->mode_flags & 2)) {
        if (alpha < max_alpha) {
            alpha += 4;
            if (max_alpha < alpha) {
                alpha = max_alpha;
            }
        }
    } else {
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
        }
    }
    particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
    if (data->point == -1) {
        particle->position = data->moby->position;
        return;
    }
    moby_point_position(data->moby, data->point, &point_pos);
    vec_sub_ba(&to_camera, &camera_position_00470000, &point_pos);
    vec_set_length(&to_camera, &to_camera, 0.4f);
    vec_add_ab(&particle->position, &point_pos, &to_camera);
}
/* localdecomp:end func_L01_00470000 */

LINKER_REMNANT("asm/levels", func_L01_00470148);
