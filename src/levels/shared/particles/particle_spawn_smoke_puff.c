#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/particles/particle_spawn_smoke_puff.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00463538 */
extern u32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
/* EE Timer 0 count register, reset in the first phase. */
extern volatile u32 ee_timer0_count[];
/* Update for particle type 2: runs the fade-in, blend and fade-out phases of
   particle_spawn_three_phase, then frees the particle. */
void particle_three_phase_update(Particle *particle) {
    extern void vec_unpack_biased_bytes(void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    ThreePhaseData *data = &particle->data.three_phase;
    vu0_v4 step, start_velocity, end_velocity;
    f32 remaining;
    if (frame_counter & 1) particle->spin++;
    if (data->fade_in_frames != 0) {
        ee_timer0_count[0] = 0;
        vec_unpack_biased_bytes(&step, data->start_velocity);
        vec_add_ab(&particle->position, &particle->position, &step);
        particle->color = colour_lerp(data->start_color & 0xFFFFFF, data->start_color, 1.0f - (f32)particle->timer / (f32)data->fade_in_frames);
        particle->size = data->start_size * 1000;
        if (timer_tick_short(&particle->timer)) {
            data->fade_in_frames = 0;
            particle->timer = data->blend_frames;
        }
    } else if (data->blend_frames != 0) {
        vec_unpack_biased_bytes(&start_velocity, data->start_velocity);
        vec_unpack_biased_bytes(&end_velocity, data->end_velocity);
        remaining = (f32)particle->timer / (f32)data->blend_frames;
        vec3_lerp(&step, &end_velocity, &start_velocity, remaining);
        vec_add_ab(&particle->position, &particle->position, &step);
        particle->size = ((data->start_size - data->end_size) * remaining + data->end_size) * 1000.0f;
        particle->color = colour_lerp(data->end_color, data->start_color, remaining);
        if (timer_tick_short(&particle->timer)) {
            data->blend_frames = 0;
            particle->timer = data->fade_out_frames;
        }
    } else {
        vec_unpack_biased_bytes(&step, data->end_velocity);
        vec_add_ab(&particle->position, &particle->position, &step);
        particle->color = colour_lerp(data->end_color & 0xFFFFFF, data->end_color, (f32)particle->timer / (f32)data->fade_out_frames);
        particle->size = data->end_size * 1000;
        if (timer_tick_short(&particle->timer)) particle_free(particle);
    }
}
/* localdecomp:end func_L01_00463538 */

/* localdecomp:start func_L01_004637C0 */
/* Update for particle type 3; does nothing. */
void particle_null_update(void) {

}
/* localdecomp:end func_L01_004637C0 */

/* localdecomp:start func_L01_004637C8 */

extern u8 *particle_smoke_puff_textures[];
/* declared as the file's other blocks declare them */
extern Particle *particle_alloc(s32);
extern u8 random_next(void);

/*
 * A type 4 particle, a smoke puff at position drifting at velocity, growing from base_size to
 * base_size + size_growth (x 1000) over its life and fading from rgba to end_rgba; added if added
 * is set, else blended.
 */
Particle *particle_spawn_smoke_puff(vu0_v4 *position, vu0_v4 *velocity, u32 rgba, s32 end_rgba,
                                   s32 life, s32 base_size, s32 size_growth, s32 added) {
    Particle *particle = particle_alloc(4);

    if (particle != 0) {
        SmokePuffData *data;

        particle->position = *position;
        particle->draw_range = 0xA4;
        particle->color = rgba;
        particle->blend = added ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = *particle_smoke_puff_textures[0];
        particle->spin = random_next();
        data = &particle->data.smoke_puff;
        particle->size = 0;
        particle->position = *position;
        particle->data.smoke_puff.velocity = *velocity;
        particle->timer = life;
        data->total_life = life;
        data->start_color = rgba;
        data->end_color = end_rgba;
        data->size_growth = size_growth;
        data->base_size = base_size;
    }
    return particle;
}
/* localdecomp:end func_L01_004637C8 */

/* localdecomp:start func_L01_004638C8 */
extern vu0_v4 D_L01_001D7EA0_004638C8 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EA0_004638C8, 0");
/* Update for the smoke puff (type 4): grows it, damps and applies its drift plus a constant
   offset, spins it and blends its color over its life, then frees it. */
void particle_smoke_puff_update(Particle *particle) {
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_lerp_forward(s32, s32, f32);
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    SmokePuffData *data = &particle->data.smoke_puff;
    vu0_v4 position;
    particle->size = (data->size_growth * (data->total_life - particle->timer) / data->total_life + data->base_size) * 1000.0f;
    vec_scale(&data->velocity, &data->velocity, 0.976f);
    vec_add_ba(&particle->position, &particle->position, &data->velocity);
    {
        vu0_q a, b;
        __asm__("lqc2 %1, %4\n\tlqc2 %0, %5\n\tvadd.xyz %1, %1, %0\n\tsqc2 %1, %2\n\tsqc2 %1, %3"
                : "=&j"(a), "=&j"(b), "=m"(particle->position), "=m"(position)
                : "m"(particle->position), "m"(D_L01_001D7EA0_004638C8));
    }
    particle->spin++;
    particle->color = colour_lerp_forward(data->end_color, data->start_color, (f32)particle->timer / (f32)data->total_life);
    if (timer_tick_short(&particle->timer)) particle_free(particle);
}
/* localdecomp:end func_L01_004638C8 */

LINKER_REMNANT("asm/levels", func_L01_004639C0);

/* localdecomp:start func_L01_004639C8 */
extern s32 timer_tick(void *);
extern void vec_copy_unless_flag(void *, void *);
/* Update for particle type 5: grows it and fades it out over its last 5 frames, then frees it. */
void particle_grow_fade_platform_update(Particle *particle) {
    GrowFadeData *data = &particle->data.grow_fade;
    s32 frames_left;

    if (timer_tick(data) != 0) {
        particle_free(particle);
        return;
    }
    vec_copy_unless_flag(&particle->position, &particle->position);
    particle->size = particle->size + data->size_step;
    frames_left = particle->data.grow_fade.frames_left;
    if (frames_left < 5) {
        particle->color = (particle->color & 0xFFFFFF) | (u32)((frames_left * 127) / 5) << 24;
    }
}
/* localdecomp:end func_L01_004639C8 */

LINKER_REMNANT("asm/levels", func_L01_00463A68);

/* localdecomp:start func_L01_00463A70 */
extern u8 coll_result[];

/* Effect particle step: move (bouncing off the collision when the config asks), cycle the colour and alpha
 * between their limits, grow and spin. Each colour channel is a 16-bit fraction: the high byte lives in the
 * packed colour, the low byte in frac[], so red is scaled up by 256 and blue down by 256 to line up. */
void particle_configured_update(Particle *particle) {
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec_remove_axis_component(void *, void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void matrix_from_angles(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    f32 pos[4];
    f32 hit[4];
    f32 tmp[4];
    f32 off[4];
    f32 mat[16];
    ConfiguredData *data = &particle->data.configured;
    ParticleMotionConfig *cfg = data->config;
    f32 r, g, b, new_size, new_spin;

    pos[0] = particle->position.x + data->velocity[0];
    pos[1] = particle->position.y + data->velocity[1];
    pos[2] = particle->position.z + data->velocity[2];

    if ((cfg->flags & 1) && coll_line(&particle->position.x, pos, 4, particle, 0) != 0) {
        tmp[0] = data->velocity[0];
        tmp[1] = data->velocity[1];
        tmp[2] = data->velocity[2];
        vec_remove_axis_component(hit, tmp, coll_result + 0x40, cfg->bounce);
        data->velocity[0] = hit[0];
        data->velocity[1] = hit[1];
        data->velocity[2] = hit[2];
        vec_set_length(off, coll_result + 0x40, 0.055f);
        vec_add_ab(&particle->position.x, coll_result + 0x20, off);
    } else {
        *(vu0_q *)&particle->position = *(vu0_q *)pos;
    }

    if (cfg->flags & 2) {
        r = (f32)(((particle->color & 0xFF) * 256) | data->color_fraction[0]) / 65535.0f;
        g = (f32)((particle->color & 0xFF00) | data->color_fraction[1]) / 65535.0f;
        b = (f32)(((particle->color & 0xFF0000) / 256) | data->color_fraction[2]) / 65535.0f;
        if (data->directions & 0x10) {
            r = r - cfg->color_step[0] * 1.2f;
        } else {
            r = r + cfg->color_step[0] * 1.2f;
        }
        if (data->directions & 0x20) {
            g = g - cfg->color_step[1] * 1.2f;
        } else {
            g = g + cfg->color_step[1] * 1.2f;
        }
        if (data->directions & 0x40) {
            b = b - cfg->color_step[2] * 1.2f;
        } else {
            b = b + cfg->color_step[2] * 1.2f;
        }
        if (cfg->max_color[0] < r) {
            r = cfg->max_color[0];
            if (cfg->flags & 0x100) data->directions ^= 0x10;
        }
        if (r < cfg->min_color[0]) {
            r = cfg->min_color[0];
            if (cfg->flags & 0x10) data->directions ^= 0x10;
        }
        if (cfg->max_color[1] < g) {
            g = cfg->max_color[1];
            if (cfg->flags & 0x200) data->directions ^= 0x20;
        }
        if (g < cfg->min_color[1]) {
            g = cfg->min_color[1];
            if (cfg->flags & 0x20) data->directions ^= 0x20;
        }
        if (cfg->max_color[2] < b) {
            b = cfg->max_color[2];
            if (cfg->flags & 0x400) data->directions ^= 0x40;
        }
        if (b < cfg->min_color[2]) {
            b = cfg->min_color[2];
            if (cfg->flags & 0x40) data->directions ^= 0x40;
        }
        data->color_fraction[0] = (s32)(r * 65535.0f) % 256;
        data->color_fraction[1] = (s32)(g * 65535.0f) % 256;
        data->color_fraction[2] = (s32)(b * 65535.0f) % 256;
        particle->color = ((s32)(r * 255.0f) & 0xFF) | (((s32)(g * 255.0f) & 0xFF) << 8) |
                   (((s32)(b * 255.0f) & 0xFF) << 16) | ((s32)(data->alpha * 255.0f) << 24);
    } else if (cfg->flags & 4) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(data->alpha * 255.0f) << 24);
    }

    if (cfg->flags & 4) {
        if (data->directions & 0x80) {
            data->alpha = data->alpha - cfg->alpha_step * 1.2f;
        } else {
            data->alpha = data->alpha + cfg->alpha_step * 1.2f;
        }
        if (data->alpha > cfg->max_alpha) {
            data->alpha = cfg->max_alpha;
            if (cfg->flags & 0x800) data->directions ^= 0x80;
        }
        if (data->alpha < cfg->min_alpha) {
            data->alpha = cfg->min_alpha;
            if (cfg->flags & 0x80) data->directions ^= 0x80;
        }
    }

    particle->spin = (s32)(data->spin * 255.0f);

    if (cfg->flags & 8) {
        pos[0] = data->velocity[0];
        pos[1] = data->velocity[1];
        pos[2] = data->velocity[2];
        if (cfg->flags & 0x8000) {
            matrix_from_angles(mat, &cfg->owner->rotation);
            vec4_transform(hit, cfg->force, mat);
        } else {
            *(vu0_q *)hit = *(vu0_q *)cfg->force;
        }
        vec_add_ab(pos, pos, hit);
        clamp_vector_length(pos, pos, cfg->max_speed);
        data->velocity[0] = pos[0];
        data->velocity[1] = pos[1];
        data->velocity[2] = pos[2];
    }

    new_size = particle->size + cfg->size_step * 1.2f;
    particle->size = new_size;
    if (new_size < cfg->min_size) {
        particle->size = cfg->min_size;
    }
    if (particle->size > cfg->max_size) {
        particle->size = cfg->max_size;
    }

    new_spin = data->spin + cfg->spin_step * 1.2f;
    data->spin = new_spin;
    if (data->alpha <= 0.0f || timer_tick_short(&particle->timer) != 0 ||
        particle->position.x < cfg->minimum[0] || particle->position.y < cfg->minimum[1] || particle->position.z < cfg->minimum[2] ||
        cfg->maximum[0] < particle->position.x || cfg->maximum[1] < particle->position.y || cfg->maximum[2] < particle->position.z) {
        particle_free(particle);
    }
}
/* localdecomp:end func_L01_00463A70 */

/* localdecomp:start func_L01_00464178 */

/* Update for particle type 7: grows it and fades it out over its last 5 frames, then frees it. */
void particle_grow_fade_update(Particle *particle) {
    GrowFadeData *data = &particle->data.grow_fade;

    if (timer_tick(data) != 0) {
        particle_free(particle);
        return;
    }
    particle->size += data->size_step;
    if (particle->data.grow_fade.frames_left < 5) {
        particle->color = (particle->color & 0xFFFFFF) | ((particle->data.grow_fade.frames_left * 127 / 5) << 24);
    }
}
/* localdecomp:end func_L01_00464178 */

/* localdecomp:start func_L01_00464210 */
extern u8 *particle_animated_puff_textures[];
/* Spawns an additive type 8 particle that drifts at velocity, grows by growth over its life and
   blends from start_color to end_color. Does nothing for a life of 0. */
void particle_spawn_animated_puff(vu0_v4 *position, vu0_v4 *velocity, s32 start_color, s32 end_color, s32 life, f32 growth)
{
    extern Particle *particle_alloc(s32);
    Particle *particle;
    AnimatedPuffData *data;
    if (life == 0) return;
    particle = particle_alloc(8);
    if (particle != 0) {
        particle->position = *position;
        particle->color = start_color;
        particle->shape = 0;
        particle->size = 0;
        particle->draw_range = 0xA4;
        particle->blend = 0x48;
        particle->spin = 0;
        particle->texture = *particle_animated_puff_textures[0];
        data = &particle->data.animated_puff;
        data->velocity = *velocity;
        particle->timer = life;
        data->total_life = life;
        data->size_step = growth / life;
        data->start_color = start_color;
        data->end_color = end_color;
    }
}
/* localdecomp:end func_L01_00464210 */

/* localdecomp:start func_L01_004642F0 */
/* Update for particle type 8: moves and grows it, blends its color, fades it over the last 5
   frames and steps through 10 texture frames. */
void particle_animated_puff_update(Particle *particle) {
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    extern u32 colour_lerp(u32, u32, f32);
    AnimatedPuffData *data = &particle->data.animated_puff;
    u32 color;
    s32 frames_left;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        particle->size += data->size_step;
        color = colour_lerp(data->end_color, data->start_color,
                             (f32)particle->timer / (f32)data->total_life);
        particle->color = color;
        frames_left = particle->timer;
        if (frames_left < 5) {
            particle->color = (color & 0xFFFFFF) | ((frames_left * (s32)(color >> 24) / 5) << 24);
        }
        particle->texture = particle_animated_puff_textures[0][(data->total_life - particle->timer) * 10 / data->total_life];
    }
}
/* localdecomp:end func_L01_004642F0 */

