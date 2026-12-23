#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/particles/particle_spawn_smoke_puff.h"
#include "vu0.h"

/* localdecomp:start func_L01_00463538 */
#include "vu0.h"
typedef struct {
    u32 velocity0, velocity1;
    u32 color0, color1;
    s16 duration0, duration1, duration2, size0, size1;
} ThreePhaseData;
extern u32 frame_counter;
__asm__(".extern D_L01_001DFB40, 16");
/* EE Timer 0 count register, reset in the first phase. */
extern volatile u32 ee_timer0_count[];
/* Update for particle type 2: runs the fade-in, blend and fade-out phases of
   particle_spawn_three_phase, then frees the particle. */
void particle_three_phase_update(u8 *particle) {
    extern void vec_unpack_biased_bytes(void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void vec3_lerp(void *, void *, void *, f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    ThreePhaseData *phases = (ThreePhaseData *)(particle + 0x20);
    vu0_v4 step, start_velocity, end_velocity;
    f32 remaining;
    if (frame_counter & 1) particle[8]++;
    if (phases->duration0 != 0) {
        ee_timer0_count[0] = 0;
        vec_unpack_biased_bytes(&step, phases);
        vec_add_ab(particle + 0x10, particle + 0x10, &step);
        *(u32 *)(particle + 4) = colour_lerp(phases->color0 & 0xFFFFFF, phases->color0, 1.0f - (f32)*(s16 *)(particle + 0xA) / (f32)phases->duration0);
        *(f32 *)(particle + 0xC) = phases->size0 * 1000;
        if (timer_tick_short(particle + 0xA)) {
            phases->duration0 = 0;
            *(s16 *)(particle + 0xA) = phases->duration1;
        }
    } else if (phases->duration1 != 0) {
        vec_unpack_biased_bytes(&start_velocity, phases);
        vec_unpack_biased_bytes(&end_velocity, &phases->velocity1);
        remaining = (f32)*(s16 *)(particle + 0xA) / (f32)phases->duration1;
        vec3_lerp(&step, &end_velocity, &start_velocity, remaining);
        vec_add_ab(particle + 0x10, particle + 0x10, &step);
        *(f32 *)(particle + 0xC) = ((phases->size0 - phases->size1) * remaining + phases->size1) * 1000.0f;
        *(u32 *)(particle + 4) = colour_lerp(phases->color1, phases->color0, remaining);
        if (timer_tick_short(particle + 0xA)) {
            phases->duration1 = 0;
            *(s16 *)(particle + 0xA) = phases->duration2;
        }
    } else {
        vec_unpack_biased_bytes(&step, &phases->velocity1);
        vec_add_ab(particle + 0x10, particle + 0x10, &step);
        *(u32 *)(particle + 4) = colour_lerp(phases->color1 & 0xFFFFFF, phases->color1, (f32)*(s16 *)(particle + 0xA) / (f32)phases->duration2);
        *(f32 *)(particle + 0xC) = phases->size1 * 1000;
        if (timer_tick_short(particle + 0xA)) particle_free(particle);
    }
}
/* localdecomp:end func_L01_00463538 */

/* localdecomp:start func_L01_004637C0 */
/* Update for particle type 3; does nothing. */
void particle_null_update(void) {

}
/* localdecomp:end func_L01_004637C0 */

/* localdecomp:start func_L01_004637C8 */
typedef int Quad_4637C8 __attribute__((mode(TI)));
typedef struct {
    Quad_4637C8 velocity;          /* 0x20 */
    u32 rgba;                      /* 0x30: the colour it fades from */
    s32 end_rgba;                  /* 0x34 */
    s16 size_growth;               /* 0x38: x 1000 */
    s16 size_base;                 /* 0x3A: x 1000, over its life */
    s32 life_start;                /* 0x3C */
} SmokePuffData;
typedef struct {
    u8 type;                       /* 0x00 */
    s8 flags;                      /* 0x01 */
    u8 texture;                    /* 0x02 */
    u8 render;                     /* 0x03: 0x48 added, 0x44 blended */
    u32 rgba;                      /* 0x04 */
    u8 spin;                       /* 0x08 */
    u8 render2;                    /* 0x09 */
    s16 life;                      /* 0x0A */
    s32 size;                      /* 0x0C */
    Quad_4637C8 position;          /* 0x10 */
    SmokePuffData puff;              /* 0x20 */
} SmokePuffParticle;

extern u8 *particle_smoke_puff_textures[];
/* declared as the file's other blocks declare them */
extern u8 *particle_alloc(s32);
extern u8 func_0013D3E0(void);

/* particle_spawn_smoke_puff: a type 4 particle, a smoke puff at position drifting at velocity,
   growing from base_size to base_size + size_growth (x 1000) over its life and fading from rgba
   to end_rgba; added if added is set, else blended. */
SmokePuffParticle *particle_spawn_smoke_puff(Quad_4637C8 *position, Quad_4637C8 *velocity, u32 rgba, s32 end_rgba,
                                   s32 life, s32 base_size, s32 size_growth, s32 added) {
    SmokePuffParticle *p = (SmokePuffParticle *)particle_alloc(4);

    if (p != 0) {
        SmokePuffData *puff;

        p->position = *position;
        p->render2 = 0xA4;
        p->rgba = rgba;
        p->render = added ? 0x48 : 0x44;
        p->flags = 0;
        p->texture = *particle_smoke_puff_textures[0];
        p->spin = func_0013D3E0();
        puff = &p->puff;
        p->size = 0;
        p->position = *position;
        p->puff.velocity = *velocity;
        p->life = life;
        puff->life_start = life;
        puff->rgba = rgba;
        puff->end_rgba = end_rgba;
        puff->size_growth = size_growth;
        puff->size_base = base_size;
    }
    return p;
}
/* localdecomp:end func_L01_004637C8 */

/* localdecomp:start func_L01_004638C8 */
#include "vu0.h"
extern vu0_v4 D_L01_001D7EA0_004638C8 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D7EA0_004638C8, 0");
/* Update for the smoke puff (type 4): grows it, damps and applies its drift plus a constant
   offset, spins it and blends its color over its life, then frees it. */
void particle_smoke_puff_update(u8 *particle) {
    extern void vec_scale(void *, void *, f32);
    extern s32 func_L01_00447470_004638C8(s32, s32, f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    u8 *vars = particle + 0x20;
    vu0_v4 position;
    *(f32 *)(particle + 0xC) = (*(s16 *)(vars + 0x18) * (*(s32 *)(vars + 0x1C) - *(s16 *)(particle + 0xA)) / *(s32 *)(vars + 0x1C) + *(s16 *)(vars + 0x1A)) * 1000.0f;
    vec_scale(vars, vars, 0.976f);
    vec_add_ba(particle + 0x10, particle + 0x10, vars);
    {
        vu0_q a, b;
        __asm__("lqc2 %1, %4\n\tlqc2 %0, %5\n\tvadd.xyz %1, %1, %0\n\tsqc2 %1, %2\n\tsqc2 %1, %3"
                : "=&j"(a), "=&j"(b), "=m"(*(vu0_v4 *)(particle + 0x10)), "=m"(position)
                : "m"(*(vu0_v4 *)(particle + 0x10)), "m"(D_L01_001D7EA0_004638C8));
    }
    particle[8]++;
    *(s32 *)(particle + 4) = func_L01_00447470_004638C8(*(s32 *)(vars + 0x14), *(s32 *)(vars + 0x10), (f32)*(s16 *)(particle + 0xA) / (f32)*(s32 *)(vars + 0x1C));
    if (timer_tick_short(particle + 0xA)) particle_free(particle);
}
/* localdecomp:end func_L01_004638C8 */

LINKER_REMNANT("asm/levels", func_L01_004639C0);

/* localdecomp:start func_L01_004639C8 */
extern s32 timer_tick(void *);
extern void vec_copy_unless_flag(void *, void *);
/* Update for particle type 5: grows it and fades it out over its last 5 frames, then frees it. */
void particle_grow_fade_platform_update(u8 *particle) {
    u8 *vars = particle + 0x20;
    s32 frames_left;

    if (timer_tick(vars) != 0) {
        particle_free(particle);
        return;
    }
    vec_copy_unless_flag(particle + 0x10, particle + 0x10);
    *(f32 *)(particle + 0xC) = *(f32 *)(particle + 0xC) + *(f32 *)(vars + 4);
    frames_left = *(s32 *)(particle + 0x20);
    if (frames_left < 5) {
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | (u32)((frames_left * 127) / 5) << 24;
    }
}
/* localdecomp:end func_L01_004639C8 */

LINKER_REMNANT("asm/levels", func_L01_00463A68);

/* localdecomp:start func_L01_00463A70 */
typedef struct {
    f32 force[4];
    f32 minimum[4];
    f32 maximum[4];
    f32 sizeStep, spinStep, alphaStep, bounce, damping;
    f32 alphaMin, alphaMax;
    f32 colorStep[3], colorMin[3], colorMax[3];
    s32 flags;
    f32 sizeMin, sizeMax;
    u8 *owner;
} ParticleMotionConfig;
typedef struct {
    f32 velocity[3];
    ParticleMotionConfig *config;
    f32 alpha, spin;
    u8 frac[3], dir;
} ConfiguredMotion;
typedef struct {
    u8 type[4];
    s32 color;
    u8 spin, mode;
    s16 life;
    f32 size;
    f32 pos[4];
    ConfiguredMotion m;
} ConfiguredParticle;
extern u8 coll_result[];

/* Effect particle step: move (bouncing off the collision when the config asks), cycle the colour and alpha
 * between their limits, grow and spin. Each colour channel is a 16-bit fraction: the high byte lives in the
 * packed colour, the low byte in frac[], so red is scaled up by 256 and blue down by 256 to line up. */
void particle_configured_update(ConfiguredParticle *particle) {
    extern s32 coll_line(void *, void *, s32, void *, s32);
    extern void vec_remove_axis_component(void *, void *, void *, f32);
    extern void vec_set_length(void *, void *, f32);
    extern void matrix_from_angles(void *, void *);
    extern void vec4_transform(void *, void *, void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    f32 pos[4];
    f32 hit[4];
    f32 tmp[4];
    f32 off[4];
    f32 mat[16];
    ConfiguredMotion *motion = &particle->m;
    ParticleMotionConfig *cfg = motion->config;
    f32 r, g, b, new_size, new_spin;

    pos[0] = particle->pos[0] + motion->velocity[0];
    pos[1] = particle->pos[1] + motion->velocity[1];
    pos[2] = particle->pos[2] + motion->velocity[2];

    if ((cfg->flags & 1) && coll_line(particle->pos, pos, 4, particle, 0) != 0) {
        tmp[0] = motion->velocity[0];
        tmp[1] = motion->velocity[1];
        tmp[2] = motion->velocity[2];
        vec_remove_axis_component(hit, tmp, coll_result + 0x40, cfg->bounce);
        motion->velocity[0] = hit[0];
        motion->velocity[1] = hit[1];
        motion->velocity[2] = hit[2];
        vec_set_length(off, coll_result + 0x40, 0.055f);
        vec_add_ab(particle->pos, coll_result + 0x20, off);
    } else {
        *(vu0_q *)particle->pos = *(vu0_q *)pos;
    }

    if (cfg->flags & 2) {
        r = (f32)(((particle->color & 0xFF) * 256) | motion->frac[0]) / 65535.0f;
        g = (f32)((particle->color & 0xFF00) | motion->frac[1]) / 65535.0f;
        b = (f32)(((particle->color & 0xFF0000) / 256) | motion->frac[2]) / 65535.0f;
        if (motion->dir & 0x10) {
            r = r - cfg->colorStep[0] * 1.2f;
        } else {
            r = r + cfg->colorStep[0] * 1.2f;
        }
        if (motion->dir & 0x20) {
            g = g - cfg->colorStep[1] * 1.2f;
        } else {
            g = g + cfg->colorStep[1] * 1.2f;
        }
        if (motion->dir & 0x40) {
            b = b - cfg->colorStep[2] * 1.2f;
        } else {
            b = b + cfg->colorStep[2] * 1.2f;
        }
        if (cfg->colorMax[0] < r) {
            r = cfg->colorMax[0];
            if (cfg->flags & 0x100) motion->dir ^= 0x10;
        }
        if (r < cfg->colorMin[0]) {
            r = cfg->colorMin[0];
            if (cfg->flags & 0x10) motion->dir ^= 0x10;
        }
        if (cfg->colorMax[1] < g) {
            g = cfg->colorMax[1];
            if (cfg->flags & 0x200) motion->dir ^= 0x20;
        }
        if (g < cfg->colorMin[1]) {
            g = cfg->colorMin[1];
            if (cfg->flags & 0x20) motion->dir ^= 0x20;
        }
        if (cfg->colorMax[2] < b) {
            b = cfg->colorMax[2];
            if (cfg->flags & 0x400) motion->dir ^= 0x40;
        }
        if (b < cfg->colorMin[2]) {
            b = cfg->colorMin[2];
            if (cfg->flags & 0x40) motion->dir ^= 0x40;
        }
        motion->frac[0] = (s32)(r * 65535.0f) % 256;
        motion->frac[1] = (s32)(g * 65535.0f) % 256;
        motion->frac[2] = (s32)(b * 65535.0f) % 256;
        particle->color = ((s32)(r * 255.0f) & 0xFF) | (((s32)(g * 255.0f) & 0xFF) << 8) |
                   (((s32)(b * 255.0f) & 0xFF) << 16) | ((s32)(motion->alpha * 255.0f) << 24);
    } else if (cfg->flags & 4) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(motion->alpha * 255.0f) << 24);
    }

    if (cfg->flags & 4) {
        if (motion->dir & 0x80) {
            motion->alpha = motion->alpha - cfg->alphaStep * 1.2f;
        } else {
            motion->alpha = motion->alpha + cfg->alphaStep * 1.2f;
        }
        if (motion->alpha > cfg->alphaMax) {
            motion->alpha = cfg->alphaMax;
            if (cfg->flags & 0x800) motion->dir ^= 0x80;
        }
        if (motion->alpha < cfg->alphaMin) {
            motion->alpha = cfg->alphaMin;
            if (cfg->flags & 0x80) motion->dir ^= 0x80;
        }
    }

    particle->spin = (s32)(motion->spin * 255.0f);

    if (cfg->flags & 8) {
        pos[0] = motion->velocity[0];
        pos[1] = motion->velocity[1];
        pos[2] = motion->velocity[2];
        if (cfg->flags & 0x8000) {
            matrix_from_angles(mat, cfg->owner + 0xF0);
            vec4_transform(hit, cfg, mat);
        } else {
            *(vu0_q *)hit = *(vu0_q *)cfg;
        }
        vec_add_ab(pos, pos, hit);
        clamp_vector_length(pos, pos, cfg->damping);
        motion->velocity[0] = pos[0];
        motion->velocity[1] = pos[1];
        motion->velocity[2] = pos[2];
    }

    new_size = particle->size + cfg->sizeStep * 1.2f;
    particle->size = new_size;
    if (new_size < cfg->sizeMin) {
        particle->size = cfg->sizeMin;
    }
    if (particle->size > cfg->sizeMax) {
        particle->size = cfg->sizeMax;
    }

    new_spin = motion->spin + cfg->spinStep * 1.2f;
    motion->spin = new_spin;
    if (motion->alpha <= 0.0f || timer_tick_short((u8 *)&particle->life) != 0 ||
        particle->pos[0] < cfg->minimum[0] || particle->pos[1] < cfg->minimum[1] || particle->pos[2] < cfg->minimum[2] ||
        cfg->maximum[0] < particle->pos[0] || cfg->maximum[1] < particle->pos[1] || cfg->maximum[2] < particle->pos[2]) {
        particle_free((u8 *)particle);
    }
}
/* localdecomp:end func_L01_00463A70 */

/* localdecomp:start func_L01_00464178 */
extern s32 timer_tick(void *);

/* Update for particle type 7: grows it and fades it out over its last 5 frames, then frees it. */
void particle_grow_fade_update(u8 *particle) {
    u8 *vars = particle + 0x20;

    if (timer_tick(vars) != 0) {
        particle_free(particle);
        return;
    }
    *(f32 *)(particle + 0xC) += *(f32 *)(vars + 4);
    if (*(s32 *)(particle + 0x20) < 5) {
        *(u32 *)(particle + 4) = (*(u32 *)(particle + 4) & 0xFFFFFF) | ((*(s32 *)(particle + 0x20) * 127 / 5) << 24);
    }
}
/* localdecomp:end func_L01_00464178 */

/* localdecomp:start func_L01_00464210 */
typedef int Quad_00464210 __attribute__((mode(TI)));
typedef struct {
    Quad_00464210 velocity;
    s32 start_color, end_color, life;
    f32 size_step;
} AnimatedPuffData;
extern u8 *particle_animated_puff_textures[];
/* Spawns an additive type 8 particle that drifts at velocity, grows by growth over its life and
   blends from start_color to end_color. Does nothing for a life of 0. */
void particle_spawn_animated_puff(Quad_00464210 *position, Quad_00464210 *velocity, s32 start_color, s32 end_color, s32 life, f32 growth)
{
    extern u8 *particle_alloc(s32);
    u8 *particle;
    AnimatedPuffData *vars;
    if (life == 0) return;
    particle = particle_alloc(8);
    if (particle != 0) {
        *(Quad_00464210 *)(particle + 0x10) = *position;
        *(s32 *)(particle + 4) = start_color;
        particle[1] = 0;
        *(s32 *)(particle + 0xC) = 0;
        particle[9] = 0xA4;
        particle[3] = 0x48;
        particle[8] = 0;
        particle[2] = *particle_animated_puff_textures[0];
        vars = (AnimatedPuffData *)(particle + 0x20);
        vars->velocity = *velocity;
        *(s16 *)(particle + 0xA) = life;
        vars->life = life;
        vars->size_step = growth / life;
        vars->start_color = start_color;
        vars->end_color = end_color;
    }
}
/* localdecomp:end func_L01_00464210 */

/* localdecomp:start func_L01_004642F0 */
#include "vu0.h"
extern u8 *particle_animated_puff_textures[];
/* Update for particle type 8: moves and grows it, blends its color, fades it over the last 5
   frames and steps through 10 texture frames. */
void particle_animated_puff_update(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern u32 colour_lerp(u32, u32, f32);
    u8 *vars = particle + 0x20;
    u32 color;
    s32 frames_left;
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    if (timer_tick_short(particle + 0xA)) {
        particle_free(particle);
    } else {
        *(f32 *)(particle + 0xC) += *(f32 *)(vars + 0x1C);
        color = colour_lerp(*(u32 *)(vars + 0x14), *(u32 *)(vars + 0x10),
                             (f32)*(s16 *)(particle + 0xA) / (f32)*(s32 *)(vars + 0x18));
        *(u32 *)(particle + 4) = color;
        frames_left = *(s16 *)(particle + 0xA);
        if (frames_left < 5) {
            *(u32 *)(particle + 4) = (color & 0xFFFFFF) | ((frames_left * (s32)(color >> 24) / 5) << 24);
        }
        particle[2] = particle_animated_puff_textures[0][(*(s32 *)(vars + 0x18) - *(s16 *)(particle + 0xA)) * 10 / *(s32 *)(vars + 0x18)];
    }
}
/* localdecomp:end func_L01_004642F0 */

LINKER_REMNANT("asm/levels", func_L01_004643F8);

/* localdecomp:start func_L01_00464400 */
__asm__(".extern D_L01_001D7EB4, 4");
extern s32 particle_gray_fade_period __attribute__((section(".sdata")));
/* Update for particle type 9: spins it and fades its alpha in over the first quarter of the
   countdown period and out over the last quarter, in gray. */
void particle_gray_fade_update(u8 *particle) {
    extern s32 timer_tick(void *);
    extern void particle_free(u8 *);
    extern f32 angle_add(f32, f32);
    u8 *vars = particle + 0x20;
    s32 scaled_frames, period, alpha;
    f32 angle;
    if (timer_tick(vars)) {
        particle_free(particle);
        return;
    }
    angle = angle_add(*(f32 *)(vars + 0xC), *(f32 *)(vars + 8));
    *(f32 *)(vars + 0xC) = angle;
    particle[8] = (s32)(angle * 128.0f / 3.1415927f) - 128;
    scaled_frames = particle_gray_fade_period * 5 + 2;
    period = scaled_frames / 6;
    if (*(s32 *)(particle + 0x20) > period * 3 / 4) {
        alpha = *(s32 *)(vars + 0x10) * (period - *(s32 *)(particle + 0x20)) / (scaled_frames / 24);
    } else if (*(s32 *)(particle + 0x20) < scaled_frames / 24) {
        alpha = *(s32 *)(vars + 0x10) * *(s32 *)(particle + 0x20) / (scaled_frames / 24);
    } else {
        alpha = *(s32 *)(vars + 0x10);
    }
    *(u32 *)(particle + 4) = (alpha << 24) + (particle[3] == 0x48 ? 0x4F4F4F : 0x7F7F7F);
}
/* localdecomp:end func_L01_00464400 */

LINKER_REMNANT("asm/levels", func_L01_00464550);

/* localdecomp:start func_L01_00464558 */
#include "vu0.h"
/* Update for particle type 10: moves it with drag, grows it, raises its blue channel and lowers
   its alpha, and frees it when faded or expired. */
void particle_blue_shift_update(u8 *particle)
{
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern void vec_scale(void *, void *, f32);
    u8 *vars=particle+0x20;
    *(f32 *)(vars+0x1C) += -0.04800000041723251f;
    if (*(f32 *)(vars+0x1C)<=0.0f || timer_tick_short(particle+0xA)) {
        particle_free(particle);
    } else {
        *(f32 *)(particle+0xC) += 14400.0009765625f;
        if (*(f32 *)(vars+0x18)<0.225f) {
            *(f32 *)(vars+0x18) += 0.058080002665519714f;
        }
        *(u32 *)(particle+4) = (*(u32 *)(particle+4) & 0xFFFF) |
            (((s32)(*(f32 *)(vars+0x18)*255.0f) & 255)<<16) |
            ((s32)(*(f32 *)(vars+0x1C)*255.0f)<<24);
        vec_add_ab(particle+0x10,particle+0x10,particle+0x20);
        vec_scale(vars,vars,0.88f);
        particle[8]--;
    }
}
/* localdecomp:end func_L01_00464558 */

/* localdecomp:start func_L01_00464690 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005C6E90;

typedef struct {
    V_005C6E90 v;
    s32 color;
    s32 endcolor;
    u8 spin;
    u8 flags;
    u8 generation;
    u8 life;
    f32 size;
} Q_005C6E90;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 color;
    u8 f8;
    u8 f9;
    s16 life;
    f32 fC;
    V_005C6E90 pos;
    Q_005C6E90 q;
} P_005C6E90;

extern f32 frame_load_ratio_l01_00464690;
extern f32 frame_load;
extern u8 *D_L01_002210C4_00464690[];
extern s32 rand_below_00464690(s32);
extern void *particle_alloc_00464690(s32);
extern s32 func_0013D3E0_00464690(void);
extern f32 rand_range_00464690(f32, f32);
extern void vec_set_length_00464690(void *, void *, f32);

/* from rac2-decomp's func_002BBCB0 */
/* Spawns a type 11 fireball at pos with vel plus a random kick of length jitter, blending from
   color to endcolor. Returns 0 when life is 0 or when the load measures are high and a random
   roll drops it. */
void *particle_spawn_fireball(V_005C6E90 *pos, V_005C6E90 *vel, s32 color, s32 endcolor, s32 life, s32 spin_rate,
                        s32 generation, f32 size, f32 jitter, s32 flags) {
    P_005C6E90 *particle;
    Q_005C6E90 *vars;
    V_005C6E90 kick;
    V_005C6E90 random;

    if (life == 0) {
        return 0;
    }
    if ((0.85f < frame_load_ratio_l01_00464690 || 0.85f < frame_load) && rand_below_00464690(3) == 0) {
        return 0;
    }
    if ((0.9f < frame_load_ratio_l01_00464690 || 0.9f < frame_load) && rand_below_00464690(2) == 0) {
        return 0;
    }
    if ((1.0f < frame_load_ratio_l01_00464690 || 1.0f < frame_load) && rand_below_00464690(1) == 0) {
        return 0;
    }
    particle = particle_alloc_00464690(0xB);
    if (particle != 0) {
        particle->pos = *pos;
        particle->color = color;
        particle->f9 = 0xA4;
        particle->f3 = rand_below_00464690(100) < 20 ? 0x44 : 0x48;
        particle->f1 = 0;
        particle->fC = 0;
        particle->f8 = func_0013D3E0_00464690();
        particle->f2 = *D_L01_002210C4_00464690[0];
        vars = &particle->q;
        random = (V_005C6E90){0};
        random.x = rand_range_00464690(-1.0f, 1.0f);
        random.y = rand_range_00464690(-1.0f, 1.0f);
        random.z = rand_range_00464690(-1.0f, 1.0f);
        kick = random;
        vec_set_length_00464690(&kick, &kick, jitter);
        vec_add_ab(&vars->v, vel, &kick);
        vars->v.w = jitter * 0.75f;
        particle->life = life;
        vars->life = life;
        vars->spin = spin_rate;
        vars->size = size;
        vars->color = color;
        vars->endcolor = endcolor;
        vars->generation = generation;
        vars->flags = flags;
    }
    return particle;
}
/* localdecomp:end func_L01_00464690 */

/* localdecomp:start func_L01_00464910 */
typedef struct {
    vu0_v4 velocity;
    u32 color0, color1;
    u8 spin, flags, generation, duration;
    f32 endsize;
} FireballData;
typedef struct {
    u8 type, flags, texture, render;
    u32 color;
    u8 spin, render2;
    s16 life;
    f32 size;
    vu0_v4 position;
    FireballData vars;
} FireballParticle;
extern vu0_v4 camera_position;
__asm__(".extern D_L01_001DFB4C, 16");
extern f32 frame_load_ratio_l01;
/* Update for the fireball (type 11): moves it with drag, sizes it on a curve and shrinks it near
   the camera, splits off children at 85% of its life, then turns into longer-lived smoke before
   being freed. */
void particle_fireball_update(u8 *particle) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_fireball_00464910(void *, void *, u32, u32, s32, s32, s32, f32, s32, f32);
    extern f32 vec_distance(void *, void *);
    extern u32 colour_lerp(u32, u32, f32);
    extern void fast_subtract_rotations_cf(void *);
    extern void vec_set_length(void *, void *, f32);
    FireballParticle *p = (FireballParticle *)particle;
    FireballData *vars = &p->vars;
    s32 i, fade_mark, fade_frames;
    u8 *life_pointer;
    u8 *spin_pointer;
    f32 a, b, c, elapsed, root1, root0, discriminant, camera_distance;
    p->spin++;
    if (((vars->flags ^ 1) & 1)) {
        __asm__("lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "+m"(p->position) : "m"(vars->velocity) : "vf1", "vf2");
        if (vars->flags & 4) vars->velocity.z += 0.00392000004649f;
        vec_scale(vars, vars, (vars->flags & 2) ? 0.6f : 0.8f);
        spin_pointer = &vars->spin;
        life_pointer = (u8 *)&p->life;
        if (p->life == (s32)(vars->duration * 0.85f) && vars->generation < 2 && !(vars->flags & 4)) {
            vu0_v4 *position = &p->position;
            for (i = 4; i >= 0; i--) {
                s32 life, spin;
                f32 scale, size;
                u8 flags;
                life = (s32)(vars->duration * rand_range(0.9f, 1.1f));
                spin = vars->spin;
                scale = rand_range(0.85f, 1.0f);
                size = vars->endsize;
                flags = vars->flags;
                particle_spawn_fireball_00464910(position, vars, vars->color0, vars->color1, life, spin,
                    vars->generation + 1, size, flags, vars->velocity.w * scale);
            }
        }
        if (!(vars->flags & 4)) {
            f32 size = vars->endsize;
            f32 duration = vars->duration;
            b = (duration * 8.0f - duration * 3.0f * size) / ((size * 8.0f) * size + size * 8.0f);
            a = (duration * 3.0f + b * 8.0f * size) / (size * -8.0f);
            elapsed = duration - p->life;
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
        if (vars->flags & 2) {
            p->color = colour_lerp(vars->color0, 0x0FFFFFFF, (f32)p->life / (f32)vars->duration);
        } else {
            p->color = colour_lerp(vars->color1, vars->color0, (f32)p->life / (f32)vars->duration);
        }
        fast_subtract_rotations_cf(spin_pointer);
        if (timer_tick_short(life_pointer)) {
            if (vars->flags & 2) {
                s32 duration = vars->duration * 3;
                p->life = duration;
                vars->duration = duration;
                vars->flags = (vars->flags & ~2) | 4;
                vec_set_length(vars, vars, vars->velocity.w * rand_range(1.6f, 2.0f));
            } else {
                s32 life;
                vars->color0 = vars->color1;
                vars->color1 = p->render == 0x48 ? 0 : 0x0F2F3F3F;
                vars->flags |= 1;
                life = rand_int(vars->duration * 2, vars->duration * 3);
                if (vars->flags & 8) life *= 5;
                vars->duration = life;
                p->life = (u8)life;
            }
        }
    } else {
        fade_mark = (s32)(vars->duration * 0.75f) + 1;
        fade_frames = (s32)(vars->duration * 0.25f) + 1;
        vars->velocity.z += 0.0012f;
        vec_add_ab(&p->position, &p->position, &vars->velocity);
        vec_scale(vars, vars, 0.9800000190734863f);
        if (fade_mark < p->life) {
            p->color = colour_lerp(vars->color1, vars->color0, (f32)(p->life - fade_mark) / (f32)fade_frames);
        } else if (p->render == 0x48) {
            p->life = 0;
        } else {
            p->color = (p->color & 0xFFFFFF) | ((p->life * 15 / fade_mark) << 24);
        }
        life_pointer = (u8 *)&p->life;
        if (frame_load_ratio_l01 > 1.0f) timer_tick_short(life_pointer);
        if (timer_tick_short(life_pointer)) particle_free(particle);
    }
}
/* localdecomp:end func_L01_00464910 */

/* localdecomp:start func_L01_00464EC8 */
typedef int Q_00464EC8 __attribute__((mode(TI)));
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
u8 *particle_spawn_tuned_puff(Q_00464EC8 *pos, Q_00464EC8 *vel, u8 flags, f32 size) {
    extern u8 *func_L01_004618E8(s32, s32);
    extern f32 rand_range(f32, f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range_signed(f32, f32);
    u8 *particle = func_L01_004618E8(12, 0);
    u8 *vars;
    if (particle) {
        *(Q_00464EC8 *)(particle + 0x10) = *pos;
        vars = particle + 0x20;
        *(Q_00464EC8 *)(particle + 0x20) = *vel;
        if (flags & 1) {
            f32 one = 1.0f, zero = 0.0f;
            f32 start_size = tuned_puff_add_start_size;
            f32 min_life = (f32)tuned_puff_add_min_life;
            f32 max_life = (f32)tuned_puff_add_max_life;
            *(u32 *)(particle + 4) = tuned_puff_add_start_colour_a;
            *(f32 *)(particle + 0xC) = start_size * 210000.0f;
            *(s16 *)(particle + 0xA) = (rand_range(min_life, max_life) * 5.0f + 2.0f) / 6.0f;
            *(u32 *)(vars + 0x14) = colour_lerp(tuned_puff_add_start_colour_a, tuned_puff_add_start_colour_b, rand_range(zero, one));
            *(u32 *)(vars + 0x18) = colour_lerp(tuned_puff_add_end_colour_a, tuned_puff_add_end_colour_b, rand_range(zero, one));
            {
                u8 texture = particle_tuned_puff_add_textures[0][0];
                particle[3] = 0x48;
                particle[2] = texture;
            }
        } else {
            f32 zero = 0.0f, one = 1.0f;
            f32 start_size = tuned_puff_blend_start_size;
            f32 min_life = (f32)tuned_puff_blend_min_life;
            f32 max_life = (f32)tuned_puff_blend_max_life;
            *(u32 *)(particle + 4) = tuned_puff_blend_start_colour_a;
            *(f32 *)(particle + 0xC) = start_size * 210000.0f;
            *(s16 *)(particle + 0xA) = (rand_range(min_life, max_life) * 5.0f + 2.0f) / 6.0f;
            *(u32 *)(vars + 0x14) = colour_lerp(tuned_puff_blend_start_colour_a, tuned_puff_blend_start_colour_b, rand_range(zero, one));
            *(u32 *)(vars + 0x18) = colour_lerp(tuned_puff_blend_end_colour_a, tuned_puff_blend_end_colour_b, rand_range(zero, one));
            {
                u8 texture = particle_split_smoke_textures[0][rand_below(8)];
                particle[3] = 0x44;
                particle[2] = texture;
            }
        }
        particle[1] = 0;
        particle[9] = 0x44;
        particle[8] = rand_below(255);
        vars[0x1E] = rand_range_signed(1.0f, 4.0f);
        *(f32 *)(vars + 0x10) = size;
        vars[0x1F] = flags;
        if (flags & 4) *(s16 *)(particle + 0xA) /= 2;
        vars[0x1D] = particle[0xA];
    }
    return particle;
}
/* localdecomp:end func_L01_00464EC8 */

/* localdecomp:start func_L01_00465168 */
#include "vu0.h"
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
void particle_tuned_puff_update(u8 *particle) {
    extern f32 vec_length(void *);
    extern void approach_eased(void *, f32 *, f32, f32, f32, f32);
    extern void vec_set_length(f32 *, f32 *, f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    u8 *vars = particle + 0x20;
    f32 drag;
    register f32 remaining;
    particle[8] += vars[0x1E];
    vec_add_ab(particle + 0x10, particle + 0x10, vars);
    drag = -vec_length(vars);
    approach_eased(particle + 0x30, &drag, 0.0f, 0.0f, tuned_puff_drag * 0.0004000000189989805f, drag);
    vec_set_length((f32 *)vars, (f32 *)vars, -drag);
    *(f32 *)(particle + 0x18) += tuned_puff_rise * 0.020000001415610313f;
    remaining = (f32)*(s16 *)(particle + 0xA) / (f32)vars[0x1D];
    if (vars[0x1F] & 1) {
        f32 start = tuned_puff_add_end_size;
        f32 end = tuned_puff_add_start_size;
        *(f32 *)(particle + 0xC) = ((end - start) * remaining + start) * 210000.0f;
    } else {
        f32 start = tuned_puff_blend_end_size;
        f32 end = tuned_puff_blend_start_size;
        *(f32 *)(particle + 0xC) = ((end - start) * remaining + start) * 210000.0f;
    }
    *(u32 *)(particle + 4) = colour_lerp(*(u32 *)(vars + 0x18), *(u32 *)(vars + 0x14), remaining);
    if (*(s16 *)(particle + 0xA) < 12) {
        *(u32 *)(particle + 4) = colour_lerp(*(u32 *)(particle + 4) & 0xFFFFFF, *(u32 *)(particle + 4), *(s16 *)(particle + 0xA) * 0.125f);
    }
    if (*(f32 *)(particle + 0x10) < 2.0f || *(f32 *)(particle + 0x10) > 1021.0f ||
        *(f32 *)(particle + 0x14) < 2.0f || *(f32 *)(particle + 0x14) > 1021.0f ||
        *(f32 *)(particle + 0x18) < 2.0f || *(f32 *)(particle + 0x18) > 1021.0f || timer_tick_short(particle + 0xA)) {
        particle_free(particle);
    } else if (*(f32 *)(vars + 0x10) < 0.009999999776482582f) {
        (*(s16 *)(particle + 0xA))--;
    }
}
/* localdecomp:end func_L01_00465168 */

/* localdecomp:start func_L01_004653B8 */
typedef int Q_004653B8 __attribute__((mode(TI)));
extern u8 *particle_dust_textures[];
/* Spawns a type 13 particle scattered around pos, with a random spin direction and a random
   per-frame size factor between low and high. */
u8 *particle_spawn_dust(Q_004653B8 *pos, s32 spin_step, s32 color, f32 jitter, f32 min_growth, f32 max_growth, f32 rise_speed, f32 size) {
    extern u8 *particle_alloc(s32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern f32 rand_range(f32, f32);
    u8 *particle = particle_alloc(13);
    if (particle != 0) {
        u8 *vars;
        *(Q_004653B8 *)(particle + 0x10) = *pos;
        particle[9] = 0x44;
        particle[3] = 0x48;
        *(f32 *)(particle + 0xC) = size;
        *(s32 *)(particle + 4) = color;
        particle[1] = 0;
        particle[8] = 0;
        particle[2] = *particle_dust_textures[0];
        vars = particle + 0x20;
        *(f32 *)(particle + 0x10) += rand_range_signed(0.0f, jitter);
        *(f32 *)(particle + 0x14) += rand_range_signed(0.0f, jitter);
        *(f32 *)(particle + 0x18) += rand_range_signed(0.0f, jitter);
        *(s16 *)(particle + 0xA) = 8;
        *(s32 *)(vars + 4) = 0;
        if (rand_below(2)) *(s32 *)(vars + 8) = spin_step;
        else *(s32 *)(vars + 8) = -spin_step;
        *(s32 *)(vars + 0x14) = color & 0xFFFFFF;
        *(f32 *)(vars + 0xC) = rand_range(min_growth, max_growth);
        *(f32 *)(vars + 0x10) = rise_speed;
    }
    return particle;
}
/* localdecomp:end func_L01_004653B8 */

/* localdecomp:start func_L01_00465520 */
/* Update for particle type 13: spins, rises and resizes it, fading in for 8 frames and then out
   over 25. */
void particle_dust_update(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    u8 *vars = particle + 0x20;
    particle[8] += vars[8];
    *(f32 *)(particle + 0x18) += *(f32 *)(vars + 0x10);
    *(f32 *)(particle + 0xC) *= *(f32 *)(vars + 0xC);
    if (*(s32 *)(vars + 4) == 0) {
        if (timer_tick_short(particle + 0xA)) {
            *(s32 *)(vars + 4) = 1;
            *(s16 *)(particle + 0xA) = 25;
            *(u32 *)(particle + 4) = *(u32 *)(vars + 0x14) | 0x7F000000;
        } else {
            *(u32 *)(particle + 4) = (((s32)((8 - *(s16 *)(particle + 0xA)) * 12.0f) + 32) << 24) | *(u32 *)(vars + 0x14);
        }
    } else {
        if (timer_tick_short(particle + 0xA)) {
            particle_free(particle);
            return;
        }
        *(u32 *)(particle + 4) = ((s32)(*(s16 *)(particle + 0xA) * 5.08f) << 24) | *(u32 *)(vars + 0x14);
    }
}
/* localdecomp:end func_L01_00465520 */

LINKER_REMNANT("asm/levels", func_L01_00465648);

/* localdecomp:start func_L01_00465650 */
#include "vu0.h"
extern vu0_v4 camera_position;
/* Update for particle type 14: while its phase is 0 it sits just in front of the moby it
   follows, towards the camera; afterwards it fades out and is freed. */
void particle_moby_front_glow_update(u8 *particle) {
    extern s32 timer_tick_short(u8 *);
    extern void particle_free(u8 *);
    extern void vec_set_length(void *, void *, f32);
    u8 *vars = particle + 0x20;
    vu0_v4 to_camera;
    particle[8] += vars[0];
    if (*(s32 *)(vars + 4) == 0) {
        *(vu0_q *)(particle + 0x10) = *(vu0_q *)(*(u8 **)(vars + 8) + 0x10);
        vec_sub_ba(&to_camera, &camera_position, particle + 0x10);
        vec_set_length(&to_camera, &to_camera, 0.01f);
        vec_add_ab(particle + 0x10, particle + 0x10, &to_camera);
    } else if (timer_tick_short(particle + 0xA)) {
        particle_free(particle);
    } else {
        *(s32 *)(particle + 4) = ((s32)(*(s16 *)(particle + 0xA) * 25.4f) << 24) | 0xFFFFFF;
    }
}
/* localdecomp:end func_L01_00465650 */
