#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/variants/levels/shared/particles/particle_update_fire_smoke.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/shared_particles_records.h"
#include "structs/spline.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/particles_types.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L01_00472C98 */
#include "vu0.h"


/* Update of particle type 0x6C: moves it by its acceleration direction and its eased velocity,
   spins it and blends color and size. In mode 0 it goes from color 0x103080 to its own color;
   when that life ends it runs 17 more frames in mode 1, fading out, and is then freed. */
void particle_update_fire_smoke(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 float_squared(f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    vu0_v4 movement, acceleration, velocity, impulse;
    FireSmokeData *data = &particle->data.fire_smoke;
    s32 velocity_data = (s32)particle + 0x30;
    s32 rgb, alpha, mode, spin_rate;
    f32 accel_start, accel_end, size_start_scale, size_end_scale, size_start, size_end, speed, age_fraction, accel_length;
    acceleration.w = 0.0f;
    acceleration.x = particle->data.fire_smoke.drift[0];
    acceleration.y = data->drift[1];
    acceleration.z = data->drift[2];
    velocity.x = *(f32 *)&((ParticleUpdateFireSmokeVelocityDataView *)velocity_data)->unk_00;
    velocity.y = ((struct ParticleUpdateFireSmokeVelocityData *)velocity_data)->unk_04;
    velocity.z = ((struct ParticleUpdateFireSmokeVelocityData *)velocity_data)->unk_08;
    velocity.w = 0.0f;
    size_start_scale = (f32)data->start_size * 0.0078125f;
    size_end_scale = (f32)data->end_size * 0.0078125f;
    accel_start = (f32)data->start_speed * 0.0078125f;
    accel_end = (f32)data->end_speed * 0.0078125f;
    rgb = data->gray_and_alpha & 15;
    rgb = rgb | ((rgb << 16) | (rgb << 8));
    alpha = (data->gray_and_alpha >> 4) | 0x70;
    spin_rate = data->state_and_spin >> 4;
    mode = data->state_and_spin & 15;
    speed = (f32)data->drift_scale * 0.0078125f;
    size_start = size_start_scale * 210000.0f;
    size_end = size_end_scale * 210000.0f;

    vec_copy_unless_flag(&particle->position, &particle->position);
    age_fraction = 1.0f - (f32)particle->timer / (f32)data->total_life;
    if (mode == 0) {
        particle->color = colour_lerp(0x103080, rgb, age_fraction) | (alpha << 24);
        particle->size = size_start + (size_end - size_start) * age_fraction;
        accel_length = accel_start + (accel_end - accel_start) * age_fraction;
        vec_scale(&movement, &velocity, speed * float_squared(age_fraction));
    } else {
        f32 fade = float_squared(age_fraction);
        accel_length = accel_end;
        particle->color = rgb | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
        vec_scale(&movement, &velocity, speed);
    }
    vec_set_length(&impulse, &acceleration, accel_length);
    vec_add_ba(&particle->position, &particle->position, &impulse);
    vec_add_ab(&particle->position, &movement, &particle->position);
    particle->spin += spin_rate;
    if (timer_tick_short(&particle->timer)) {
        if (mode == 0) {
            data->total_life = 17;
            data->state_and_spin |= 1;
            particle->timer = 17;
        } else particle_free(particle);
    }
}
/* localdecomp:end func_L01_00472C98 */

/* localdecomp:start func_L01_00472F58 */

extern struct WeaponRow weapon_table_l01[];
extern u8 lava_gun_weapon_row[];
extern u8 *darkening_smoke_textures[];
/* a later block of the file declares it u8; the casts here read the full word */
extern u8 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern Particle *particle_alloc_00472F58(s32 type);

/*
 * A type 0x6D particle, the Lava Gun stream's smoke: it starts orange (blue-shifted at V5) and
 * darkens, its size scale x 2.5.
 */
Particle *particle_spawn_darkening_smoke(vu0_v4 *position, vu0_v4 *velocity, f32 scale, s32 render) {
    Particle *particle = particle_alloc_00472F58(0x6D);
    DarkeningSmokeData *data;

    if (particle != 0) {
        data = &particle->data.darkening_smoke;
        particle->position = *position;
        particle->blend = render;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->spin = rand_below(0xFF);
        particle->timer = (rand_int(5, 0x32) * 5 + 2) / 6;
        data->velocity = *velocity;
        particle->size = scale * 210000.0f * 2.5f;
        if ((weapon_table_l01 + lava_gun_weapon_row[0])->level >= 4) {
            data->alpha = rand_int(0xA0, 0xC0);
            particle->texture = *darkening_smoke_textures[0];
            particle->color = colour_lerp(0x803030, 0x7F7F7F, rand_range(0.0f, 0.5f)) | (data->alpha << 24);
        } else {
            data->alpha = rand_int(0x40, 0x80);
            particle->texture = *darkening_smoke_textures[0];
            particle->color = colour_lerp(0x103080, 0, rand_range(0.0f, 0.5f)) | (data->alpha << 24);
        }
    }
    return particle;
}
/* localdecomp:end func_L01_00472F58 */

/* localdecomp:start func_L01_004730F8 */
extern struct WeaponRow weapon_table_l01_004730F8[];
/* Update of particle type 0x6D, the darkening smoke: it drifts and slows while growing, rises
   for red values under 32 and sinks otherwise, darkens towards black and loses alpha (twice as
   fast from weapon level 4). Freed at alpha 0. */
void particle_update_darkening_smoke(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void gravity_up(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern void particle_free(Particle *);
    vu0_v4 up;
    DarkeningSmokeData *data;
    vu0_v4 *position;
    s32 red;
    u32 color;
    vec_copy_unless_flag(&particle->position, &particle->position);
    data = &particle->data.darkening_smoke;
    if (((struct WeaponRow *)((lava_gun_weapon_row[0] * 0xF0) + (s32)weapon_table_l01_004730F8))->level >= 4) data->alpha -= 2;
    else data->alpha -= 1;
    if (data->alpha < 0) data->alpha = 0;
    particle->spin++;
    position = &particle->position;
    vec_add_ba(position, &data->velocity, position);
    particle->size += 1575.0f;
    vec_scale(&data->velocity, &data->velocity, 0.99f);
    gravity_up(position, &up);
    red = particle->rgba[0];
    if (red < 32) {
        vec_scale(&up, &up, 0.0015f);
        vec_add_ab(&data->velocity, &data->velocity, &up);
    } else {
        vec_scale(&up, &up, -0.00075f);
        vec_add_ab(&data->velocity, &data->velocity, &up);
    }
    color = particle->color;
    color &= 0xFFFFFF;
    color = colour_lerp(color, 0, 0.025f);
    particle->color = color | (data->alpha << 24);
    if (data->alpha == 0) particle_free(particle);
}
/* localdecomp:end func_L01_004730F8 */

/* localdecomp:start func_L01_00473268 */
extern u8 *rising_smoke_textures[];

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} ParticleUpdateFireSmokePosition;

/* Spawns a type 0x6E particle, a small gray puff that drifts along the level's up; returns it or
   0. A position w of -1 puts it 0.3 behind the object's local x axis instead. Lifetimes are in
   60 Hz frames, converted to 50 Hz. */
Particle *particle_spawn_rising_smoke(struct Moby *moby, ParticleUpdateFireSmokePosition *position, s32 blend, s32 minlife, s32 maxlife, f32 scale)
{
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void gravity_up(void *, void *);
    extern void vec_scale(void *, void *, f32);
    RisingSmokeVec vec;
    Particle *particle=particle_alloc(110);
    RisingSmokeData *data;
    s32 gray_rgb, gray;
    if (particle != 0) {
        particle->blend=blend;
        particle->shape=0;
        particle->draw_range=68;
        data=&particle->data.rising_smoke;
        particle->spin=rand_below(255);
        particle->texture=*rising_smoke_textures[0];
        particle->timer=(rand_int(minlife,maxlife)*5+2)/6;
        data->total_life=particle->timer;
        particle->size=scale*3.0f*210000.0f;
        if (position->unk_0C==-1.0f) {
            qzero(&vec);
            vec.f[3]=1.0f;
            vec.f[0]=-0.3f;
            vec_rotate_by_matrix(&vec,&vec,&moby->matrix[0].x);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(particle->position) : "m"(vec), "m"(moby->position) : "vf1", "vf2");
        } else {
            *(vu0_q *)&particle->position=*(vu0_q *)position;
        }
        particle->position.x+=rand_range(-0.015f,0.015f);
        particle->position.y+=rand_range(-0.015f,0.015f);
        particle->position.z+=rand_range(-0.015f,0.015f);
        gravity_up(&moby->position,&vec);
        vec_scale(&data->velocity,&vec,rand_range(0.01f,0.015f));
        data->alpha=rand_int(80,200);
        gray=rand_int(96,128);
        gray_rgb=gray+(gray<<8)+(gray<<16);
        data->gray=gray_rgb;
        particle->color=gray_rgb|(data->alpha<<24);
    }
    return particle;
}
/* localdecomp:end func_L01_00473268 */

/* localdecomp:start func_L01_004734A8 */
/* Update of particle type 0x6E: fades alpha and color with the life left, spins, grows by a
   random amount, moves and slows, and is freed when its timer ends. */
void particle_update_rising_smoke(Particle *particle)
{
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 rand_range(f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    extern void carry_vector_if_platform(void *, void *);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    RisingSmokeData *data = &particle->data.rising_smoke;
    vu0_v4 *position = &particle->position;
    f32 life_fraction = (f32)particle->timer / (f32)data->total_life;
    s32 alpha = (s32)((f32)data->alpha * life_fraction);
    s32 color = colour_lerp(0, data->gray, life_fraction * 0.5f);
    particle->spin++;
    particle->size += rand_range(0.004f, 0.012f) * 210000.0f;
    __asm__("lqc2 $vf2, %1\n\tlqc2 $vf1, %0\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
        : "+m"(particle->position) : "m"(particle->data.rising_smoke.velocity) : "vf1", "vf2");
    vec_scale(&data->velocity, &data->velocity, 0.99f);
    vec_copy_unless_flag(position, position);
    carry_vector_if_platform(&data->velocity, &data->velocity);
    particle->color = color | (alpha << 24);
    if (timer_tick_short(&particle->timer))
        particle_free(particle);
}
/* localdecomp:end func_L01_004734A8 */

/* localdecomp:start func_L01_004735F0 */

extern u8 *ray_particle_textures[];
/* `particle_alloc`, under an alias: a later block declares it with its own particle type */
extern Particle *particle_alloc_004735F0(s32 type);

/*
 * A type 0x6F particle, a ray from head to tail for life frames: white at 0x64 at scale 1, else
 * blue (0x20, 0x20, 0xFF), added, half width scale x 0.013.
 */
Particle *particle_spawn_ray(vu0_v4 *head, vu0_v4 *tail, s32 life, f32 scale) {
    Particle *particle = particle_alloc_004735F0(0x6F);

    if (particle != 0) {
        if (scale != 1.0f) particle->color = 0x64FF2020;
        else particle->color = 0x64FFFFFF;
        particle->tail_color = particle->color;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        particle->texture = *ray_particle_textures[0];
        particle->data.ray.velocity = *tail;
        particle->data.ray.velocity.w = scale;
        particle->position = *head;
        particle->timer = life;
        particle->position.w = scale * 0.013f;
        particle->data.ray.drag = 1.0f;
        particle->spin = particle->timer - 12;
    }
    return particle;
}
/* localdecomp:end func_L01_004735F0 */

/* localdecomp:start func_L01_004736F0 */
extern s32 timer_tick_short(void *);
extern void particle_free(Particle *);
extern void vec_set_length(void *, void *, f32);
extern void vec_copy_unless_flag(void *, void *);

/* Update of particle type 0x6F, the ray: moves the head by its velocity and sets the other end a
   fixed length behind it, fading both colors in the last frames. Freed when the timer ends. */
void particle_update_ray(Particle *particle) {
    vu0_v4 old_head;
    vu0_v4 trail;
    vu0_v4 *velocity = &particle->data.ray.velocity;
    s32 alpha;

    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        particle->texture = *ray_particle_textures[0];
        old_head = particle->position;
        vec_add_ba(&particle->position, &particle->position, velocity);
        vec_sub_ab(&trail, &particle->position, &old_head);
        vec_set_length(&trail, &trail, velocity->w * 1.35f);
        vec_sub_ba(particle->data.ray.tail, &particle->position, &trail);
        vec_copy_unless_flag(&particle->position, &particle->position);
        vec_copy_unless_flag(particle->data.ray.tail, particle->data.ray.tail);
        if (particle->timer < particle->spin) {
            alpha = (f32)particle->timer / (f32)particle->spin * 127.0f;
            particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
            particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
        }
    }
}
/* localdecomp:end func_L01_004736F0 */