LINKER_REMNANT("asm/levels", func_L01_004643F8);

/* localdecomp:start func_L01_00464400 */
__asm__(".extern D_L01_001D7EB4, 4");
extern s32 particle_gray_fade_period __attribute__((section(".sdata")));
/* Update for particle type 9: spins it and fades its alpha in over the first quarter of the
   countdown period and out over the last quarter, in gray. */
void particle_gray_fade_update(Particle *particle) {
    extern s32 timer_tick(void *);
    extern void particle_free(Particle *);
    extern f32 angle_add(f32, f32);
    GrayFadeData *data = &particle->data.gray_fade;
    s32 scaled_frames, period, alpha;
    f32 angle;
    if (timer_tick(data)) {
        particle_free(particle);
        return;
    }
    angle = angle_add(data->spin_phase, data->spin_speed);
    data->spin_phase = angle;
    particle->spin = (s32)(angle * 128.0f / 3.1415927f) - 128;
    scaled_frames = particle_gray_fade_period * 5 + 2;
    period = scaled_frames / 6;
    if (particle->data.gray_fade.frames_left > period * 3 / 4) {
        alpha = data->max_alpha * (period - particle->data.gray_fade.frames_left) / (scaled_frames / 24);
    } else if (particle->data.gray_fade.frames_left < scaled_frames / 24) {
        alpha = data->max_alpha * particle->data.gray_fade.frames_left / (scaled_frames / 24);
    } else {
        alpha = data->max_alpha;
    }
    particle->color = (alpha << 24) + (particle->blend == 0x48 ? 0x4F4F4F : 0x7F7F7F);
}
/* localdecomp:end func_L01_00464400 */

