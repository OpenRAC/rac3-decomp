#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"

/*
 * NTSC-U version of `particle_configured_update` in
 * src/levels/shared/particles/particle_spawn_smoke_puff.c: the colour, alpha, size and spin steps
 * are added as they are; PAL scales each by 1.2 for its 50 Hz frame.
 */
/* localdecomp:start func_L01_004605C0 */
extern u8 coll_result_us[];

/* Effect particle step: move (bouncing off the collision when the config asks), cycle the colour and alpha
 * between their limits, grow and spin. Each colour channel is a 16-bit fraction: the high byte lives in the
 * packed colour, the low byte in frac[], so red is scaled up by 256 and blue down by 256 to line up. */
void particle_configured_update_us(Particle *particle) {
    extern s32 coll_line_us(void *, void *, s32, void *, s32);
    extern void vec_remove_axis_component(void *, void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void fe_func_0038D328(void *, void *);
    extern void vec4_transform_us(void *, void *, void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 timer_tick_short_us(s16 *);
    extern void fe_func_003CD250(Particle *);
    f32 pos[4];
    f32 hit[4];
    f32 tmp[4];
    f32 off[4];
    f32 mat[16];
    ConfiguredData *data = &particle->data.configured;
    ParticleMotionConfig *cfg = data->config;
    f32 r, g, b, k, a;

    pos[0] = particle->position.x + data->velocity[0];
    pos[1] = particle->position.y + data->velocity[1];
    pos[2] = particle->position.z + data->velocity[2];

    if ((cfg->flags & 1) && coll_line_us(&particle->position.x, pos, 4, particle, 0) != 0) {
        tmp[0] = data->velocity[0];
        tmp[1] = data->velocity[1];
        tmp[2] = data->velocity[2];
        vec_remove_axis_component(hit, tmp, coll_result_us + 0x40, cfg->bounce);
        data->velocity[0] = hit[0];
        data->velocity[1] = hit[1];
        data->velocity[2] = hit[2];
        vec_set_length_us(off, coll_result_us + 0x40, 0.055f);
        vec_add_ab(&particle->position.x, coll_result_us + 0x20, off);
    } else {
        *(vu0_q *)&particle->position = *(vu0_q *)pos;
    }

    if (cfg->flags & 2) {
        r = (f32)(((particle->color & 0xFF) * 256) | data->color_fraction[0]) / 65535.0f;
        g = (f32)((particle->color & 0xFF00) | data->color_fraction[1]) / 65535.0f;
        b = (f32)(((particle->color & 0xFF0000) / 256) | data->color_fraction[2]) / 65535.0f;
        if (data->directions & 0x10) {
            r = r - cfg->color_step[0];
        } else {
            r = r + cfg->color_step[0];
        }
        if (data->directions & 0x20) {
            g = g - cfg->color_step[1];
        } else {
            g = g + cfg->color_step[1];
        }
        if (data->directions & 0x40) {
            b = b - cfg->color_step[2];
        } else {
            b = b + cfg->color_step[2];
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
            data->alpha = data->alpha - cfg->alpha_step;
        } else {
            data->alpha = data->alpha + cfg->alpha_step;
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
            fe_func_0038D328(mat, &cfg->owner->rotation);
            vec4_transform_us(hit, cfg->force, mat);
        } else {
            *(vu0_q *)hit = *(vu0_q *)cfg->force;
        }
        vec_add_ab(pos, pos, hit);
        clamp_vector_length(pos, pos, cfg->max_speed);
        data->velocity[0] = pos[0];
        data->velocity[1] = pos[1];
        data->velocity[2] = pos[2];
    }

    k = particle->size + cfg->size_step;
    particle->size = k;
    if (k < cfg->min_size) {
        particle->size = cfg->min_size;
    }
    if (particle->size > cfg->max_size) {
        particle->size = cfg->max_size;
    }

    a = data->spin + cfg->spin_step;
    data->spin = a;
    if (data->alpha <= 0.0f || timer_tick_short_us(&particle->timer) != 0 ||
        particle->position.x < cfg->minimum[0] || particle->position.y < cfg->minimum[1] || particle->position.z < cfg->minimum[2] ||
        cfg->maximum[0] < particle->position.x || cfg->maximum[1] < particle->position.y || cfg->maximum[2] < particle->position.z) {
        fe_func_003CD250(particle);
    }
}
/* localdecomp:end func_L01_004605C0 */