LINKER_REMNANT("asm/levels", func_L01_00473858);

/* localdecomp:start func_L01_00473860 */
/* Update of particle type 0x70: adds its velocity under gravity, spins, grows and changes alpha.
   When the timer ends it is freed and, one time in ten, leaves a ripple behind. */
void particle_update_rippling_drift(Particle *raw_particle) {
    extern s32 timer_tick_short(void *);
    /* BUG: no return here: the freed particle is still moved and drawn once more. */
    extern void particle_free(Particle *);
    extern s32 rand_below(s32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void vec_copy_unless_flag(void *, void *);
    Particle *particle = raw_particle;
    RipplingDriftData *data;
    vu0_v4 velocity;
    if (timer_tick_short(&particle->timer)) {
        particle_free(raw_particle);
        if (rand_below(10) == 1) {
            particle_spawn_ripple(&particle->position, 0.4f, 31500.001953125f, 0, -1);
        }
    } else {
        data = &particle->data.rippling_drift;
        particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha) << 24);
        velocity.x = data->velocity[0];
        velocity.y = data->velocity[1];
        velocity.z = data->velocity[2];
        velocity.w = 0.0f;
        {
            vu0_q qa, qb;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle->position));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(velocity));
            __asm__("vadd.xyz %0, %0, %1" : "+j"(qa) : "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(particle->position) : "j"(qa));
        }
        vec_copy_unless_flag(&particle->position, &particle->position);
        data->velocity[2] -= data->gravity;
        if (particle->position.w != 0.0f) {
            if (particle->position.w == 2.0f) {
                vec_copy_unless_flag(&particle->position, &particle->position);
            }
            particle->position.w = 2.0f;
        }
        particle->spin += data->spin;
        particle->size += data->growth;
    }
}
/* localdecomp:end func_L01_00473860 */

/* localdecomp:start func_L01_004739D0 */
/* Update of particle type 0x71: does nothing. */
void particle_update_empty_71(void) {

}
/* localdecomp:end func_L01_004739D0 */

/* localdecomp:start func_L01_004739D8 */
extern u8 *particle_spark_textures[];
extern Particle *particle_alloc(s32);
/* Spawns a type 0x72 particle at pos with a velocity, a start and end color, a life in frames, a
   landing mode (what happens where it hits) and a size. */
void particle_spawn_cold_splash(vu0_v4 *pos, vu0_v4 *velocity, s32 start_color, s32 end_color, s16 life, u8 landing_mode, f32 size) {
    Particle *particle;
    LandingSparkData *data;
    particle = particle_alloc(114);
    if (particle != 0) {
        particle->position = *pos;
        particle->draw_range = 68;
        particle->blend = 72;
        particle->size = size;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *particle_spark_textures[0];
        data = &particle->data.landing_spark;
        particle->timer = life;
        data->total_life = life;
        particle->color = start_color;
        data->start_color = start_color;
        data->end_color = end_color;
        data->landing_mode = landing_mode;
        particle->spin = rand_int(0, 255);
        data->velocity = *velocity;
    }
}
/* localdecomp:end func_L01_004739D8 */

/* localdecomp:start func_L01_00473AC8 */
extern u8 *hero_moby[];
extern vu0_q coll_hit_point_l01[];
extern s32 level_custom_gravity;
extern vu0_v4 hero_gravity_down_00473AC8;
/* Update of particle type 0x72: falls (or follows the level's gravity) while blending its color.
   Where its path hits something it stops, grows to twice the size, brightens its color to full
   intensity and, by landing mode, makes a ripple or five smoke puffs. Freed when its life or
   size runs out or it leaves the world. */
void particle_update_landing_spark(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 coll_line(void *, void *, s32, u8 *, s32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    extern void particle_spawn_ripple(void *, f32, f32, s32, s32);
    extern void vec_scale(void *, void *, f32);
    extern Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern void gravity_direction(void *, void *, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    vu0_v4 next_position, spawn_position, puff_velocity;
    LandingSparkData *data;
    Particle *bytes = particle;
    s32 hit;

    if (particle == 0) return;
    data = &particle->data.landing_spark;
    vec_copy_unless_flag(&particle->position, &particle->position);
    particle->size += -120.00001f;
    vec_add_ba(&next_position, &particle->position, &data->velocity);
    hit = coll_line(&particle->position, &next_position, 2, hero_moby[0], 0) != 0;
    particle->color = colour_lerp(data->start_color, data->end_color, 1.0f - (f32)particle->timer / (f32)data->total_life);
    if (data->velocity.x != 0.0f || data->velocity.y != 0.0f || data->velocity.z != 0.0f) {
        if (hit) {
            u8 r, g, b;
            u32 alpha;
            u8 max_channel;
            f32 scale;
            s32 color;
            *(vu0_q *)&particle->position = coll_hit_point_l01[0];
            qzero(&data->velocity);
            color = particle->color;
            particle->size += particle->size;
            g = color >> 8;
            alpha = (u32)color >> 24;
            b = color >> 16;
            r = bytes->rgba[0];
            if (g < r) {
                max_channel = b < r ? r : b;
            } else {
                max_channel = b < g ? g : b;
            }
            scale = 255.0f / (f32)max_channel;
            data->start_color = (alpha << 24) | ((s32)((f32)b * scale) << 16) | ((s32)((f32)g * scale) << 8) |
                     (s32)((f32)r * scale);
            data->total_life = particle->timer;
            switch (data->landing_mode) {
            case 0: break;
            case 1: {
                vu0_v4 *pos = &spawn_position;
                f32 size;
                spawn_position.x = particle->position.x;
                spawn_position.y = particle->position.y;
                spawn_position.z = particle->position.z + 0.01f;
                size = rand_range(0.01f, 0.15f);
                particle_spawn_ripple(pos, size, 5250.0f, 0, ((rand_below(6) + 20) << 24) | 0xFF8040);
                break;
            }
            case 2: {
                vu0_v4 *pos = &spawn_position;
                vu0_v4 *vel = &puff_velocity;
                s32 i, spin;
                Particle *created;
                f32 speed, size;
                spawn_position.x = particle->position.x;
                spawn_position.y = particle->position.y;
                spawn_position.z = particle->position.z + 0.02f;
                for (i = 0; i < 5; i++) {
                    speed = rand_range(0.1f, 0.2f) * 0.020000001f;
                    vec_scale(vel, &hero_gravity_down_00473AC8, -speed);
                    spin = (s32)rand_range_signed(1.0f, 2.0f);
                    size = rand_range(0.15f, 0.25f) * 210000.0f;
                    created = particle_spawn_smoke(pos, 0.0f, 1.0f, 1.01f, size, spin, vel, 0x7F202020, 0);
                    if (created) {
                        SmokeData *extra = &created->data.smoke;
                        created->blend = 0x44;
                        created->timer = 75;
                        created->draw_range = 0x44;
                        extra->drift.w = 4.0f;
                        extra->state = 3;
                        extra->alpha = 48;
                        extra->fade_frames = created->timer;
                    }
                }
                break;
            }
            }
        } else {
            particle->position = next_position;
            if (level_custom_gravity) {
                f32 accel;
                gravity_direction(&particle->position, &spawn_position, 0);
                accel = data->velocity.w;
                if (accel != 0.0f) {
                    vec_scale(&spawn_position, &spawn_position, -accel);
                    vec_add_ab(&data->velocity, &data->velocity, &spawn_position);
                } else {
                    vec_scale(&spawn_position, &spawn_position, 0.009072f);
                    vec_add_ab(&data->velocity, &data->velocity, &spawn_position);
                }
            } else {
                f32 accel = data->velocity.w;
                if (accel != 0.0f) {
                    data->velocity.z += accel;
                } else {
                    data->velocity.z += -0.009072f;
                }
            }
        }
    }
    if (timer_tick_short(&particle->timer) || particle->size < 0.0f || next_position.x < 0.01f || next_position.y < 0.01f || next_position.z < 0.01f) {
        particle_free(bytes);
    } else {
        particle->spin--;
    }
}
/* localdecomp:end func_L01_00473AC8 */

LINKER_REMNANT("asm/levels", func_L01_00474068);

/* localdecomp:start func_L01_00474070 */
/* Empty routine; particle_types_init installs the label at this address for type 0x73. */
void particle_update_empty_73(void) {
}
/* localdecomp:end func_L01_00474070 */

/* localdecomp:start func_L01_00474078 */
extern u8 *moving_ray_textures[];
/* Spawns a type 0x74 particle, a ray that moves along its velocity: it has a half width, a tail
   drawn `length` behind the head along the velocity, two colors and a fade time in frames.
   Returns it or 0. */
Particle *particle_spawn_moving_ray(u8 *position, u8 *velocity, f32 width, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, s32 texture, f32 tail_width, f32 length, f32 start_width_factor)
{
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 offset;
    Particle *particle = particle_alloc(116);
    MovingRayMotion *data;
    if (particle != 0) {
        particle->color=rgba;
        particle->tail_color=end_rgba;
        particle->draw_range=34;
        particle->blend=72;
        particle->shape=3;
        particle->texture=moving_ray_textures[0][texture];
        data=&particle->data.moving_ray.motion;
        particle->data.moving_ray.motion.velocity[0]=vec_length(velocity);
        *(vu0_q *)&particle->position=*(vu0_q *)position;
        vec_set_length(&offset,velocity,length);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->data.moving_ray.tail) : "m"(*(vu0_v4 *)position), "m"(offset) : "vf1", "vf2");
        particle->timer=life;
        particle->data.moving_ray.tail.w=tail_width;
        particle->spin=fade_frames;
        particle->position.w=width;
        data->velocity[1]=width;
        data->velocity[2]=start_width_factor;
        data->fade_frames=particle->timer;
    }
    return particle;
}
/* localdecomp:end func_L01_00474078 */

/* localdecomp:start func_L01_004741B8 */
/* Update of particle type 0x74: moves both ends by its speed, scales the head width over its
   life from the start width factor towards the base width, and fades both colors in the last
   frames. Freed when the timer ends. */