LINKER_REMNANT("asm/levels", func_L01_00464550);

/* localdecomp:start func_L01_00464558 */
/* Update for particle type 10: moves it with drag, grows it, raises its blue channel and lowers
   its alpha, and frees it when faded or expired. */
void particle_blue_shift_update(Particle *particle)
{
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    extern void vec_scale(void *, void *, f32);
    BlueShiftData *data=&particle->data.blue_shift;
    data->alpha += -0.04800000041723251f;
    if (data->alpha<=0.0f || timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        particle->size += 14400.0009765625f;
        if (data->blue<0.225f) {
            data->blue += 0.058080002665519714f;
        }
        particle->color = (particle->color & 0xFFFF) |
            (((s32)(data->blue*255.0f) & 255)<<16) |
            ((s32)(data->alpha*255.0f)<<24);
        vec_add_ab(&particle->position,&particle->position,&particle->data.blue_shift.velocity);
        vec_scale(&data->velocity,&data->velocity,0.88f);
        particle->spin--;
    }
}
/* localdecomp:end func_L01_00464558 */

/* localdecomp:start func_L01_00464690 */

extern f32 frame_load_ratio_l01_00464690;
extern f32 frame_load;
extern u8 *D_L01_002210C4_00464690[];
extern s32 rand_below_00464690(s32);
extern Particle *particle_alloc_00464690(s32);
extern s32 random_next_00464690(void);
extern f32 rand_range_00464690(f32, f32);
extern void vec_set_length_00464690(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
/* Spawns a type 11 fireball at pos with vel plus a random kick of length jitter, blending from
   color to endcolor. Returns 0 when life is 0 or when the load measures are high and a random
   roll drops it. */
Particle *particle_spawn_fireball(vu0_v4 *pos, vu0_v4 *vel, s32 color, s32 endcolor, s32 life, s32 spin_rate,
                        s32 generation, f32 size, f32 jitter, s32 flags) {
    Particle *particle;
    FireballData *data;
    vu0_v4 kick;
    vu0_v4 random;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_load_ratio_l01_00464690 || 0.85f < frame_load) && rand_below_00464690(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_load_ratio_l01_00464690 || 0.9f < frame_load) && rand_below_00464690(2) == 0) {
        return 0;
    }
    /* BUG: a random number below 1 is always 0. */
    if ((1.0f < frame_load_ratio_l01_00464690 || 1.0f < frame_load) && rand_below_00464690(1) == 0) {
        return 0;
    }
    particle = particle_alloc_00464690(0xB);
    if (particle != 0) {
        particle->position = *pos;
        particle->color = color;
        particle->draw_range = 0xA4;
        particle->blend = rand_below_00464690(100) < 20 ? 0x44 : 0x48;
        particle->shape = 0;
        particle->size = 0;
        particle->spin = random_next_00464690();
        particle->texture = *D_L01_002210C4_00464690[0];
        data = &particle->data.fireball;
        random = (vu0_v4){0};
        random.x = rand_range_00464690(-1.0f, 1.0f);
        random.y = rand_range_00464690(-1.0f, 1.0f);
        random.z = rand_range_00464690(-1.0f, 1.0f);
        kick = random;
        vec_set_length_00464690(&kick, &kick, jitter);
        vec_add_ab(&data->velocity, vel, &kick);
        data->velocity.w = jitter * 0.75f;
        particle->timer = life;
        data->total_life = life;
        data->spin = spin_rate;
        data->size = size;
        data->start_color = color;
        data->end_color = endcolor;
        data->generation = generation;
        data->flags = flags;
    }
    return particle;
}
/* localdecomp:end func_L01_00464690 */

