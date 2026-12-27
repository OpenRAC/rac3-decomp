#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/particles/particle_burst_update.h"
#include "structs/hero.h"
#include "structs/particle.h"
#include "vu0.h"

/* declared by `particle_glow_update` in L01_00470A28.c, which this file was cut from */
extern f32 rand_range(f32, f32), vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void vec_copy_unless_flag(void *, void *);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* localdecomp:start func_L01_00470E48 */
extern s32 timer_tick(void *);
extern int timer_tick_short(s16 *);

/* Copies three floats into the x, y and z of out and sets its w to 0. */
static __inline__ void vcopy3_00470E48(vu0_v4 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Update of a burst part (particle type 0x5C): after its delay, for the first grow_frames it
   moves from its starting size toward the middle size and half alpha, then on to the end size
   and alpha 0, moving all the while. Frees it outside the 2 to 1021 range or when its timer runs
   out. */
void particle_burst_update(Particle *particle) {
    BurstData *data = &particle->data.burst;
    vu0_v4 step;
    s32 age;
    u8 start_alpha;
    s32 half_alpha;
    s32 alpha;
    f32 blend;
    f32 start_size;
    particle->spin += data->spin;
    if (timer_tick(&data->delay)) {
        age = data->total_life - particle->timer;
        if (age < data->grow_frames) {
            blend = (f32)age / 5.0f;
            start_size = data->start_size;
            particle->size = start_size + ((data->end_size + start_size) * 0.5f - start_size) * blend;
            half_alpha = data->start_alpha >> 1;
            start_alpha = data->start_alpha;
            alpha = (s32)((f32)start_alpha + (f32)(half_alpha - start_alpha) * blend);
        } else {
            blend = (f32)particle->timer / (f32)(data->total_life - 6);
            particle->size = data->end_size + ((data->end_size + data->start_size) * 0.5f - data->end_size) * blend;
            alpha = (s32)((f32)(data->start_alpha >> 1) * blend + 0.0f);
        }
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        vcopy3_00470E48(&step, data->velocity);
        vec_add_ab(&particle->position, &particle->position, &step);
        if (particle->position.x < 2.0f || 1021.0f < particle->position.x || particle->position.y < 2.0f || 1021.0f < particle->position.y || particle->position.z < 2.0f || 1021.0f < particle->position.z || timer_tick_short(&particle->timer)) {
            particle_free(particle);
            return;
        }
    }
    if (particle->position.w != 0.0f) {
        if (particle->position.w == 2.0f) {
            vec_copy_unless_flag(&particle->position, &particle->position);
        }
        particle->position.w = 2.0f;
    }
}
/* localdecomp:end func_L01_00470E48 */

LINKER_REMNANT("asm/levels", func_L01_004710E8);

/* localdecomp:start func_L01_004710F8 */


/* Update of particle type 0x5E: grows it and moves it under gravity, with a pale color whose
   alpha is the frames left. */
void particle_growing_drop_update(Particle *particle) {
    GrowingDropData *data = &particle->data.growing_drop;
    vu0_v4 velocity;
    data->growth_time = data->growth_time + 0.001f;
    data->velocity.z = data->velocity.z - 0.0043200003f;
    particle->size = data->growth_rate * data->growth_time * 210000.0f;
    velocity = particle->data.growing_drop.velocity;
    vec_add_ba(&particle->position, &particle->position, &velocity);
    particle->color = (particle->timer << 24) | 0xFFD2D2;
    particle->spin += data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004710F8 */

/* localdecomp:start func_L01_004711C0 */
/* Update of particle type 0x5F, a two-ended streak: moves it under gravity, puts the tail 0.4 of
   the velocity behind the head and fades both ends near the end of its life. */
void particle_streak_update(Particle *particle) {
    vu0_v4 *velocity = &particle->data.glare.velocity;
    vu0_v4 old_pos;
    vu0_v4 trail;
    f32 speed;
    s32 life_left;
    s32 fade_frames;
    s32 alpha;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    old_pos = particle->position;
    vec_add_ba(&particle->position, &particle->position, velocity);
    velocity->z = velocity->z - velocity->w;
    speed = vec_length(velocity);
    vec_set_length(&trail, velocity, speed * 0.4f);
    vec_sub_ab(&particle->data.glare.tail, &particle->position, &trail);
    particle->data.glare.tail.w = 1.0f;
    life_left = particle->timer;
    fade_frames = particle->spin;
    if (life_left < fade_frames) {
        alpha = (s32)((f32)life_left / (f32)fade_frames * 127.0f);
        particle->tail_color = (alpha << 24) | 0xFFFFFF;
        particle->color = (alpha << 24) | 0xFFFFFF;
    }
}
/* localdecomp:end func_L01_004711C0 */

LINKER_REMNANT("asm/levels", func_L01_004712D8);

/* localdecomp:start func_L01_004712E0 */

__asm__(".extern D_L01_001D7F84, 4");
extern f32 particle_damped_fall_drag;

/* Update of particle type 0x60: damps and moves it under gravity, keeps alpha 64 until its last
   frames and then fades it out. */
void particle_damped_fall_update(Particle *particle) {
    DampedFallData *data = &particle->data.damped_fall;
    vec_scale(&data->velocity, &data->velocity, particle_damped_fall_drag);
    data->velocity.z = data->velocity.z - data->gravity;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (particle->timer < data->fade_frames) {
        particle->color = ((s32)((f32)particle->timer / (f32)data->fade_frames * 64.0f) << 24) | 0x808080;
    } else {
        particle->color = 0x40808080;
    }
    particle->spin += data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004712E0 */

/* localdecomp:start func_L01_004713C8 */
extern u8 *particle_sprite_textures[];
extern Particle *particle_alloc(s32);
extern s32 rand_below(s32);
extern void particle_sprite_update();
/* Spawns a sprite (particle type 0x61) whose size and alpha go from start to end values over
   life frames, flying with a velocity under gravity. Returns the particle, or 0. */
Particle *particle_spawn_sprite(vu0_v4 *start_pos, f32 *velocity, s32 life, s32 color, s32 spin, s32 start_alpha, s32 end_alpha, f32 start_size,
                         f32 end_size, f32 gravity, s32 texture_entry) {
    Particle *particle = particle_alloc(0x61);
    SpriteData *data;
    if (particle != 0) {
        particle->position = *start_pos;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->color = (start_alpha << 24) | color;
        particle->shape = 0;
        particle->size = start_size;
        particle->spin = rand_below(0xFF);
        particle->texture = particle_sprite_textures[0][texture_entry];
        particle->timer = life;
        data = &particle->data.sprite;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        data->update = particle_sprite_update;
        data->gravity = gravity;
        data->spin = spin;
        data->size_step = (end_size - start_size) / (f32)life;
        data->alpha_step = (end_alpha - start_alpha) / life;
    }
    return particle;
}
/* localdecomp:end func_L01_004713C8 */

/* localdecomp:start func_L01_00471530 */

extern s32 level_custom_gravity;
extern void vec_copy_unless_flag_00471530(void *, void *);
extern void gravity_up(void *, void *);

/* Update of the sprite (particle type 0x61): steps its alpha, size and roll and moves it with
   moving platforms. Gravity is straight down, or along the direction `gravity_up` gives
   when a flag is set. */
void particle_sprite_update(Particle *particle) {
    SpriteData *data;
    vu0_v4 velocity;
    vu0_v4 up;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.sprite;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    velocity.w = 0.0f;
    vec_add_ab(&particle->position, &particle->position, &velocity);
    vec_copy_unless_flag_00471530(&particle->position, &particle->position);
    if (level_custom_gravity == 0) {
        data->velocity[2] = data->velocity[2] - data->gravity;
    } else {
        gravity_up(&particle->position, &up);
        vec_set_length(&up, &up, -data->gravity);
        vec_add_ab(&particle->position, &particle->position, &up);
    }
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_00471530 */

LINKER_REMNANT("asm/levels", func_L01_00471668);

/* localdecomp:start func_L01_00471670 */


/* Update of particle type 0x62: steps its alpha, size and roll and moves it under gravity until
   its timer runs out. */
void particle_lerp_fall_update(Particle *particle) {
    SpriteData *data = &particle->data.sprite;
    vu0_v4 velocity;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    velocity.w = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &velocity);
    particle->spin += data->spin;
    particle->size += data->size_step;
    data->velocity[2] = data->velocity[2] - data->gravity;
}
/* localdecomp:end func_L01_00471670 */

LINKER_REMNANT("asm/levels", func_L01_00471740);

/* localdecomp:start func_L01_00471748 */


extern struct Hero hero;
extern s32 frame_counter_00471748;
__asm__(".extern D_L01_001DFB40_00471748, 16");
extern vu0_v4 game_camera;
extern f32 vec_distance(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);

/* Update of particle type 0x63, probably smoke: drifts and slows with a slight sway, is pushed
   aside and spun when the moving hero is within 1.05 units, and fades out. Two color sets are
   chosen by the length of the fade. */
void particle_pushable_smoke_update(Particle *particle) {
    SwayingData *data = &particle->data.swaying;
    vu0_v4 push;
    vu0_v4 hero_pos;
    s32 fade_frames;
    vu0_v4 *hero_pos_ptr;

    vec_copy_unless_flag(&particle->position, &particle->position);
    vec_scale(&data->velocity, &data->velocity, 0.9f);
    data->velocity.z = data->velocity.z - data->velocity.w;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    hero_pos_ptr = &hero.pos;
    if (vec_distance(&particle->position, hero_pos_ptr) < 1.05f) {
        if (hero.speed_own_a != 0.0f) {
            hero_pos = *hero_pos_ptr;
            vec_sub_ab(&push, &particle->position, &hero_pos);
            vec_set_length(&push, &push, hero.speed_own_a * 0.2f + rand_range(0.1f, 2.0f) * 0.020000001f * 0.15f);
            particle->spin += (s32)((f32)data->spin * hero.speed_own_a * 0.5f);
            vec_add_ab(&particle->position, &particle->position, &push);
        }
    }
    if (frame_counter_00471748 % 10 == 0) {
        f32 sway;
        data->sway_phase = angle_add(data->sway_phase, 1.0f);
        sway = fast_sin(data->sway_phase) * 0.0075f;
        vec_set_length(&push, &game_camera, sway);
        vec_add_ab(&data->velocity, &data->velocity, &push);
    }
    fade_frames = data->fade_frames;
    if (fade_frames >= 0xA0) {
        if (particle->timer < fade_frames) {
            particle->color = ((s32)((f32)particle->timer / (f32)fade_frames * 128.0f) << 24) | 0x353535;
        } else {
            particle->color = 0x9F353535;
        }
    } else {
        if (particle->timer < fade_frames) {
            particle->color = ((s32)((f32)particle->timer / (f32)fade_frames * 64.0f) << 24) | 0x909090;
        } else {
            particle->color = 0x40909090;
        }
    }
    particle->spin += data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00471748 */

/* localdecomp:start func_L01_00471A30 */
extern u8 *particle_floor_fall_textures[];
extern f32 particle_floor_fall_growth;
__asm__(".extern D_L35_001D7DB4, 4");

/* Update of particle type 0x64: moves it by its velocity and an optional second one, applies
   gravity once its timer has run out, grows it when it uses the first texture of its list, and
   frees it below its floor height. */
void particle_floor_fall_update(Particle *particle) {
    FloorFallData *data = &particle->data.floor_fall;
    vu0_v4 *extra_velocity;
    if (timer_tick_short(&particle->timer)) {
        data->velocity.z -= data->gravity;
    }
    __asm__ __volatile__(
        "lqc2    $vf1, 0x10(%0)\n"
        "lqc2    $vf2, 0x20(%0)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2    $vf1, 0x10(%0)\n"
        : : "r"(particle) : "memory");
    extra_velocity = data->extra_velocity;
    if (extra_velocity != 0) {
        __asm__ __volatile__(
            "lqc2    $vf2, 0x0(%1)\n"
            "lqc2    $vf1, 0x10(%0)\n"
            "vadd.xyz $vf1, $vf1, $vf2\n"
            "sqc2    $vf1, 0x10(%0)\n"
            : : "r"(particle), "r"(extra_velocity) : "memory");
    }
    particle->spin += data->spin;
    if (particle->texture == particle_floor_fall_textures[0][0]) {
        particle->size += particle_floor_fall_growth * 0.020000001f * 210000.0f;
    }
    if (particle->position.z < data->floor_z) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00471A30 */

/* localdecomp:start func_L01_00471B20 */

extern f32 fast_cos(f32);
extern f32 angle_between(f32, f32);

/* Update of particle type 0x65: circles it in the x-z plane round a center while its size
   changes, and frees it when the angle reaches the end angle. */
void particle_orbit_update(Particle *particle) {
    OrbitData *data = &particle->data.orbit;

    particle->spin += data->spin;
    data->angle = angle_add(data->angle, data->speed);
    particle->size += data->size_step;
    particle->position.x = particle->data.orbit.orbit->center.x + data->radius * fast_cos(data->angle);
    particle->position.z = particle->data.orbit.orbit->center.z + data->radius * fast_sin(data->angle);
    if (angle_between(data->angle, particle->data.orbit.orbit->end_angle) < __builtin_fabsf(data->speed + data->speed)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00471B20 */

/* localdecomp:start func_L01_00471BF0 */
extern Particle *particle_alloc_00471BF0(s32);
extern u8 *D_L01_00221230_00471BF0[];
extern f32 rand_angle(void);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

/* Spawns particle type 0x66, a small flake with a random size, gravity and spin that settles on
   the ground below pos. n is the life, converted by 5/6. Returns the particle, or 0. */
Particle *particle_spawn_ash_flake(vu0_v4 *pos, vu0_v4 *velocity, s32 life) {
    Particle *particle = particle_alloc_00471BF0(0x66);
    AshFlakeData *data;
    vu0_v4 *particle_pos;
    if (particle != 0) {
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        particle->shape = 0;
        data = &particle->data.ash_flake;
        particle_pos = &particle->position;
        particle->texture = D_L01_00221230_00471BF0[0][0];
        particle->size = rand_range(0.03f, 0.175f) * 210000.0f;
        particle->spin = rand_below(0xFF);
        particle->timer = (life * 5 + 2) / 6;
        particle->position = *pos;
        particle->data.ash_flake.velocity = *velocity;
        data->velocity.w = rand_range(4.6f, 8.6f) * 0.00040000002f;
        data->double_size = particle->size + particle->size;
        data->spin = rand_int(0, 3);
        data->fade_frames = (life / 2 * 5 + 2) / 6;
        data->sway_phase = rand_angle();
        data->ground_height = raycast_down_height_front(particle_pos, 0, 0, 0.5f);
    }
    return particle;
}
/* localdecomp:end func_L01_00471BF0 */

/* localdecomp:start func_L01_00471D88 */
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 frame_counter;

/* Update of particle type 0x66: slows it, lets it fall with a slight sway until it is close to
   the ground height, re-checks the ground there, and fades it out near the end. */
void particle_ash_flake_update(Particle *particle) {
    AshFlakeData *data = &particle->data.ash_flake;
    vu0_v4 *pos = &particle->position;
    vu0_v4 vec;
    f32 sway;
    vec_scale(&data->velocity, &data->velocity, 0.9f);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (data->ground_height + 0.25f < particle->position.z) {
        data->velocity.z -= data->velocity.w;
        particle->spin += data->spin;
        if (frame_counter % 10 == 0) {
            data->sway_phase = angle_add(data->sway_phase, 1.0f);
            sway = fast_sin(data->sway_phase) * 0.0075f;
            vec_set_length(&vec, &game_camera, sway);
            vec_add_ab(&data->velocity, &data->velocity, &vec);
        }
    } else {
        vec = particle->position;
        vec.z -= 0.35f;
        if (coll_line(pos, &vec, 2, 0, 0) == 0) {
            data->ground_height = raycast_down_height_front(pos, 0, 0, 0.5f);
        }
    }
    if (particle->timer < data->fade_frames) {
        particle->color = ((s32)((f32)particle->timer / (f32)data->fade_frames * 128.0f) << 24) | 0x50505;
    } else {
        particle->color = 0x9F050505;
    }
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00471D88 */

LINKER_REMNANT("asm/levels", func_L01_00471F70);

/* localdecomp:start func_L01_00471F78 */
/* Update of particle type 0x67: frees it when its timer runs out. */
void particle_lifetime_update(Particle *particle) {
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00471F78 */

/* localdecomp:start func_L01_00471FB0 */

extern f32 camera_position_z[];
extern s32 ambient_particle_count;
extern s32 ambient_particle_count_00471FB0;
__asm__(".extern D_L01_001E02B4_00471FB0, 4");
extern f32 ambient_particle_wind;
__asm__(".extern D_L01_001E02C0, 16");
extern vu0_v4 D_L01_001E29F0;

/* Update of particle type 0x68, a drifting ambient particle: fades in, and fades out once it is
   7 below the camera or its optional timer ends, then frees itself and lowers a shared count.
   Without the timer it also sways. */
void particle_ambient_drift_update(Particle *particle)
{
    AmbientData *data;
    vu0_v4 sway;
    s32 alpha;
    s32 rgba;
    f32 height;

    data = &particle->data.ambient;
    height = particle->position.z - camera_position_z[0];
    if (height < -7.0f || (data->timed != 0 && timer_tick_short(&particle->timer) != 0)) {
        alpha = data->max_alpha - 1;
        data->max_alpha = alpha;
        if (alpha <= 0) {
            particle_free(particle);
            ambient_particle_count_00471FB0 = ambient_particle_count - 1;
            return;
        }
        particle->color = (particle->color & 0xFFFFFF) + (alpha << 24);
    } else {
        rgba = particle->color;
        if ((rgba >> 24) < data->max_alpha) {
            particle->color = rgba + 0x1000000;
        }
    }
    if (((s32)particle & 0x80) == 0) {
        particle->spin = particle->spin + 2;
    } else {
        particle->spin = particle->spin - 2;
    }
    vec_add_ba(&particle->position, &particle->position, &data->velocity);
    vec_add_ab(&particle->position, &particle->position, &ambient_particle_wind);
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->timed == 0) {
        height = fast_sin((f32)(frame_counter & (particle->timer - 1)) / (f32)particle->timer * 6.2831855f);
        vec_scale(&sway, &D_L01_001E29F0, height * 0.020000001f);
        vec_add_ba(&particle->position, &sway, &particle->position);
    }
}
/* localdecomp:end func_L01_00471FB0 */

LINKER_REMNANT("asm/levels", func_L01_00472150);

/* localdecomp:start func_L01_00472158 */


/* Update of particle type 0x69: steps its alpha, size and roll and moves it under gravity and
   with moving platforms until its timer runs out. */
void particle_lerp_fall_platform_update(Particle *particle) {
    SpriteData *data;
    vu0_v4 velocity;
    if (timer_tick_short(&particle->timer) != 0) {
        particle_free(particle);
        return;
    }
    data = &particle->data.sprite;
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    velocity.x = data->velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    velocity.w = 0.0f;
    vec_add_ba(&particle->position, &particle->position, &velocity);
    vec_copy_unless_flag(&particle->position, &particle->position);
    data->velocity[2] = data->velocity[2] - data->gravity;
    particle->spin += data->spin;
    particle->size += data->size_step;
}
/* localdecomp:end func_L01_00472158 */

/* localdecomp:start func_L01_00472238 */
extern u8 *particle_ember_smoke_textures[];
/* Spawns particle type 0x6A, probably a smoke puff: a random dark color and alpha, growing from
   a small to a large random size, with velocity scaled by speed_scale. Returns the particle, or
   0. */
Particle *particle_spawn_ember_smoke(vu0_v4 *pos, f32 *velocity, f32 speed_scale, s32 blend, s32 life) {
    Particle *particle = particle_alloc(0x6A);
    EmberSmokeData *data;
    vu0_q t;
    s32 grey;
    if (particle != 0) {
        t = *(vu0_q *)pos;
        particle->blend = blend;
        data = &particle->data.ember_smoke;
        *(vu0_q *)&particle->position = t;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->spin = rand_below(0xFF);
        particle->texture = particle_ember_smoke_textures[0][0];
        particle->timer = life;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        grey = rand_int(0xF, 0x1F);
        data->end_color = (grey << 16) + (grey << 8) + grey;
        data->spin = rand_int(1, 4);
        data->total_life = life;
        data->fading_out = 0;
        data->alpha = rand_int(0x5F, 0x7F);
        data->start_size = rand_range(0.0625f, 0.125f) * 210000.0f;
        data->end_size = rand_range(0.5f, 0.6f) * 210000.0f;
        data->speed_scale = speed_scale;
        particle->color = (data->alpha << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_00472238 */

/* localdecomp:start func_L01_004723B0 */
extern s32 colour_lerp(s32, s32, f32);
extern f32 quad_ease_out(f32);
extern f32 float_squared(f32);

/* Update of particle type 0x6A: in its first phase it changes color and grows while its movement
   eases out; when that timer ends it gets 17 more frames to fade out, then it is freed. */
void particle_ember_smoke_update(Particle *particle)
{
    EmberSmokeData *data = &particle->data.ember_smoke;
    vu0_v4 step;
    vu0_v4 velocity;
    f32 life_left;
    f32 age_fraction;

    velocity.w = 0.0f;
    velocity.x = particle->data.ember_smoke.velocity[0];
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    vec_copy_unless_flag(&particle->position, &particle->position);
    life_left = (f32)particle->timer / (f32)data->total_life;
    age_fraction = 1.0f - life_left;
    if (data->fading_out == 0) {
        particle->color = colour_lerp(0x103080, data->end_color, age_fraction) | (data->alpha << 24);
        particle->size = data->start_size + (data->end_size - data->start_size) * age_fraction;
        vec_scale(&step, &velocity, data->speed_scale * quad_ease_out(age_fraction));
    } else {
        f32 fade = float_squared(age_fraction);
        f32 alpha = (f32)data->alpha;
        particle->color = data->end_color | ((s32)(alpha - alpha * fade) << 24);
        vec_scale(&step, &velocity, data->speed_scale);
    }
    vec_add_ba(&particle->position, &step, &particle->position);
    particle->spin = particle->spin + data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        if (data->fading_out == 0) {
            data->fading_out = 1;
            data->total_life = 0x11;
            particle->timer = 0x11;
        } else {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_004723B0 */

/* localdecomp:start func_L01_00472560 */
extern Particle *particle_alloc_00472560(s32);
extern u8 *particle_ranged_ember_textures[];

/* Spawns particle type 0x6B, a dark puff with random spin, size and speed that travels at most
   scale units along vel. Returns the particle, or 0. */
Particle *particle_spawn_ranged_ember_smoke(vu0_v4 *pos, f32 *velocity, f32 max_distance, s32 blend, s32 life) {
    Particle *particle;
    RangedEmberData *data;
    s32 grey;

    particle = particle_alloc_00472560(0x6B);
    if (particle != 0) {
        particle->position = *pos;
        particle->blend = blend;
        particle->shape = 0;
        data = &particle->data.ranged_ember;
        particle->draw_range = 0x44;
        particle->spin = rand_below(0xFF);
        particle->texture = *particle_ranged_ember_textures[0];
        particle->timer = life;
        data->velocity[0] = velocity[0];
        data->velocity[1] = velocity[1];
        data->velocity[2] = velocity[2];
        /* BUG: the limits are the wrong way round, so this gives 15 to 17. */
        grey = rand_int(0xF, 0xB);
        data->end_color = (grey << 16) + (grey << 8) + grey;
        data->spin = rand_int(1, 4);
        data->total_life = life;
        data->flags = 0;
        data->alpha = rand_int(0x5F, 0x7F);
        data->start_size = rand_range(0.125f, 0.15f) * 0.5f * 210000.0f;
        data->end_size = rand_range(0.25f, 0.5f) * 210000.0f;
        data->max_distance = (s32)(max_distance * 128.0f);
        data->start_speed = (s32)(rand_range(0.9f, 1.1f) * 0.10000001f * 128.0f);
        data->end_speed = (s32)(rand_range(0.0f, 0.0125f) * 128.0f);
        data->travelled = 0;
        particle->color = (data->alpha << 24) | 0x103080;
    }
    return particle;
}
/* localdecomp:end func_L01_00472560 */

/* localdecomp:start func_L01_00472758 */


/* Update of particle type 0x6B: first changes color and size while its speed goes from the start
   to the end value, then fades out over 17 frames. It moves along its velocity until it has gone
   its full distance. */
void particle_ranged_ember_smoke_update(Particle *particle) {
    RangedEmberData *data;
    vu0_v4 velocity;
    vu0_v4 step;
    f32 start_speed;
    f32 max_distance;
    f32 end_speed;
    f32 travelled;
    f32 age_fraction;
    f32 fade;
    f32 speed;

    data = &particle->data.ranged_ember;
    velocity.x = data->velocity[0];
    start_speed = (f32)data->start_speed * 0.0078125f;
    velocity.w = 0.0f;
    end_speed = (f32)data->end_speed * 0.0078125f;
    max_distance = (f32)data->max_distance * 0.0078125f;
    travelled = (f32)data->travelled * 0.0078125f;
    velocity.y = data->velocity[1];
    velocity.z = data->velocity[2];
    vec_copy_unless_flag(&particle->position, &particle->position);
    age_fraction = 1.0f - (f32)particle->timer / (f32)data->total_life;
    if ((data->flags & 1) == 0) {
        particle->color = colour_lerp(0x103080, data->end_color, age_fraction) | (data->alpha << 24);
        speed = start_speed + (end_speed - start_speed) * age_fraction;
        particle->size = data->start_size + (data->end_size - data->start_size) * age_fraction;
    } else {
        fade = float_squared(age_fraction);
        speed = end_speed;
        particle->color = data->end_color | ((s32)((f32)data->alpha - (f32)data->alpha * fade) << 24);
    }
    /* Speeds and distances are bytes in units of 1/128. Flag 1: fading out; flag 2: stopped
       moving. */
    if ((data->flags & 2) == 0) {
        vec_scale(&step, &velocity, speed);
        travelled = travelled + speed;
        vec_add_ab(&particle->position, &particle->position, &step);
        if (travelled <= max_distance) {
            data->travelled = (s32)(travelled * 128.0f);
        } else {
            data->flags = data->flags | 2;
            vec_scale(&step, &velocity, max_distance - travelled);
            vec_add_ab(&particle->position, &step, &particle->position);
        }
    }
    particle->spin = particle->spin + data->spin;
    if (timer_tick_short(&particle->timer) != 0) {
        if ((data->flags & 1) == 0) {
            data->flags = data->flags | 1;
            data->total_life = 17;
            particle->timer = 17;
        } else {
            particle_free(particle);
        }
    }
}
/* localdecomp:end func_L01_00472758 */