void particle_update_moving_ray(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    vu0_v4 step;
    MovingRayMotion *data = &particle->data.moving_ray.motion;
    f32 frames_left;
    s32 alpha;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    vec_sub_ba(&step, &particle->position, &particle->data.moving_ray.tail);
    step.w = 0.0f;
    vec_set_length(&step, &step, data->velocity[0]);
    vec_add_ba(&particle->position, &particle->position, &step);
    vec_add_ba(&particle->data.moving_ray.tail, &particle->data.moving_ray.tail, &step);
    vec_copy_unless_flag(&particle->position, &particle->position);
    vec_copy_unless_flag(&particle->data.moving_ray.tail, &particle->data.moving_ray.tail);
    frames_left = (f32)particle->timer;
    particle->position.w = data->velocity[1] * ((data->velocity[2] - 1.0f) * (frames_left / (f32)data->fade_frames) + 1.0f);
    if (particle->timer < particle->spin) {
        alpha = (s32)(frames_left / (f32)particle->spin * 127.0f);
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004741B8 */

LINKER_REMNANT("asm/levels", func_L01_00474320);

/* localdecomp:start func_L01_00474328 */
typedef struct CustomParticleHandler CustomParticleHandler;
typedef struct {
    s32 pad;
    CustomParticleHandler *ops;
} CustomParticleData;
struct CustomParticleHandler {
    s32 pad[5];
    void (*fn)(u8 *a0, CustomParticleData *s);
};

extern s32 timer_tick_short(void *p);
extern void particle_free(Particle *a0);

/*
 * Update of particle types that carry their own routine (type 0x75): frees the particle when its
 * timer ends, otherwise calls that routine with the particle and its data.
 */
void particle_update_custom(Particle *particle)
{
    CustomData *data = &particle->data.custom;

    if (data != 0) {
        if (timer_tick_short(&particle->timer)) {
            particle_free(particle);
        } else if (data->routine != 0) {
            data->routine->update(particle, data);
        }
    }
}
/* localdecomp:end func_L01_00474328 */

/* localdecomp:start func_L01_00474390 */
extern u8 *slowing_ray_textures[];
/* Spawns a type 0x76 particle, the same ray as particle_spawn_moving_ray with its own texture
   list and an update that slows it at the end. Returns it or 0. */
Particle *particle_spawn_slowing_ray(u8 *position, u8 *velocity, f32 width, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, s32 texture, f32 tail_width, f32 length, f32 start_width_factor)
{
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 offset;
    Particle *particle = particle_alloc(118);
    MovingRayMotion *data;
    if (particle != 0) {
        particle->color=rgba;
        particle->tail_color=end_rgba;
        particle->draw_range=34;
        particle->blend=72;
        particle->shape=3;
        particle->texture=slowing_ray_textures[0][texture];
        data=&particle->data.moving_ray.motion;
        particle->data.moving_ray.motion.velocity[0]=vec_length(velocity);
        *(vu0_q *)&particle->position=*(vu0_q *)position;
        vec_set_length(&offset,velocity,length);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->data.moving_ray.tail) : "m"(*(vu0_v4 *)position), "m"(offset) : "vf1", "vf2");
        particle->timer=life;
        particle->data.moving_ray.tail.w=tail_width;
        particle->spin=fade_frames;
        particle->position.w=width;
        data->velocity[1]=width;
        data->velocity[2]=start_width_factor;
        data->fade_frames=particle->timer;
    }
    return particle;
}
/* localdecomp:end func_L01_00474390 */

/* localdecomp:start func_L01_004744D0 */
/* Update of particle type 0x76: like the moving ray, but its speed drops by 0.1 a frame in the
   last 10 frames. */