/* localdecomp:start func_L01_00464910 */
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DFB4C, 16");
extern f32 frame_load_ratio_l01;
/* Update for the fireball (type 11): moves it with drag, sizes it on a curve and shrinks it near
   the camera, splits off children at 85% of its life, then turns into longer-lived smoke before
   being freed. */
void particle_fireball_update(Particle *particle) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_fireball_00464910(void *, void *, u32, u32, s32, s32, s32, f32, s32, f32);
    extern f32 vec_distance(void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void fast_subtract_rotations_cf(void *);
    extern void vec_set_length(void *, void *, f32);
    Particle *p = particle;
    FireballData *data = &p->data.fireball;
    s32 i, fade_mark, fade_frames;
    u8 *life_pointer;
    u8 *spin_pointer;
    f32 a, b, c, elapsed, root1, root0, discriminant, camera_distance;
    p->spin++;
    if (((data->flags ^ 1) & 1)) {
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(p->position) : "m"(data->velocity) : "vf1", "vf2");
        if (data->flags & 4) data->velocity.z += 0.00392000004649f;
        vec_scale(&data->velocity, &data->velocity, (data->flags & 2) ? 0.6f : 0.8f);
        spin_pointer = &data->spin;
        life_pointer = &p->timer;
        if (p->timer == (s32)(data->total_life * 0.85f) && data->generation < 2 && !(data->flags & 4)) {
            vu0_v4 *position = &p->position;
            for (i = 4; i >= 0; i--) {
                s32 life, spin;
                f32 scale, size;
                u8 flags;
                life = (s32)(data->total_life * rand_range(0.9f, 1.1f));
                spin = data->spin;
                scale = rand_range(0.85f, 1.0f);
                size = data->size;
                flags = data->flags;
                particle_spawn_fireball_00464910(position, &data->velocity, data->start_color, data->end_color, life, spin,
                    data->generation + 1, size, flags, data->velocity.w * scale);
            }
        }
        if (!(data->flags & 4)) {
            f32 size = data->size;
            f32 duration = data->total_life;
            b = (duration * 8.0f - duration * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (duration * 3.0f + b * 8.0f * size) / (size * -8.0f);
            elapsed = duration - p->timer;
            discriminant = sqrt_asm(b * b - a * 4.0f * elapsed);
            root1 = -b + discriminant;
            root0 = -b - discriminant;
            root0 /= a + a;
            root1 /= a + a;
            if (root0 < root1) p->size = root1;
            else p->size = root0;
            camera_distance = vec_distance(&p->position, &camera_position);
            if (camera_distance < 10.0f) p->size *= camera_distance * 0.075f + 0.25f;
        }
        if (data->flags & 2) {
            p->color = colour_lerp(data->start_color, 0x0FFFFFFF, (f32)p->timer / (f32)data->total_life);
        } else {
            p->color = colour_lerp(data->end_color, data->start_color, (f32)p->timer / (f32)data->total_life);
        }
        fast_subtract_rotations_cf(spin_pointer);
        if (timer_tick_short(life_pointer)) {
            if (data->flags & 2) {
                s32 duration = data->total_life * 3;
                p->timer = duration;
                data->total_life = duration;
                data->flags = (data->flags & ~2) | 4;
                vec_set_length(&data->velocity, &data->velocity, data->velocity.w * rand_range(1.6f, 2.0f));
            } else {
                s32 life;
                data->start_color = data->end_color;
                data->end_color = p->blend == 0x48 ? 0 : 0x0F2F3F3F;
                data->flags |= 1;
                life = rand_int(data->total_life * 2, data->total_life * 3);
                if (data->flags & 8) life *= 5;
                data->total_life = life;
                p->timer = (u8)life;
            }
        }
    } else {
        fade_mark = (s32)(data->total_life * 0.75f) + 1;
        fade_frames = (s32)(data->total_life * 0.25f) + 1;
        data->velocity.z += 0.0012f;
        vec_add_ab(&p->position, &p->position, &data->velocity);
        vec_scale(&data->velocity, &data->velocity, 0.9800000190734863f);
        if (fade_mark < p->timer) {
            p->color = colour_lerp(data->end_color, data->start_color, (f32)(p->timer - fade_mark) / (f32)fade_frames);
        } else if (p->blend == 0x48) {
            p->timer = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->timer * 15 / fade_mark) << 24);
        }
        life_pointer = &p->timer;
        if (frame_load_ratio_l01 > 1.0f) timer_tick_short(life_pointer);
        if (timer_tick_short(life_pointer)) particle_free(particle);
    }
}
/* localdecomp:end func_L01_00464910 */