void particle_update_slowing_ray(Particle *particle)
{
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec_copy_unless_flag(void *,void *);
    vu0_v4 step;
    MovingRayMotion *data=&particle->data.moving_ray.motion;
    u8 *tail,*head;
    f32 life_fraction;
    s32 alpha;
    if (timer_tick_short(&particle->timer)) {particle_free(particle);return;}
    if (particle->timer<10) particle->data.moving_ray.motion.velocity[0]-=0.1f;
    vec_sub_ba(&step, &particle->position, &particle->data.moving_ray.tail);
    step.w=0;
    vec_set_length(&step,&step,particle->data.moving_ray.motion.velocity[0]);
    head=&particle->position;
    vec_add_ba(head, head, &step);
    vec_set_length(&step,&step,particle->data.moving_ray.motion.velocity[0]);
    tail=&particle->data.moving_ray.tail;
    vec_add_ba(tail, tail, &step);
    vec_copy_unless_flag(head,head);
    vec_copy_unless_flag(tail,tail);
    life_fraction=(f32)particle->timer/(f32)data->fade_frames;
    particle->position.w=data->velocity[1]*(1.0f+(data->velocity[2]-1.0f)*life_fraction);
    if (particle->timer<particle->spin) {
        alpha=(s32)(((f32)particle->timer/(f32)particle->spin)*127.0f)<<24;
        particle->color=alpha|(particle->color&0xFFFFFF);
        particle->tail_color=alpha|(particle->tail_color&0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004744D0 */

/* localdecomp:start func_L01_00474680 */
extern f32 vec_length(void *);
extern u8 *glow_particle_textures[];
/* Spawns a type 0x77 streak particle with a head at position, a tail a length behind along the
   velocity, head and tail widths, two colors, a life and fade time in frames and a texture
   entry. Returns it or 0. */
Particle *particle_spawn_streak(vu0_v4 *position, vu0_v4 *velocity, s32 life, s32 rgba, s32 end_rgba, s32 fade_frames, f32 width, f32 tail_width, f32 length, f32 end_width_factor, s32 texture) {
    vu0_v4 offset;
    Particle *particle = particle_alloc(0x77);
    MovingRayMotion *data;
    if (particle != 0) {
        particle->color = rgba;
        particle->tail_color = end_rgba;
        particle->draw_range = 0x22;
        particle->blend = 0x48;
        particle->shape = 3;
        particle->texture = glow_particle_textures[0][texture];
        data = &particle->data.moving_ray.motion;
        particle->data.moving_ray.motion.velocity[0] = vec_length(velocity);
        particle->position = *position;
        vec_set_length(&offset, velocity, length);
        vec_sub_ab(&particle->data.moving_ray.tail, position, &offset);
        particle->data.moving_ray.tail.w = tail_width;
        particle->spin = fade_frames;
        particle->position.w = width;
        particle->timer = life;
        data->fade_frames = life;
        data->velocity[1] = width;
        data->velocity[2] = end_width_factor;
    }
    return particle;
}
/* localdecomp:end func_L01_00474680 */

/* localdecomp:start func_L01_004747C0 */
extern f32 streak_tail_speed_scale;
__asm__(".extern D_L01_001D7F88, 4");
/* Update of particle type 0x77, the streak: blends its width towards the end width factor over
   its life, moves the head by the speed (which drops 0.014 a frame) and the tail by a scaled
   share of it, and fades in the last frames. */
void particle_update_streak(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_copy_unless_flag(void *, void *);
    vu0_v4 step;
    MovingRayMotion *data = &particle->data.moving_ray.motion;
    vu0_v4 *head;
    vu0_v4 *tail;
    f32 life_fraction, width_factor;
    s32 alpha;
    if (timer_tick_short(&particle->timer)) { particle_free(particle); return; }
    life_fraction = (f32)particle->timer / (f32)data->fade_frames;
    width_factor = data->velocity[2] + (1.0f - data->velocity[2]) * life_fraction;
    head = &particle->position;
    particle->position.w = data->velocity[1] * width_factor;
    data->velocity[0] -= 0.014f;
    tail = &particle->data.moving_ray.tail;
    vec_sub_ba(&step, head, tail);
    step.w = 0;
    vec_set_length(&step, &step, data->velocity[0]);
    vec_add_ba(head, head, &step);
    vec_set_length(&step, &step, data->velocity[0] * streak_tail_speed_scale);
    vec_add_ba(tail, tail, &step);
    vec_copy_unless_flag(head, head);
    vec_copy_unless_flag(tail, tail);
    if (particle->timer < particle->spin) {
        alpha = (s32)((f32)particle->timer / (f32)particle->spin * 127.0f);
        particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
        particle->tail_color = (alpha << 24) | (particle->tail_color & 0xFFFFFF);
    }
}
/* localdecomp:end func_L01_004747C0 */

/* localdecomp:start func_L01_00474968 */
/*
 * Update of particle types that carry their own routine (type 0x78): frees the particle when its
 * timer ends, otherwise calls that routine with the particle and its data.
 */
void particle_update_custom_extended(Particle *particle) {
    CustomStreakState *data = &particle->data.custom_streak.state;
    if (data != 0) {
        if (timer_tick_short(&particle->timer) != 0) {
            particle_free(particle);
        } else {
            (data->routine->update)(particle, data);
        }
    }
}
/* localdecomp:end func_L01_00474968 */

/* localdecomp:start func_L01_004749C8 */
extern u8 *fluttering_scrap_textures[];
/* Spawns a type 0x79 particle, a small fluttering scrap at pos with velocity vel that lasts life
   frames (60 Hz), with random size, gravity and spin. Returns it or 0. */
Particle *particle_spawn_fluttering_scrap(vu0_v4 *position, vu0_v4 *velocity, s32 life)
{
    extern Particle *particle_alloc(s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    extern u8 rand_int(s32, s32);
    extern f32 rand_angle(void);
    Particle *particle = particle_alloc(121);
    SwayingData *data;
    if (particle != 0) {
        particle->draw_range = 66;
        particle->blend = rand_below(4) ? 72 : 68;
        particle->shape = 0;
        data = &particle->data.swaying;
        particle->texture = *fluttering_scrap_textures[0];
        particle->size = rand_range(0.05f, 0.15f) * 210000.0f;
        particle->spin = rand_below(255);
        particle->timer = (life * 5 + 2) / 6;
        particle->position = *position;
        data->velocity = *velocity;
        data->velocity.w = rand_range(0.6f, 2.6f) * 0.00040000002f;
        data->double_size = particle->size * 2.0f;
        data->spin = rand_int(0, 3);
        data->fade_frames = ((life / 2) * 5 + 2) / 6;
        data->sway_phase = rand_angle();
    }
    return particle;
}
/* localdecomp:end func_L01_004749C8 */

/* localdecomp:start func_L01_00474B48 */
extern u8 hero_position[];
extern s32 frame_counter;
extern f32 game_camera_00474B48[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x170];
    /* 0x170 */ f32 unk_170;
} ParticleUpdateFireSmokeHeroBlock;


/* Update of particle type 0x79: drifts with drag and gravity, is pushed aside when the moving
   hero is within 1.05 units, and every tenth frame gets a small push along a wandering
   direction. Fades out in the second half of its life. */
void particle_update_fluttering_scrap(Particle *particle)
{
    extern void vec_copy_unless_flag(void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern f32 vec_distance_00474B48(void *,void *);
    extern f32 rand_range(f32,f32);
    extern void vec_set_length(void *,void *,f32);
    extern f32 angle_add(f32,f32);
    extern f32 fast_sin(f32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    vu0_v4 push,hero_pos;
    SwayingData *data=&particle->data.swaying;
    vu0_v4 *position=&particle->position;
    ParticleUpdateFireSmokeHeroBlock *hero_block;
    vec_copy_unless_flag(position,position);
    vec_scale(&data->velocity,&data->velocity,0.9f);
    data->velocity.z-=data->velocity.w;
    vec_add_ba(position, position, &data->velocity);
    vec_copy_unless_flag(position,position);
    if(vec_distance_00474B48(position,hero_position)<1.05f) {
        hero_block=hero_position-0x80;
        if(hero_block->unk_170!=0.0f) {
            *(vu0_q *)&hero_pos=*(vu0_q *)hero_position;
            vec_sub_ab((&push), position, (&hero_pos));
            vec_set_length(&push,&push,hero_block->unk_170*0.2f+rand_range(0.1f,2.0f)*0.020000001f*0.15f);
            particle->spin+=(s32)((f32)data->spin*hero_block->unk_170*0.5f);
            vec_add_ba(position, position, (&push));
        }
    }
    /* Every tenth frame the wander angle advances by one radian. */
    if(frame_counter%10==0) {
        data->sway_phase=angle_add(data->sway_phase,1.0f);
        { f32 strength=fast_sin(data->sway_phase)*0.0075f;
        vec_set_length(&push,game_camera_00474B48,strength); }
        vec_add_ab(&data->velocity, &data->velocity, (&push));
    }
    if(particle->timer<data->fade_frames)
        particle->color=((s32)((f32)particle->timer/(f32)data->fade_frames*128.0f)<<24)|0x204040;
    else particle->color=0x4f204040;
    particle->spin+=data->spin;
    if(timer_tick_short(&particle->timer)) particle_free(particle);
}
/* localdecomp:end func_L01_00474B48 */

LINKER_REMNANT("asm/levels", func_L01_00474DD8);

/* localdecomp:start func_L01_00474DE0 */
/* Update of particle type 0x7A, stuck to a moby: it follows a joint (offset along one of its
   axes) or one of the moby class's points, blends its size over its life and fades at the end.
   Freed with its timer or when the moby is gone. */
void particle_update_attached(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern void moby_joint_matrix(void *,s32,void *);
    extern void moby_point_position(void *,s32,void *);
    extern void vec_set_length(void *,void *,f32);
    vu0_v4 matrix[4],offset;
    AttachedData *data=&particle->data.attached;
    struct Moby *moby;
    f32 life_fraction,end_size;
    s32 life,fade_frames;
    if(timer_tick_short(&particle->timer) || !(moby=data->moby) || moby->state==254 || moby->state==253) {
        particle_free(particle);
        return;
    }
    if(data->offset!=0.0f) {
        moby_joint_matrix(moby,data->joint,matrix);
        vec_set_length(&offset,&matrix[data->axis],data->offset);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(particle->position) : "m"(matrix[3]), "m"(offset) : "vf1", "vf2");
    } else {
        moby_point_position(moby,data->joint,&particle->position);
    }
    life=particle->timer;
    life_fraction=(f32)life/(f32)data->total_life;
    end_size=data->end_size;
    particle->size=end_size+(data->start_size-end_size)*life_fraction;
    fade_frames=data->fade_frames;
    if(life<fade_frames) {
        particle->color=(particle->color&0xFFFFFF)|((s32)((f32)data->alpha*(f32)life/(f32)fade_frames)<<24);
    }
}
/* localdecomp:end func_L01_00474DE0 */

/* localdecomp:start func_L01_00474F38 */

__asm__(".extern D_L01_001D7FA0, 4");
extern s32 phased_spin_start_rate;
__asm__(".extern D_L01_001D7FA4, 4");
extern s32 phased_spin_mid_rate;
__asm__(".extern D_L01_001D7F94, 4");
extern s32 phased_spin_mid_color;
__asm__(".extern D_L01_001D7F90, 4");
extern s32 phased_spin_start_color;
__asm__(".extern D_L01_001D7F98, 4");
extern s32 phased_spin_end_color;
__asm__(".extern D_L01_001D7F9C, 4");
extern f32 phased_spin_start_size;
/* Update of particle type 0x7B, a three-phase particle: it first moves and spins steadily, then
   slows while its size and color blend, then spins down and blends again, and is freed. Bit 8 of
   its address picks the spin direction. */
void particle_update_phased_spin(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void vec_scale(void *, void *, f32);
    extern s32 lerp_int(s32, s32, f32);
    extern f32 lerp(f32, f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern void particle_free(Particle *);
    PhasedSpinData *data = &particle->data.phased_spin;
    vu0_v4 step;
    f32 phase_left;

    if (timer_tick_short(&data->timer)) {
        s32 next_phase = (s32)++data->phase + 1;
        s32 duration;
        if (next_phase == 0) duration = data->spins[0];
        else if (next_phase == 1) duration = data->spins[1];
        else duration = data->spins[2];
        data->timer = duration;
        data->phase_frames = duration;
    }
    if (data->phase == 0) {
        s32 spin;
        s32 result;
        vec_add_ba(&particle->position, &particle->position, &data->velocity);
        spin = particle->spin;
        if (!(((s32)particle >> 8) & 1)) result = spin - phased_spin_start_rate;
        else result = spin + phased_spin_start_rate;
        particle->spin = result;
    } else if (data->phase == 1) {
        s32 n;
        s32 spin;
        phase_left = (f32)data->timer;
        phase_left /= (f32)data->phase_frames;
        vec_scale(&step, &data->velocity, phase_left);
        n = lerp_int(phased_spin_mid_rate, phased_spin_start_rate, phase_left);
        vec_add_ba(&particle->position, &particle->position, &step);
        spin = particle->spin + n;
        if (!(((s32)particle >> 8) & 1)) spin = particle->spin - n;
        particle->spin = spin;
        particle->size = lerp(data->scale, phased_spin_start_size, phase_left);
        particle->color = colour_lerp(phased_spin_mid_color, phased_spin_start_color, phase_left);
    } else if (data->phase == 2) {
        s32 n;
        s32 spin;
        phase_left = (f32)data->timer;
        phase_left /= (f32)data->phase_frames;
        n = lerp_int(0, phased_spin_mid_rate, phase_left);
        spin = particle->spin + n;
        if (!(((s32)particle >> 8) & 1)) spin = particle->spin - n;
        particle->spin = spin;
        particle->size = lerp(data->scale * 0.5f, data->scale, phase_left);
        particle->color = colour_lerp(phased_spin_end_color, phased_spin_mid_color, phase_left);
    } else {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00474F38 */

/* localdecomp:start func_L01_00475128 */
extern u8 *D_L01_00221288_00475128[];
/* Spawns a type 0x7C flame-like particle owned by a moby, with velocity, color, life, a chance
   of dropping child particles, a damage amount, a floor height and start and end sizes. Returns
   it or 0. */
Particle *particle_spawn_damaging_flame(s32 owner, vu0_v4 *position, vu0_v4 *velocity,
                                s32 rgba, s32 life, u8 child_chance, u8 damage, u8 texture,
                                f32 floor_z, f32 start_size, f32 end_size)
{
    extern Particle *particle_alloc(s32);
    extern s32 rand_below(s32);
    Particle *particle;
    DamagingFlameData *data;
    particle = particle_alloc(0x7C);
    if (particle) {
        particle->shape=0;
        particle->draw_range=0x44;
        particle->blend=0x48;
        particle->spin=rand_below(0x100);
        particle->size=start_size;
        particle->texture=D_L01_00221288_00475128[0][texture];
        particle->color=rgba;
        particle->timer=life;
        particle->position = *position;
        particle->position.w=1.0f/(f32)life;
        data=&particle->data.damaging_flame;
        data->owner=owner;
        data->velocity = *velocity;
        /* The store order is a scheduling lever: gcc issues the last store of the
         * run to one base first and the rest in source order, so writing these
         * backwards of retail is what reproduces retail's at 0x00475210. */
        data->velocity.w=floor_z;
        data->start_size=start_size;
        data->end_size=end_size;
        data->alpha=rgba>>24;
        data->child_chance=child_chance;
        data->damages=damage;
    }
    return particle;
}
/* localdecomp:end func_L01_00475128 */

/* localdecomp:start func_L01_00475278 */
extern u8 D_L01_001D7FC0_00475278;
extern s32 D_L01_001D7FBC_00475278;
extern s32 D_L01_001D7FB4_00475278;
extern s32 D_L01_001D7FB8_00475278;
extern f32 D_L01_001D7FAC_00475278;
extern f32 D_L01_001D7FB0_00475278;
extern f32 D_L01_001D7FA8_00475278;
#include "structs/hero.h"
extern struct Hero hero;

extern u8 *ball_touched_mobys[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7FB4_00475278, 4");
__asm__(".extern D_L01_001D7FB8_00475278, 4");
__asm__(".extern D_L01_001D7FAC_00475278, 4");
__asm__(".extern D_L01_001D7FB0_00475278, 4");
__asm__(".extern D_L01_001D7FA8_00475278, 4");
/* Update of particle type 0x7C: blends size and alpha over its life, moves (staying above its
   floor height while falling) and now and then drops a child particle. While still fairly opaque
   it damages the hero on contact and then sets the owner moby's triggered flag. */
void particle_update_damaging_flame(Particle *particle) {
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 rand_below(s32);
    extern u8 rand_int(s32,s32);
    extern f32 rand_range(f32,f32);
    extern f32 fast_atan2(f32,f32);
    extern f32 angle_add(f32,f32);
    extern f32 vec_length_xy(void *);
    extern void vec_jitter(void *,f32);
    extern void dir_from_angles(void *,f32,f32,f32);
    extern u8 *particle_spawn_damaging_flame_00475278(s32,void *,void *,s32,f32,s32,s32,s32,s32,f32,f32);
    extern s32 ball_damage(void *,s32,s32,s32,f32);
    extern void damage_queue_add(void *,s32,s32,void *,void *,f32);
    extern void moby_set_triggered(s32,s32);
    DamagingFlameData *data;
    f32 life_fraction, radius, inverse_life, min_z, speed, heading, yaw, pitch, range;
    u32 alpha;
    s32 hit_count;
    u8 **hit_list, *child;
    vu0_v4 child_position, child_velocity;
    if (timer_tick_short(&particle->timer)) {particle_free(particle);return;}
    data=&particle->data.damaging_flame;
    particle->spin+=D_L01_001D7FC0_00475278;
    inverse_life=particle->position.w;
    life_fraction=(f32)particle->timer*inverse_life;
    alpha=(u8)(s32)((f32)data->alpha*life_fraction);
    particle->color=(particle->color&0xFFFFFF)|(alpha<<24);
    particle->size=data->end_size+(data->start_size-data->end_size)*life_fraction;
    radius=particle->size/500000.0f;
    if (0.0f < data->velocity.w && data->velocity.z<0.0f) {
        f32 delta;
        min_z=data->velocity.w+radius;
        delta=min_z-particle->position.z;
        if (data->velocity.z*5.0f<delta)
            data->velocity.z=delta/5.0f;
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(particle->position) : "m"(particle->data.damaging_flame.velocity) : "vf1","vf2");
        if (particle->position.z<min_z) particle->position.z=min_z;
    } else {
        __asm__("lqc2 $vf1, %0
	lqc2 $vf2, %1
	vadd.xyz $vf1, $vf1, $vf2
	sqc2 $vf1, %0"
           : "+m"(particle->position) : "m"(data->velocity) : "vf1","vf2");
    }
    if (data->child_chance && !rand_below(data->child_chance)) {
        if (!rand_below(D_L01_001D7FBC_00475278)) {
            *(vu0_q *)&child_position=0;
            child_position.z=radius*0.20000002f;
            child=particle_spawn_damaging_flame_00475278(data->owner,&particle->position,&child_position,((s32)(life_fraction*64.0f)<<24)|0x202020,0.0f,33,0,0,1,particle->size,particle->size*0.8f);
            if(child) child[3]=68;
        } else {
            vu0_v4 *child_velocity_ptr;
            child_position = particle->position;
            vec_jitter(&child_position,radius);
            child_velocity_ptr=&child_velocity;
            speed=D_L01_001D7FAC_00475278*1.2f*radius;
            heading=fast_atan2(data->velocity.x,data->velocity.y);
            yaw=angle_add(heading,rand_range(-(D_L01_001D7FB0_00475278*0.017453292f),D_L01_001D7FB0_00475278*0.017453292f));
            pitch=angle_add(fast_atan2(vec_length_xy(&data->velocity),data->velocity.z),rand_range(0.0f,D_L01_001D7FB0_00475278*0.017453292f));
            dir_from_angles(child_velocity_ptr,speed,yaw,pitch);
            child=particle_spawn_damaging_flame_00475278(data->owner,&child_position,child_velocity_ptr,particle->color,0.0f,rand_int((D_L01_001D7FB4_00475278*5+2)/6,(D_L01_001D7FB8_00475278*5+2)/6),0,0,0,particle->size,particle->size*D_L01_001D7FA8_00475278);
            if(child) child[2]=particle->texture;
        }
    }
    if(data->damages && alpha>=15) {
        hit_count=ball_damage(&particle->position,1,data->owner,0,radius);
        if(hit_count>0) {
            hit_list=ball_touched_mobys;
            { s32 count=hit_count;
            do {
                if(*hit_list==(u8 *)hero.body_moby) {
                    damage_queue_add(*hit_list,data->owner,1,*hit_list+16,zero_vector,(f32)data->damages);
                    moby_set_triggered(data->owner,1);
                }
                --count; ++hit_list;
            }while(count); }
        }
    }
    particle->position.w=inverse_life;
}
/* localdecomp:end func_L01_00475278 */

/* localdecomp:start func_L01_004756D0 */
extern f32 fading_sprite_min_size;

/* Update of particle type 0x7D: blends its color over its life and changes size by a fixed step,
   and is freed when the timer ends or it gets too small. */
void particle_update_fading_sprite(Particle *particle) {
    if (timer_tick_short(&particle->timer) != 0 || particle->size < fading_sprite_min_size * 210000.0f) {
        particle_free(particle);
    } else {
        FadingSpriteData *data = &particle->data.fading_sprite;
        particle->color = colour_lerp(data->end_color, data->start_color,
                                         (f32)particle->timer * data->inverse_life);
        particle->size = particle->size + particle->data.fading_sprite.size_step;
    }
}
/* localdecomp:end func_L01_004756D0 */

/* localdecomp:start func_L01_00475770 */
extern u8 *D_L01_00221230[];
extern u8 *particle_smoke_textures[];
extern u8 *particle_sprite_textures[];
/* Spawns a type 0x7E particle, a piece of debris at pos with velocity vel, one of three
   textures, a size and a floor height; the flag says whether it makes a puff where it lands.
   Returns it or 0. */
Particle *particle_spawn_debris(vu0_v4 *position, vu0_v4 *velocity, s32 unused, u8 landing_puff, f32 size, f32 floor_z) {
    extern Particle *particle_alloc(s32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    Particle *particle = particle_alloc(126);
    DebrisData *data;
    s32 texture_pick;
    if (particle != 0) {
        particle->shape = 0;
        particle->draw_range = 0x42;
        particle->blend = 0x44;
        data = &particle->data.debris;
        texture_pick = rand_int(0,2);
        if (texture_pick == 0) particle->texture = *D_L01_00221230[0];
        else if (texture_pick == 1) particle->texture = *particle_smoke_textures[0];
        else if (texture_pick == 2) particle->texture = particle_sprite_textures[0][10];
        particle->size = size * 210000.0f;
        particle->spin = rand_below(255);
        particle->timer = (rand_int(100,120)*5+2)/6;
        data->state = 0;
        data->inverse_life = 1.0f / particle->timer;
        data->floor_z = floor_z;
        data->landing_puff = landing_puff;
        particle->position = *position;
        data->velocity = *velocity;
        data->velocity.w = rand_range(1.6f,6.0f) * 0.0004000000189989805f;
    }
    return particle;
}
/* localdecomp:end func_L01_00475770 */

/* localdecomp:start func_L01_00475910 */
#include "structs/hero.h"
extern u8 game_camera[];
/* Update of particle type 0x7E: it changes color for its first life, then falls until it reaches
   its floor height (making one sprite puff there if flagged) for 250 frames, then fades for 125
   and is freed. */
void particle_update_debris(Particle *particle) {
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    f32 puff_position[4], puff_velocity[4];
    f32 *puff_velocity_ptr;
    DebrisData *data = &particle->data.debris;
    Particle *puff;
    f32 heading, drift_angle;
    s32 life, spin;
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->state == 0) {
        particle->color = colour_lerp(0x7F232323, 0x7F373737, (f32)particle->timer * data->inverse_life);
    } else if (data->state == 1) {
        if (particle->position.z > data->floor_z) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(particle->position) : "m"(particle->data.debris.velocity) : "vf1", "vf2");
            data->velocity.z -= data->velocity.w;
        } else if (data->landing_puff) {
            heading = fast_atan2(hero.pos.x - ((struct GameCameraMp *)game_camera)->x, hero.pos.y - ((struct GameCameraMp *)game_camera)->y);
            /* BUG: the result is not used. */
            rand_range_signed(1.0f, 2.0f);
            puff_position[0] = particle->position.x + rand_range_signed(0.0f, 0.15f);
            puff_position[1] = particle->position.y + rand_range_signed(0.0f, 0.15f);
            puff_position[2] = particle->position.z + 0.1f;
            drift_angle = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
            puff_velocity[0] = fast_cos(drift_angle) * 0.040000003f;
            puff_velocity[1] = fast_sin(drift_angle) * 0.040000003f;
            puff_velocity_ptr = puff_velocity;
            puff_velocity[2] = 0.0f;
            life = (rand_int(10, 30) * 5 + 2) / 6;
            /* BUG: the limits are the wrong way round, so this is always -2. */
            spin = rand_int(-2, -4);
            puff = particle_spawn_sprite(puff_position, puff_velocity_ptr, life, 0x202020, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (puff) {
                puff->texture = particle_smoke_textures[0][0];
                puff->blend = rand_below(6) ? 72 : 68;
            }
            data->landing_puff = 0;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp(0x00232323, 0x7F232323, (f32)particle->timer * data->inverse_life);
    }
    /* BUG: each test ticks the timer again, so it runs down up to three times a frame. */
    if (timer_tick_short(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 250;
    } else if (timer_tick_short(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 125;
        data->inverse_life = 0.008f;
    } else if (timer_tick_short(&particle->timer) && data->state == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00475910 */

/* localdecomp:start func_L01_00475C60 */
extern u8 *spinning_sprite_textures[];
/* Spawns a type 0x7F spinning sprite: position, velocity, life, spin step, start and end color,
   texture entry, start and end size and gravity. Returns it or 0. */
Particle *particle_spawn_spinning_sprite(vu0_v4 *position, vu0_v4 *velocity,
    s32 life, s32 spin, s32 start_color, s32 end_color, s32 texture,
    f32 start_size, f32 end_size, f32 gravity) {
    extern Particle *particle_alloc(s32);
    extern s32 fe_func_00443948(s32);
    Particle *particle = particle_alloc(127);
    SpinningSpriteData *data;
    if (particle != 0) {
        particle->position = *position;
        particle->draw_range = 68;
        particle->blend = 72;
        particle->shape = 0;
        particle->size = start_size;
        particle->spin = fe_func_00443948(255);
        particle->texture = spinning_sprite_textures[0][texture];
        particle->timer = life;
        data = &particle->data.spinning_sprite;
        data->velocity = *velocity;
        data->velocity.w = 1.0f / (f32)(s16)life;
        data->size_step = (end_size - start_size) / life;
        data->start_color = start_color;
        data->end_color = end_color;
        data->gravity = gravity * 128.0f;
        data->spin = spin;
    }
    return particle;
}
/* localdecomp:end func_L01_00475C60 */

/* localdecomp:start func_L01_00475DC8 */
/* Update of particle type 0x7F, the spinning sprite: blends its color, moves under gravity
   (straight down, or away from the level's up where it varies), spins and grows. Freed when the
   timer ends. */
void particle_update_spinning_sprite(Particle *particle)
{
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    extern s32 colour_lerp(s32,s32,f32);
    extern void vec_copy_unless_flag(void *,void *);
    extern void gravity_up(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    SpinningSpriteData *data;
    vu0_v4 *position;
    vu0_v4 up;
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
        return;
    }
    data=&particle->data.spinning_sprite;
    position=&particle->position;
    particle->color=colour_lerp(data->end_color,data->start_color,(f32)particle->timer*data->velocity.w);
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    vec_copy_unless_flag(position,position);
    if (!level_custom_gravity) {
        data->velocity.z-=(f32)data->gravity*0.0078125f*0.00040000002f;
    } else {
        gravity_up(position,&up);
        vec_set_length(&up,&up,-((f32)data->gravity*0.0078125f*0.00040000002f));
        vec_add_ab(&particle->position, &particle->position, &up);
    }
    particle->spin+=data->spin;
    particle->size+=data->size_step;
}
/* localdecomp:end func_L01_00475DC8 */

/* localdecomp:start func_L01_00475F28 */
extern u8 *tinted_debris_textures[];
/* Spawns a type 0x80 particle, debris like type 0x7E with its own three textures: position,
   velocity, size, a floor height and whether it makes a puff where it lands. Returns it or 0. */
Particle *particle_spawn_tinted_debris(vu0_v4 *position, vu0_v4 *velocity, s32 unused, u8 landing_puff, f32 scale, f32 floor_z) {
    extern Particle *particle_alloc(s32);
    extern u8 rand_int(s32, s32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    Particle *particle = particle_alloc(128);
    DebrisData *data;
    s32 texture_pick;
    if (particle != 0) {
        particle->blend=72;
        particle->shape=0;
        particle->draw_range=66;
        data=&particle->data.debris;
        texture_pick=rand_int(0,3);
        if (texture_pick==0) particle->texture=tinted_debris_textures[0][0];
        else if (texture_pick==1) particle->texture=tinted_debris_textures[0][1];
        else if (texture_pick>=2) particle->texture=tinted_debris_textures[0][2];
        particle->size=scale*210000.0f;
        particle->spin=rand_below(255);
        particle->timer=(rand_int(100,120)*5+2)/6;
        data->state=0;
        data->inverse_life=1.0f / particle->timer;
        data->floor_z=floor_z;
        data->landing_puff=landing_puff;
        particle->position = *position;
        data->velocity = *velocity;
        data->velocity.w=rand_range(1.6f,6.0f)*0.0004000000189989805f;
    }
    return particle;
}
/* localdecomp:end func_L01_00475F28 */

/* localdecomp:start func_L01_004760C8 */
#include "structs/hero.h"
/* Update of particle type 0x80: the same as type 0x7E's waiting, falling and fading debris, with
   a blue tint in the first phase and a slightly different puff. */
void particle_update_tinted_debris(Particle *particle)
{
    extern void vec_copy_unless_flag(void *, void *);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 fast_atan2(f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern u8 rand_int(s32, s32);
    extern Particle *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern s32 timer_tick_short(void *);
    extern void particle_free(Particle *);
    vu0_v4 puff_position, puff_velocity;
    vu0_v4 *velocity_ptr;
    DebrisData *data = &particle->data.debris;
    f32 drift_angle, heading;
    s32 life, spin;
    Particle *puff;
    vec_copy_unless_flag(&particle->position, &particle->position);
    if (data->state == 0) {
        particle->color = colour_lerp(0x4FBF2323, 0x4F202020, (f32)particle->timer * data->inverse_life);
    } else if (data->state == 1) {
        if (particle->position.z > data->floor_z) {
            __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "+m"(particle->position) : "m"(particle->data.debris.velocity) : "vf1", "vf2");
            data->velocity.z -= data->velocity.w;
        } else if (data->landing_puff) {
            heading = fast_atan2(hero.pos.x - ((struct GameCameraMp *)game_camera)->x, hero.pos.y - ((struct GameCameraMp *)game_camera)->y);
            /* BUG: the result is not used. */
            rand_range_signed(1.0f, 2.0f);
            puff_position.x = particle->position.x + rand_range_signed(0.0f, 0.15f);
            puff_position.y = particle->position.y + rand_range_signed(0.0f, 0.15f);
            puff_position.z = particle->position.z + 0.1f;
            drift_angle = angle_add(heading, rand_range_signed(0.0f, -6.2831855f));
            puff_velocity.x = fast_cos(drift_angle) * 0.040000003f;
            puff_velocity.y = fast_sin(drift_angle) * 0.040000003f;
            velocity_ptr = &puff_velocity;
            puff_velocity.z = 0.0f;
            life = (rand_int(10, 30) * 5 + 2) / 6;
            /* BUG: the limits are the wrong way round, so this is always -2. */
            spin = rand_int(-2, -4);
            puff = particle_spawn_sprite(&puff_position, velocity_ptr, life, 0x303030, spin, 127, 0, 189000.0f, 84000.0f, 0.0f, 0);
            if (puff) {
                u8 texture = particle_smoke_textures[0][0];
                puff->blend = 0x48;
                puff->texture = texture;
            }
            data->landing_puff = 0;
        }
    } else if (data->state == 2) {
        particle->color = colour_lerp(0x232323, 0x7F232323, (f32)particle->timer * data->inverse_life);
    }
    /* BUG: each test ticks the timer again, so it runs down up to three times a frame. */
    if (timer_tick_short(&particle->timer) && data->state == 0) {
        data->state = 1;
        particle->timer = 250;
    } else if (timer_tick_short(&particle->timer) && data->state == 1) {
        data->state = 2;
        particle->timer = 125;
        data->inverse_life = 0.008f;
    } else if (timer_tick_short(&particle->timer) && data->state == 2) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_004760C8 */

LINKER_REMNANT("asm/levels", func_L01_00476408);

/* localdecomp:start func_L01_00476440 */
/* Steps an index by delta through a list of *count entries, wrapping around when wrap is set and
   otherwise clamping to the ends; returns the new index. */
s32 step_index(const s32 *count, s32 index, s32 delta, s32 wrap) {
    if (wrap != 0) {
        index = (index + delta + *count) % *count;
    } else {
        index += delta;
        if (delta < 0) {
            if (index < 0) index = 0;
        } else if (index > *count - 1) {
            index = *count - 1;
        }
    }
    return index;
}
/* localdecomp:end func_L01_00476440 */

/* localdecomp:start func_L01_00476498 */
/* Moves a point along a spline by a signed distance, updating the segment index and the offset
   within it and writing the point. Returns 1 when it stops at the end of a non-looping spline or
   crosses the start of a looping one. */
s32 spline_advance(struct MapPathTable *spline, vu0_v4 *out, struct RailCameraFollow *segment, f32 *offset, s32 wrap, f32 distance) {
    extern void vec_set_length(void *, void *, f32);
    s32 direction = 1;
    s32 passed_end = 0;
    s32 node;
    s32 count;
    f32 old_offset;
    s32 leaves_segment;
    s32 next_node;
    vu0_v4 delta;
    if (distance < 0.0f) {
        distance = -distance;
        direction = -1;
    }
    node = segment->node;
    while (distance != 0.0f) {
        if (node == spline->count - 1 && !wrap) break;
        leaves_segment = direction == 1 ? spline->pts[node].w < *offset + distance : *offset < distance;
        old_offset = *offset;
        node += direction;
        if (leaves_segment) {
            if (node >= spline->count || node < 0) node = (node + spline->count) % spline->count;
            if (direction == 1) {
                distance -= spline->pts[segment->node].w - old_offset;
                *offset = 0.0f;
                if (distance < *offset) distance = *offset;
            } else {
                distance -= old_offset;
                *offset = spline->pts[node].w;
            }
            if ((direction == 1 && segment->node == spline->count - 1) || (direction == -1 && segment->node == 0)) passed_end = 1;
            segment->node = node;
        } else {
            *offset = direction == 1 ? old_offset + distance : old_offset - distance;
            distance = 0.0f;
        }
        node = segment->node;
    }
    *out = ((vu0_v4 *)spline)[node + 1]; /* KEPT: points[node] swaps the operands of the add */
    if (segment->node == spline->count - 1 && !wrap) {
        if (direction == -1) {
            segment->node = 0;
            *out = spline->pts[0];
            *offset = 0.0f;
        }
        return 1;
    }
    count = spline->count;
    next_node = segment->node + 1;
    if (next_node >= count) next_node %= count;
    vec_sub_ab(&delta, &spline->pts[next_node], &spline->pts[segment->node]);
    vec_set_length(&delta, &delta, *offset);
    vec_add_ab(out, out, &delta);
    return passed_end;
}
/* localdecomp:end func_L01_00476498 */

/* localdecomp:start func_L01_004766E0 */

extern void vec_distance_xy(RisingSmokeVec *a0, RisingSmokeVec *a1);
extern void vec_distance(RisingSmokeVec *a0, RisingSmokeVec *a1);

/* Returns the distance between two points: across x and y only when their heights differ by less
   than r (and r is positive), otherwise in 3D. */
void vec_distance_flat_within_height(RisingSmokeVec *first, RisingSmokeVec *second, f32 height) {
    RisingSmokeVec a;
    RisingSmokeVec b;
    RisingSmokeVec *pa = &a;
    RisingSmokeVec *pb = &b;
    a.q = first->q;
    b.q = second->q;
    if (0.0f < height && __builtin_fabsf(pa->f[2] - pb->f[2]) < height) {
        vec_distance_xy(pa, pb);
    } else {
        vec_distance(pa, pb);
    }
}
/* localdecomp:end func_L01_004766E0 */

/* localdecomp:start func_L01_00476750 */
/* Writes to out the point of the segment a-b closest to a point, seen from above (z is 0), and
   returns the distance from the point to it across x and y. */
f32 segment_l01_closest_point_xy(RisingSmokeVec *closest, RisingSmokeVec *point, RisingSmokeVec *end_a, RisingSmokeVec *end_b) {
    extern void set_vector_length_xy(RisingSmokeVec *, RisingSmokeVec *, f32);
    extern f32 vec3_dot(RisingSmokeVec *, RisingSmokeVec *);
    extern void vec_distance_xy(RisingSmokeVec *, RisingSmokeVec *);
    RisingSmokeVec delta, normal, origin;
    RisingSmokeVec *normal_ptr = &normal;
    f32 line_offset, side_distance;
    s32 i;
    vec_sub_ba(&delta, end_a, end_b);
    origin.q = end_a->q;
    normal.f[1] = delta.f[0];
    normal.f[2] = 0;
    normal.f[0] = -delta.f[1];
    origin.f[2] = 0;
    set_vector_length_xy(normal_ptr, normal_ptr, 1.0f);
    line_offset = -vec3_dot(normal_ptr, &origin);
    side_distance = line_offset + (normal.f[0] * point->f[0] + normal.f[1] * point->f[1]);
    closest->f[0] = point->f[0] - side_distance * normal.f[0];
    closest->f[1] = point->f[1] - side_distance * normal.f[1];
    closest->f[2] = 0;
    {
    f32 *ap, *op, *bp;
    i=0; bp=end_b->f; op=closest->f; ap=end_a->f;
    do {
        if (*ap+0.001f < *op && *bp+0.001f < *op) break;
        if (*op < *ap-0.001f && *op < *bp-0.001f) break;
        i++; bp++; op++; ap++;
    } while(i<2);
    }
    if(i<2) {
        f32 dist = ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *))vec_distance_xy)(closest,end_a);
        if(dist < ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *))vec_distance_xy)(closest,end_b)) closest->q=end_a->q;
        else closest->q=end_b->q;
        closest->f[2]=0;
    }
    return ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *))vec_distance_xy)(point,closest);
}
/* localdecomp:end func_L01_00476750 */

/* localdecomp:start func_L01_00476920 */
/* Writes to out the point of the segment a-b closest to a point and returns the distance to it.
   When height is positive and both ends are within that height of the point, the closest point
   is found from above and its z interpolated. */
f32 segment_l01_closest_point(RisingSmokeVec *closest, RisingSmokeVec *point, RisingSmokeVec *end_a, RisingSmokeVec *end_b, f32 height) {
    extern void vec_distance_flat_within_height_00476920(RisingSmokeVec *, RisingSmokeVec *, f32);
    extern f32 segment_l01_closest_point_xy_00476920(RisingSmokeVec *, RisingSmokeVec *, RisingSmokeVec *, RisingSmokeVec *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern void math_lerp_vec4(RisingSmokeVec *, RisingSmokeVec *, RisingSmokeVec *, f32);
    extern f32 vec3_dot(RisingSmokeVec *, RisingSmokeVec *);
    extern void vec_distance_xy(RisingSmokeVec *, RisingSmokeVec *);
    extern f32 vec_distance_00476920(RisingSmokeVec *, RisingSmokeVec *);
    RisingSmokeVec direction, start, normal, first, second;
    f32 result, length, projection, distance;
    f32 *op, *ap, *bp;
    s32 i;
    if (height > 0.0f && fabs_asm(point->f[2] - end_a->f[2]) < height &&
        fabs_asm(point->f[2] - end_b->f[2]) < height) {
        f32 along;
        result = segment_l01_closest_point_xy_00476920(closest, point, end_a, end_b);
        along = ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *))vec_distance_xy)(end_a, closest);
        length = ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *))vec_distance_xy)(end_a, end_b);
        direction.q = end_a->q;
        start.q = end_b->q;
        math_lerp_vec4(closest, &direction, &start, along / length);
        return result;
    }
    vec_sub_ba(&direction, end_b, end_a);
    start.q = end_a->q;
    vec_set_length(&direction, &direction, 1.0f);
    normal.q = direction.q;
    projection = -vec3_dot(point, &direction);
    distance = vec3_dot(&start, &normal);
    vec_scale(closest, &direction, -(projection + distance) / vec3_dot(&direction, &normal));
    vec_add_ab(closest, closest, &start);
    i = 0; bp = end_b->f; ap = end_a->f; op = closest->f;
    do {
        if (*op > *ap && *op > *bp) break;
        if (*op < *ap && *op < *bp) break;
        i++; bp++; ap++; op++;
    } while (i < 3);
    if (i < 3) {
        f32 near = vec_distance_00476920(closest, end_a);
        if (near < vec_distance_00476920(closest, end_b)) closest->q = end_a->q;
        else closest->q = end_b->q;
    }
    first.q = point->q;
    second.q = closest->q;
    return ((f32 (*)(RisingSmokeVec *, RisingSmokeVec *, f32))vec_distance_flat_within_height_00476920)(&first, &second, 0.0f);
}
/* localdecomp:end func_L01_00476920 */

/* localdecomp:start func_L01_00476B98 */
typedef union {
    vu0_q q;
    f32 f[4];
    s32 count;
} SplineVec;

extern s32 step_index(const s32 *count, s32 index, s32 delta, s32 wrap);
extern s32 spline_advance_00476B98(SplineVec *path, SplineVec *out, s32 *idx, f32 *t, f32 step, s32 wrap);
extern f32 vec_distance_flat_within_height_00476B98(SplineVec *a, SplineVec *b, f32 r);
extern f32 segment_l01_closest_point_00476B98(SplineVec *out, SplineVec *pos, SplineVec *a, SplineVec *b, f32 r);

/* Finds the nearest point on a spline to a position: samples it every step, then checks the
   neighboring segments. Writes the point, segment index and offset; returns 0 when nothing is
   within range plus step. */
s32 spline_nearest(SplineVec *spline, SplineVec *position, SplineVec *out, s32 *out_segment, f32 *out_offset, s32 wrap, f32 range, f32 step, f32 height) {
    SplineVec sample;
    SplineVec probe;
    SplineVec a;
    SplineVec b;
    s32 segment;
    f32 offset;
    s32 first_segment;
    s32 last_segment;
    s32 best_segment;
    f32 best_offset;
    f32 best_distance;
    f32 distance;
    s32 done;

    sample.q = spline[1].q;
    probe.q = position->q;
    segment = 0;
    offset = 0.0f;
    best_segment = 0;
    best_offset = 0.0f;
    best_distance = vec_distance_flat_within_height_00476B98(&sample, &probe, height);
    if (spline->count == 0) {
        qzero(out);
        return 0;
    }
    do {
        done = spline_advance_00476B98(spline, &sample, &segment, &offset, step, wrap);
        probe.q = position->q;
        distance = vec_distance_flat_within_height_00476B98(&sample, &probe, height);
        if (distance < best_distance) {
            best_segment = segment;
            best_distance = distance;
            best_offset = offset;
        }
    } while (!done);
    if (step + range < best_distance) {
        return 0;
    }
    first_segment = best_segment;
    offset = best_offset;
    spline_advance_00476B98(spline, &sample, &first_segment, &offset, -step, wrap);
    best_distance = 1e9f;
    offset = best_offset;
    last_segment = best_segment;
    spline_advance_00476B98(spline, &sample, &last_segment, &offset, step, wrap);
    last_segment = step_index(&spline->count, last_segment, 1, wrap);
    segment = first_segment;
    while (1) {
        probe.q = spline[segment + 1].q;
        a.q = position->q;
        distance = vec_distance_flat_within_height_00476B98(&probe, &a, height);
        if (distance < best_distance) {
            best_segment = segment;
            best_distance = distance;
        }
        if (segment == last_segment) break;
        segment = (segment + 1) % spline->count;
    }
    best_distance = 1e9f;
    if (best_segment > 0 || wrap) {
        s32 prev = (best_segment - 1 + spline->count) % spline->count;
        f32 e = segment_l01_closest_point_00476B98(out, position, &spline[prev + 1], &spline[best_segment + 1], height);
        *out_segment = prev;
        probe.q = spline[prev + 1].q;
        a.q = out->q;
        *out_offset = vec_distance_flat_within_height_00476B98(&probe, &a, 0.0f);
        best_distance = e;
    }
    if (best_segment < spline->count - 1 || wrap) {
        s32 next = (best_segment + 1) % spline->count;
        distance = segment_l01_closest_point_00476B98(&probe, position, &spline[best_segment + 1], &spline[next + 1], height);
        if (distance < best_distance) {
            out->q = probe.q;
            *out_segment = best_segment;
            a.q = spline[best_segment + 1].q;
            b.q = out->q;
            *out_offset = vec_distance_flat_within_height_00476B98(&a, &b, 0.0f);
        }
    }
    return 1;
}
/* localdecomp:end func_L01_00476B98 */