/* localdecomp:start func_L01_00464EC8 */
extern f32 tuned_puff_add_start_size;
__asm__(".extern D_L01_001D7EE8, 4");
extern s32 tuned_puff_add_min_life;
__asm__(".extern D_L01_001D7EF0, 4");
extern s32 tuned_puff_add_max_life;
__asm__(".extern D_L01_001D7EF4, 4");
extern u32 tuned_puff_add_start_colour_a;
__asm__(".extern D_L01_001D7ED8, 4");
extern u32 tuned_puff_add_start_colour_b;
__asm__(".extern D_L01_001D7EDC, 4");
extern u32 tuned_puff_add_end_colour_a;
__asm__(".extern D_L01_001D7EE0, 4");
extern u32 tuned_puff_add_end_colour_b;
__asm__(".extern D_L01_001D7EE4, 4");
extern f32 tuned_puff_blend_start_size;
__asm__(".extern D_L01_001D7EC8, 4");
extern s32 tuned_puff_blend_min_life;
__asm__(".extern D_L01_001D7ED0, 4");
extern s32 tuned_puff_blend_max_life;
__asm__(".extern D_L01_001D7ED4, 4");
extern u32 tuned_puff_blend_start_colour_a;
__asm__(".extern D_L01_001D7EB8, 4");
extern u32 tuned_puff_blend_start_colour_b;
__asm__(".extern D_L01_001D7EBC, 4");
extern u32 tuned_puff_blend_end_colour_a;
__asm__(".extern D_L01_001D7EC0, 4");
extern u32 tuned_puff_blend_end_colour_b;
__asm__(".extern D_L01_001D7EC4, 4");
extern u8 *particle_tuned_puff_add_textures[];
extern u8 *particle_split_smoke_textures[];
/* Spawns a type 12 sprite at pos with velocity vel, with color, size and life drawn from one of
   two tuning sets: additive when flags bit 0 is set, else blended. */