/* localdecomp:start func_L01_00476F10 */
extern struct MapPathTable *map_path_table[];
/* Keeps a point at least radius away from the walls made by a level spline, seen from above, and
   writes the pushed point to out. Segments with a zero length word are ignored. Returns 1 if it
   moved. */
s32 spline_wall_push_xy(s32 spline_index, vu0_v4 *position, vu0_v4 *out, f32 radius) {
    extern void vec_set_length(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern f32 vec_length(void *);
    extern f32 vec3_dot_00476F10(void *, void *);
    vu0_v4 from_start, temp, pos, segment_dir, unit_dir, cross, closest;
    s32 moved=0;
    s32 i;
    vu0_v4 *node;
    f32 segment_length, along;
    pos=*position;
    for(i=0;i<map_path_table[spline_index]->count-1;i++) {
        node=(vu0_v4 *)map_path_table[spline_index]+i;
        if(node[1].w!=0.0f) {
            vec_sub_ab(&from_start,&pos,&node[1]);
            from_start.z=0.0f;
            vec_sub_ab(&segment_dir,&node[2],&node[1]);
            segment_dir.z=0.0f;
            vec_set_length(&unit_dir,&segment_dir,1.0f);
            vec3_cross(&cross,&from_start,&unit_dir);
            if(!(radius<fabs_asm(cross.z))) {
                segment_length=vec_length(&segment_dir);
                along=vec3_dot_00476F10(&from_start,&unit_dir);
                if(along>segment_length || along<0.0f) {
                    if(vec_length(&from_start)<radius) {
                        vec_set_length(&temp,&from_start,radius);
                        moved=1;
                        vec_add_ab(&pos,&temp,(vu0_v4 *)map_path_table[spline_index]+(i+1));
                        pos.z=position->z;
                    }
                } else {
                    vec_set_length(&closest,&unit_dir,along);
                    moved=1;
                    vec_sub_ab(&temp,&from_start,&closest);
                    vec_set_length(&temp,&temp,radius);
                    vec_add_ba(&temp,&temp,&closest);
                    vec_add_ba(&pos,&temp,(vu0_v4 *)map_path_table[spline_index]+(i+1));
                    pos.z=position->z;
                }
            }
        }
    }
    if(moved) *out=pos;
    return moved;
}
/* localdecomp:end func_L01_00476F10 */

/* localdecomp:start func_L01_00477190 */
extern vu0_v4 hero_gravity_down;

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
} ParticleUpdateFireSmokeSpline;

/* Like spline_wall_push_xy but measured in the plane at right angles to the hero's down vector,
   so it works on tilted ground; keeps the point's height. Returns 1 if it moved. */
s32 spline_wall_push(s32 spline_index, vu0_v4 *position, vu0_v4 *output, f32 radius) {
    extern f32 vec3_dot_00477190(void *,void *);
    extern void vec_set_length(void *,void *,f32);
    extern void vec3_cross(void *,void *,void *);
    extern f32 vec_length(void *);
    vu0_v4 delta, correction, pushed, segment_dir, unit_dir, cross, temp;
    struct MapPathTable *spline=map_path_table[spline_index];
    s32 moved=0, i, next;
    f32 height, length, along;
    pushed = *position;
    height=vec3_dot_00477190(&pushed,&hero_gravity_down);
    for(i=0;i<spline->count-1;i=next) {
        vu0_v4 *node=(vu0_v4 *)spline+i;
        next=i+1;
        /* KEPT: the byte offset; an index adds the operands in another order. */
        if (node[1].w==0.0f && ((ParticleUpdateFireSmokeSpline *)((u8 *)spline + (next << 4)))->unk_1C==0.0f) continue;
        vec_sub_ab(&delta, &pushed, &node[1]);
        vec_sub_ba(&segment_dir, &node[2], &node[1]);
        length=vec3_dot_00477190(&delta,&hero_gravity_down);
        vec_set_length(&temp,&hero_gravity_down,length);
        vec_sub_ba(&delta, &delta, &temp);
        vec_set_length(&temp,&hero_gravity_down,vec3_dot_00477190(&segment_dir,&hero_gravity_down));
        vec_sub_ab(&segment_dir, &segment_dir, &temp);
        vec_set_length(&unit_dir,&segment_dir,1.0f);
        vec3_cross(&cross,&delta,&unit_dir);
        if(radius<__builtin_fabsf(vec3_dot_00477190(&cross,&hero_gravity_down))) continue;
        length=vec_length(&segment_dir);
        along=vec3_dot_00477190(&delta,&unit_dir);
        if(length<along || along<0.0f) {
            if(vec_length(&delta)<radius) {
                vec_set_length(&correction,&delta,radius);
                moved=1;
            } else continue;
        } else {
            moved=1;
            vec_set_length(&temp,&unit_dir,along);
            vec_sub_ab(&correction, &delta, &temp);
            vec_set_length(&correction,&correction,radius);
            vec_add_ba(&correction, &correction, &temp);
        }
        vec_add_ba(&pushed, &correction, &node[1]);
    }
    if(moved) {
        length=height-vec3_dot_00477190(&pushed,&hero_gravity_down);
        vec_set_length(&segment_dir,&hero_gravity_down,length);
        vec_add_ab(output, &pushed, &segment_dir);
    }
    return moved;
}
/* localdecomp:end func_L01_00477190 */

/* localdecomp:start func_L01_00477488 */
/* Returns 1 if the line from start to end crosses any segment of a level spline, seen from
   above. Segments whose ends both have a zero length word are skipped. */
s32 spline_line_crosses_xy(s32 spline_index, RisingSmokeVec *start, RisingSmokeVec *end) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    RisingSmokeVec basis[3];
    RisingSmokeVec previous;
    RisingSmokeVec current;
    s32 i;
    f32 cross_at;
    f32 one = 1.0f;
    vec_sub_ab(&(basis[0]), end, start);
    basis[0].f[2] = 0;
    vec_set_length(&basis[0], &basis[0], one / vec_length(&basis[0]));
    qzero(&basis[1]);
    qzero(&basis[2]);
    basis[1].f[0] = basis[0].f[1];
    basis[1].f[1] = -basis[0].f[0];
    basis[2].f[2] = one;
    vec_sub_ba(&(previous), &map_path_table[spline_index]->pts[0], start);
    vec_rotate_by_matrix(&previous, &previous, basis);
    for (i = 1; i < map_path_table[spline_index]->count; i++) {
        vec_sub_ba(&(current), &map_path_table[spline_index]->pts[i], start);
        vec_rotate_by_matrix(&current, &current, basis);
        if (previous.f[3] == 0.0f && current.f[3] == 0.0f) {
            previous.q = current.q;
            continue;
        }
        if (current.f[1] * previous.f[1] < 0.0f) {
            cross_at = ((previous.f[0] - current.f[0]) / (previous.f[1] - current.f[1])) * -current.f[1] + current.f[0];
            if (cross_at > 0.0f && cross_at < one) return 1;
        }
        previous.q = current.q;
    }
    return 0;
}
/* localdecomp:end func_L01_00477488 */

/* localdecomp:start func_L01_00477668 */
/* Like spline_line_crosses_xy, but finds the crossing nearest to start and writes it to out (end
   when there is none). Returns 1 if there was one. */