Particle *particle_spawn_tuned_puff(vu0_v4 *pos, vu0_v4 *vel, u8 flags, f32 size) {
    extern Particle *func_L01_004618E8(s32, s32);
    extern f32 rand_range(f32, f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    Particle *particle = func_L01_004618E8(12, 0);
    TunedPuffData *data;
    if (particle) {
        particle->position = *pos;
        data = &particle->data.tuned_puff;
        particle->data.tuned_puff.velocity = *vel;
        if (flags & 1) {
            f32 one = 1.0f, zero = 0.0f;
            f32 start_size = tuned_puff_add_start_size;
            f32 min_life = (f32)tuned_puff_add_min_life;
            f32 max_life = (f32)tuned_puff_add_max_life;
            particle->color = tuned_puff_add_start_colour_a;
            particle->size = start_size * 210000.0f;
            particle->timer = (rand_range(min_life, max_life) * 5.0f + 2.0f) / 6.0f;
            data->start_color = colour_lerp(tuned_puff_add_start_colour_a, tuned_puff_add_start_colour_b, rand_range(zero, one));
            data->end_color = colour_lerp(tuned_puff_add_end_colour_a, tuned_puff_add_end_colour_b, rand_range(zero, one));
            {
                u8 texture = particle_tuned_puff_add_textures[0][0];
                particle->blend = 0x48;
                particle->texture = texture;
            }
        } else {
            f32 zero = 0.0f, one = 1.0f;
            f32 start_size = tuned_puff_blend_start_size;
            f32 min_life = (f32)tuned_puff_blend_min_life;
            f32 max_life = (f32)tuned_puff_blend_max_life;
            particle->color = tuned_puff_blend_start_colour_a;
            particle->size = start_size * 210000.0f;
            particle->timer = (rand_range(min_life, max_life) * 5.0f + 2.0f) / 6.0f;
            data->start_color = colour_lerp(tuned_puff_blend_start_colour_a, tuned_puff_blend_start_colour_b, rand_range(zero, one));
            data->end_color = colour_lerp(tuned_puff_blend_end_colour_a, tuned_puff_blend_end_colour_b, rand_range(zero, one));
            {
                u8 texture = particle_split_smoke_textures[0][rand_below(8)];
                particle->blend = 0x44;
                particle->texture = texture;
            }
        }
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->spin = rand_below(255);
        data->spin = rand_range_signed(1.0f, 4.0f);
        data->slowing = size;
        data->flags = flags;
        if (flags & 4) particle->timer /= 2;
        data->total_life = *(u8 *)&particle->timer;
    }
    return particle;
}
/* localdecomp:end func_L01_00464EC8 */

/* localdecomp:start func_L01_00465168 */
extern f32 tuned_puff_drag __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EF8, 4");
extern f32 tuned_puff_rise __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EFC, 4");
extern f32 tuned_puff_add_end_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EEC, 4");
extern f32 tuned_puff_add_start_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EE8, 4");
extern f32 tuned_puff_blend_end_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7ECC, 4");
extern f32 tuned_puff_blend_start_size __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EC8, 4");
/* Update for particle type 12: moves and slows it, shifts its height, blends size and color over
   its life, fades the last 12 frames and frees it at the end or outside the level. */
void particle_tuned_puff_update(Particle *particle) {
    extern f32 vec_length(void *);
    extern void approach_eased(void *, f32 *, f32, f32, f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    TunedPuffData *data = &particle->data.tuned_puff;
    f32 drag;
    register f32 remaining;
    particle->spin += data->spin;
    vec_add_ab(&particle->position, &particle->position, &data->velocity);
    drag = -vec_length(&data->velocity);
    approach_eased(&particle->data.tuned_puff.slowing, &drag, 0.0f, 0.0f, tuned_puff_drag * 0.0004000000189989805f, drag);
    vec_set_length(&data->velocity, &data->velocity, -drag);
    particle->position.z += tuned_puff_rise * 0.020000001415610313f;
    remaining = (f32)particle->timer / (f32)data->total_life;
    if (data->flags & 1) {
        f32 start = tuned_puff_add_end_size;
        f32 end = tuned_puff_add_start_size;
        particle->size = ((end - start) * remaining + start) * 210000.0f;
    } else {
        f32 start = tuned_puff_blend_end_size;
        f32 end = tuned_puff_blend_start_size;
        particle->size = ((end - start) * remaining + start) * 210000.0f;
    }
    particle->color = colour_lerp(data->end_color, data->start_color, remaining);
    if (particle->timer < 12) {
        particle->color = colour_lerp(particle->color & 0xFFFFFF, particle->color, particle->timer * 0.125f);
    }
    if (particle->position.x < 2.0f || particle->position.x > 1021.0f ||
        particle->position.y < 2.0f || particle->position.y > 1021.0f ||
        particle->position.z < 2.0f || particle->position.z > 1021.0f || timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else if (data->slowing < 0.009999999776482582f) {
        (particle->timer)--;
    }
}
/* localdecomp:end func_L01_00465168 */

/* localdecomp:start func_L01_004653B8 */
extern u8 *particle_dust_textures[];
/* Spawns a type 13 particle scattered around pos, with a random spin direction and a random
   per-frame size factor between low and high. */
Particle *particle_spawn_dust(vu0_v4 *pos, s32 spin_step, s32 color, f32 jitter, f32 min_growth, f32 max_growth, f32 rise_speed, f32 size) {
    extern Particle *particle_alloc(s32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    Particle *particle = particle_alloc(13);
    if (particle != 0) {
        DustData *data;
        particle->position = *pos;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->size = size;
        particle->color = color;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *particle_dust_textures[0];
        data = &particle->data.dust;
        particle->position.x += rand_range_signed(0.0f, jitter);
        particle->position.y += rand_range_signed(0.0f, jitter);
        particle->position.z += rand_range_signed(0.0f, jitter);
        particle->timer = 8;
        data->fading_out = 0;
        if (rand_below(2)) data->spin = spin_step;
        else data->spin = -spin_step;
        data->rgb = color & 0xFFFFFF;
        data->growth = rand_range(min_growth, max_growth);
        data->rise_speed = rise_speed;
    }
    return particle;
}
/* localdecomp:end func_L01_004653B8 */

/* localdecomp:start func_L01_00465520 */
/* Update for particle type 13: spins, rises and resizes it, fading in for 8 frames and then out
   over 25. */
void particle_dust_update(Particle *particle) {
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    DustData *data = &particle->data.dust;
    particle->spin += data->spin;
    particle->position.z += data->rise_speed;
    particle->size *= data->growth;
    if (data->fading_out == 0) {
        if (timer_tick_short(&particle->timer)) {
            data->fading_out = 1;
            particle->timer = 25;
            particle->color = data->rgb | 0x7F000000;
        } else {
            particle->color = (((s32)((8 - particle->timer) * 12.0f) + 32) << 24) | data->rgb;
        }
    } else {
        if (timer_tick_short(&particle->timer)) {
            particle_free(particle);
            return;
        }
        particle->color = ((s32)(particle->timer * 5.08f) << 24) | data->rgb;
    }
}
/* localdecomp:end func_L01_00465520 */

LINKER_REMNANT("asm/levels", func_L01_00465648);

/* localdecomp:start func_L01_00465650 */
/* Update for particle type 14: while its phase is 0 it sits just in front of the moby it
   follows, towards the camera; afterwards it fades out and is freed. */
void particle_moby_front_glow_update(Particle *particle) {
    extern s32 timer_tick_short(s16 *);
    extern void particle_free(Particle *);
    extern void vec_set_length(void *, void *, f32);
    MobyFrontGlowData *data = &particle->data.moby_front_glow;
    vu0_v4 to_camera;
    particle->spin += data->spin;
    if (data->fading_out == 0) {
        particle->position = data->moby->position;
        vec_sub_ba(&to_camera, &camera_position, &particle->position);
        vec_set_length(&to_camera, &to_camera, 0.01f);
        vec_add_ab(&particle->position, &particle->position, &to_camera);
    } else if (timer_tick_short(&particle->timer)) {
        particle_free(particle);
    } else {
        particle->color = ((s32)(particle->timer * 25.4f) << 24) | 0xFFFFFF;
    }
}
/* localdecomp:end func_L01_00465650 */