s32 spline_line_first_hit_xy(s32 spline_index, RisingSmokeVec *start, RisingSmokeVec *end, RisingSmokeVec *out) {
    extern f32 vec_length(void *);
    extern void vec_set_length(void *, void *, f32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    RisingSmokeVec basis[3];
    RisingSmokeVec previous;
    RisingSmokeVec current;
    s32 i;
    s32 hit = 0;
    f32 cross_at;
    f32 one = 1.0f;
    f32 nearest_at;
    vec_sub_ab(&(basis[0]), end, start);
    basis[0].f[2] = 0;
    vec_set_length(&basis[0], &basis[0], one / vec_length(&basis[0]));
    qzero(&basis[1]);
    qzero(&basis[2]);
    basis[1].f[0] = basis[0].f[1];
    basis[1].f[1] = -basis[0].f[0];
    basis[2].f[2] = one;
    vec_sub_ba(&(previous), &map_path_table[spline_index]->pts[0], start);
    vec_rotate_by_matrix(&previous, &previous, basis);
    nearest_at = one;
    for (i = 1; i < map_path_table[spline_index]->count; i++) {
        vec_sub_ba(&(current), &map_path_table[spline_index]->pts[i], start);
        vec_rotate_by_matrix(&current, &current, basis);
        if (previous.f[3] == 0.0f && current.f[3] == 0.0f) {
            previous.q = current.q;
            continue;
        }
        if (current.f[1] * previous.f[1] < 0.0f) {
            cross_at = ((previous.f[0] - current.f[0]) / (previous.f[1] - current.f[1])) * -current.f[1] + current.f[0];
            if (cross_at > 0.0f && cross_at < nearest_at) {
                nearest_at = cross_at;
                hit = 1;
            }
        }
        previous.q = current.q;
    }
    vec3_lerp(out, start, end, nearest_at);
    return hit;
}
/* localdecomp:end func_L01_00477668 */

/* localdecomp:start func_L01_00477890 */
extern void vec_set_length(void *dst, void *src, f32 s);
/* Finds the point a distance along a spline whose points are evenly spaced: writes the segment
   index, the offset within it and the point, clamped to the first and last points. */
void spline_point_evenly_spaced(struct MapPathTable *spline, s32 *out_segment, f32 *out_offset, vu0_v4 *out_point, f32 distance, f32 spacing) {
    vu0_v4 r, s;
    s32 n;
    *out_segment = (s32)(distance / spacing);
    n = spline->count - 1;
    if (!(*out_segment < n)) {
        *out_segment = n;
    } else {
        if (*out_segment >= 0) goto body;
        *out_segment = 0;
    }
    *out_offset = 0.0f;
    *out_point = ((vu0_v4 *)spline->pts)[*out_segment]; /* KEPT: points[] swaps the operands of the add */
    return;
body:
    *out_offset = distance - (f32)*out_segment * spacing;
    vec_sub_ba(&s, &spline->pts[*out_segment + 1], &spline->pts[*out_segment]);
    *out_point = r = s;
    vec_set_length(out_point, out_point, *out_offset);
    vec_add_ab(&s, out_point, &spline->pts[*out_segment]);
    *out_point = r = s;
}
/* localdecomp:end func_L01_00477890 */

LINKER_REMNANT("asm/levels", func_L01_00477990);

/* localdecomp:start func_L01_00477998 */
/* Samples a spline at a fractional point index, writing the position and, unless flag 1 is set,
   the pitch and yaw of its direction and the interpolated fourth component. Flag 2 extrapolates
   the last segment at the wrap. */
void spline_sample(struct MapPathTable *spline, s32 wrap, RisingSmokeVec *out, RisingSmokeVec *angles, s32 flags, f32 spline_position) {
    extern void vec3_lerp(void *, void *, void *, f32);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    RisingSmokeVec from, to, after, tangent, incoming, outgoing, extra, tmp;
    s32 at_end = 0;
    s32 index = (s32)spline_position;
    s32 i;
    s32 j, k;
    f32 t;
    if (!wrap && index >= spline->count - 2) {
        index = spline->count - 2;
        at_end = 1;
    }
    t = spline_position - (f32)index;
    if (at_end && t > 1.0f) t = 1.0f;
    i = index;
    j = i + 1;
    k = i + 2;
    if (k >= spline->count) {
        i %= spline->count;
        j %= spline->count;
        k %= spline->count;
    }
    from.q = ((RisingSmokeVec *)spline->pts)[i].q;
    to.q = ((RisingSmokeVec *)spline->pts)[j].q;
    vec3_lerp(out, &from, &to, t);
    if (flags & 1) return;
    if (at_end) {
        vec_sub_ab(&tangent, &to, &from);
    } else {
        if ((flags & 2) && k < j) {
            vec_sub_ba(&tmp, &to, &from);
            after.q = tmp.q;
            extra.q = after.q;
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(after));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(after) : "j"(qr));
                extra.q = qr;
            }
        } else after.q = ((RisingSmokeVec *)spline->pts)[k].q;
        vec_sub_ba(&incoming, &to, &from);
        vec_sub_ab(&outgoing, &after, &to);
        vec3_lerp(&tangent, &incoming, &outgoing, t);
    }
    angles->f[1] = -fast_atan2(vec_length_xy(&tangent), tangent.f[2]);
    angles->f[2] = fast_atan2(tangent.f[0], tangent.f[1]);
    angles->f[3] = from.f[3] * (1.0f - t) + to.f[3] * t;
}
/* localdecomp:end func_L01_00477998 */

/* localdecomp:start func_L01_00477BC0 */

/* Stores in each spline point's w the distance to the next point, once per spline unless forced.
   An index of -1 does nothing. */
void spline_measure_segments(s32 spline_index, s32 force) {
    struct MapPathTable *spline;
    s32 next;
    s32 i;

    if (spline_index != -1) {
        spline = map_path_table[spline_index];
        if (*(s32 *)&spline->y == 0 || force != 0) {
            for (i = 0; i < spline->count - 1; i = next) {
                next = i + 1;
                spline->pts[i].w = ((f32 (*)(void *, void *))vec_distance)(&spline->pts[i], &spline->pts[next % spline->count]);
            }
            *(s32 *)&spline->y = 1;
        }
    }
}
/* localdecomp:end func_L01_00477BC0 */

/* localdecomp:start func_L01_00477C80 */

/* Searches two splines for a segment they share, in either direction (both ends within 0.5
   across x and y). Writes the two segment indices and returns 1 when found. */
/* KEPT: byte offsets from the start of each spline; points[] adds in another order. */
int spline_find_shared_segment(int first_spline, int second_spline, int *first_segment, int *second_segment) {
    extern void vec_distance_xy(RisingSmokeVec *a0, RisingSmokeVec *a1);
    char *spline_a = (char *)map_path_table[first_spline];
    char *spline_b = (char *)map_path_table[second_spline];
    int j, i, previousA, previousB;
    char *nextA, *nextB, *priorA, *priorB;
    for (i = 0; i < ((struct MapPathTable *)spline_a)->count - 1; ++i) {
        for (j = 0; j < ((struct MapPathTable *)spline_b)->count - 1; ++j) {
            if (((f32 (*)(const void *, const void *))vec_distance_xy)(spline_a + ((i << 4) + 0x10), spline_b + ((j << 4) + 0x10)) < 0.5f) {
                if (i == 0) previousA = ((struct MapPathTable *)spline_a)->count - 2;
                else previousA = i - 1;
                if (j == 0) previousB = ((struct MapPathTable *)spline_b)->count - 2;
                else previousB = j - 1;
                nextA = spline_a + (((i + 1) << 4) + 0x10);
                nextB = spline_b + (((j + 1) << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(nextA, nextB) < 0.5f) {
                    *first_segment = i; *second_segment = j; return 1;
                }
                priorA = spline_a + ((previousA << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(priorA, nextB) < 0.5f) {
                    *first_segment = previousA; *second_segment = j; return 1;
                }
                priorB = spline_b + ((previousB << 4) + 0x10);
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(nextA, priorB) < 0.5f) {
                    *first_segment = i; *second_segment = previousB; return 1;
                }
                if (((f32 (*)(const void *, const void *))vec_distance_xy)(priorA, priorB) < 0.5f) {
                    *first_segment = previousA; *second_segment = previousB; return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00477C80 */

/* localdecomp:start func_L01_00477ED0 */
extern float spline_length_from(struct MapPathTable *spline, s32 dir, f32 x, f32 pos, f32 limit);

/* Returns `spline_length_from`'s length for level spline a0, or -1 when there is no such spline. */
float level_spline_length_get(int spline_index, s32 dir, f32 lead_length, f32 spline_position, f32 limit)
{
    if (spline_index != -1) {
        struct MapPathTable *spline = map_path_table[spline_index];
        if (spline != 0) {
            return spline_length_from(spline, dir, lead_length, spline_position, limit);
        }
    }
    return -1.0f;
}
/* localdecomp:end func_L01_00477ED0 */

/* localdecomp:start func_L01_00477F20 */
/* Returns the length of a spline from a fractional point position to its end (dir above 0) or
   back to its start, capped at limit. A negative position counts as part of a lead-in segment of
   length x before the first point. */
float spline_length_from(struct MapPathTable *spline, s32 dir, f32 lead_length, f32 spline_position, f32 limit)
{
    f32 length = 0.0f;
    f32 fraction;
    s32 i;

    if (dir > 0) {
        if (spline_position < 0.0f) {
            if (0.0f < lead_length) {
                fraction = -spline_position;
                length += lead_length * fraction;
                if (limit <= length) {
                    return limit;
                }
            }
            i = (s32)spline_position;
        } else {
            i = (s32)spline_position;
            if (0.0f < spline->pts[i].w) {
                fraction = spline_position - (f32)i;
                if (1.0f <= fraction) {
                    fraction -= 1.0f;
                    i++;
                }
                fraction = 1.0f - fraction;
                length += spline->pts[i].w * fraction;
                if (limit <= length) {
                    return limit;
                }
            }
        }
        while (++i < spline->count) {
            if (0.0f < spline->pts[i].w) {
                length += spline->pts[i].w;
                if (limit <= length) {
                    return limit;
                }
            }
        }
    } else if (spline_position < 0.0f) {
        if (0.0f < lead_length) {
            fraction = -spline_position;
            length += lead_length * (1.0f - fraction);
            if (limit <= length) {
                return limit;
            }
        }
    } else {
        i = (s32)spline_position;
        if (0.0f < spline->pts[i].w) {
            fraction = spline_position - (f32)i;
            if (1.0f <= fraction) {
                fraction -= 1.0f;
                i++;
            }
            length += spline->pts[i].w * fraction;
            if (limit <= length) {
                return limit;
            }
        }
        while (--i >= 0) {
            if (0.0f < spline->pts[i].w) {
                length += spline->pts[i].w;
                if (limit <= length) {
                    return limit;
                }
            }
        }
        if (0.0f < lead_length) {
            length += lead_length;
            if (limit <= length) {
                return limit;
            }
        }
    }
    return length;
}
/* localdecomp:end func_L01_00477F20 */

LINKER_REMNANT("asm/levels", func_L01_004781A0);

/* localdecomp:start func_L01_004781D0 */
extern u8 pause_menu_idle_timed_out;
__asm__(".extern D_L01_001D672E, 16");
extern s32 D_001D5528_sda;
__asm__(".extern D_001D5528_sda, 4");
extern s32 D_001D5528;
__asm__(".extern D_001D5528, 16");
extern s32 display_is_50hz[];

/* While `pause_menu_idle_timed_out` is 0, counts calls in D_001D5528 and every 50th one, if `display_is_50hz` is
   nonzero, adds 10 more to the count. */
void play_time_tick(void) {
    s32 previous;
    s32 count;

    if (pause_menu_idle_timed_out == 0) {
        previous = D_001D5528_sda;
        count = previous + 1;
        D_001D5528_sda = count;
        if (count % 50 == 0) {
            if (display_is_50hz[0] != 0) {
                D_001D5528 = previous + 11;
            }
        }
    }
}
/* localdecomp:end func_L01_004781D0 */
