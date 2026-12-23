#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_00463A70 (src/levels/shared/L01_00463538.c): the colour, alpha, size and
 * spin steps are added as they are; PAL scales each by 1.2 for its 50 Hz frame */
/* localdecomp:start func_L01_004605C0 */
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
extern u8 coll_result_us[];

/* Effect particle step: move (bouncing off the collision when the config asks), cycle the colour and alpha
 * between their limits, grow and spin. Each colour channel is a 16-bit fraction: the high byte lives in the
 * packed colour, the low byte in frac[], so red is scaled up by 256 and blue down by 256 to line up. */
void particle_configured_update_us(ConfiguredParticle *p) {
    extern s32 fe_func_003D3CB0(void *, void *, s32, void *, s32);
    extern void vec_remove_axis_component(void *, void *, void *, f32);
    extern void fe_func_0038CF68(void *, void *, f32);
    extern void fe_func_0038D328(void *, void *);
    extern void fe_func_0038D028(void *, void *, void *);
    extern void clamp_vector_length(void *, void *, f32);
    extern s32 fe_func_0038CB00(u8 *);
    extern void fe_func_003CD250(u8 *);
    f32 pos[4];
    f32 hit[4];
    f32 tmp[4];
    f32 off[4];
    f32 mat[16];
    ConfiguredMotion *v = &p->m;
    ParticleMotionConfig *cfg = v->config;
    f32 r, g, b, k, a;

    pos[0] = p->pos[0] + v->velocity[0];
    pos[1] = p->pos[1] + v->velocity[1];
    pos[2] = p->pos[2] + v->velocity[2];

    if ((cfg->flags & 1) && fe_func_003D3CB0(p->pos, pos, 4, p, 0) != 0) {
        tmp[0] = v->velocity[0];
        tmp[1] = v->velocity[1];
        tmp[2] = v->velocity[2];
        vec_remove_axis_component(hit, tmp, coll_result_us + 0x40, cfg->bounce);
        v->velocity[0] = hit[0];
        v->velocity[1] = hit[1];
        v->velocity[2] = hit[2];
        fe_func_0038CF68(off, coll_result_us + 0x40, 0.055f);
        vec_add_ab(p->pos, coll_result_us + 0x20, off);
    } else {
        *(vu0_q *)p->pos = *(vu0_q *)pos;
    }

    if (cfg->flags & 2) {
        r = (f32)(((p->color & 0xFF) * 256) | v->frac[0]) / 65535.0f;
        g = (f32)((p->color & 0xFF00) | v->frac[1]) / 65535.0f;
        b = (f32)(((p->color & 0xFF0000) / 256) | v->frac[2]) / 65535.0f;
        if (v->dir & 0x10) {
            r = r - cfg->colorStep[0];
        } else {
            r = r + cfg->colorStep[0];
        }
        if (v->dir & 0x20) {
            g = g - cfg->colorStep[1];
        } else {
            g = g + cfg->colorStep[1];
        }
        if (v->dir & 0x40) {
            b = b - cfg->colorStep[2];
        } else {
            b = b + cfg->colorStep[2];
        }
        if (cfg->colorMax[0] < r) {
            r = cfg->colorMax[0];
            if (cfg->flags & 0x100) v->dir ^= 0x10;
        }
        if (r < cfg->colorMin[0]) {
            r = cfg->colorMin[0];
            if (cfg->flags & 0x10) v->dir ^= 0x10;
        }
        if (cfg->colorMax[1] < g) {
            g = cfg->colorMax[1];
            if (cfg->flags & 0x200) v->dir ^= 0x20;
        }
        if (g < cfg->colorMin[1]) {
            g = cfg->colorMin[1];
            if (cfg->flags & 0x20) v->dir ^= 0x20;
        }
        if (cfg->colorMax[2] < b) {
            b = cfg->colorMax[2];
            if (cfg->flags & 0x400) v->dir ^= 0x40;
        }
        if (b < cfg->colorMin[2]) {
            b = cfg->colorMin[2];
            if (cfg->flags & 0x40) v->dir ^= 0x40;
        }
        v->frac[0] = (s32)(r * 65535.0f) % 256;
        v->frac[1] = (s32)(g * 65535.0f) % 256;
        v->frac[2] = (s32)(b * 65535.0f) % 256;
        p->color = ((s32)(r * 255.0f) & 0xFF) | (((s32)(g * 255.0f) & 0xFF) << 8) |
                   (((s32)(b * 255.0f) & 0xFF) << 16) | ((s32)(v->alpha * 255.0f) << 24);
    } else if (cfg->flags & 4) {
        p->color = (p->color & 0xFFFFFF) | ((s32)(v->alpha * 255.0f) << 24);
    }

    if (cfg->flags & 4) {
        if (v->dir & 0x80) {
            v->alpha = v->alpha - cfg->alphaStep;
        } else {
            v->alpha = v->alpha + cfg->alphaStep;
        }
        if (v->alpha > cfg->alphaMax) {
            v->alpha = cfg->alphaMax;
            if (cfg->flags & 0x800) v->dir ^= 0x80;
        }
        if (v->alpha < cfg->alphaMin) {
            v->alpha = cfg->alphaMin;
            if (cfg->flags & 0x80) v->dir ^= 0x80;
        }
    }

    p->spin = (s32)(v->spin * 255.0f);

    if (cfg->flags & 8) {
        pos[0] = v->velocity[0];
        pos[1] = v->velocity[1];
        pos[2] = v->velocity[2];
        if (cfg->flags & 0x8000) {
            fe_func_0038D328(mat, cfg->owner + 0xF0);
            fe_func_0038D028(hit, cfg, mat);
        } else {
            *(vu0_q *)hit = *(vu0_q *)cfg;
        }
        vec_add_ab(pos, pos, hit);
        clamp_vector_length(pos, pos, cfg->damping);
        v->velocity[0] = pos[0];
        v->velocity[1] = pos[1];
        v->velocity[2] = pos[2];
    }

    k = p->size + cfg->sizeStep;
    p->size = k;
    if (k < cfg->sizeMin) {
        p->size = cfg->sizeMin;
    }
    if (p->size > cfg->sizeMax) {
        p->size = cfg->sizeMax;
    }

    a = v->spin + cfg->spinStep;
    v->spin = a;
    if (v->alpha <= 0.0f || fe_func_0038CB00((u8 *)&p->life) != 0 ||
        p->pos[0] < cfg->minimum[0] || p->pos[1] < cfg->minimum[1] || p->pos[2] < cfg->minimum[2] ||
        cfg->maximum[0] < p->pos[0] || cfg->maximum[1] < p->pos[1] || cfg->maximum[2] < p->pos[2]) {
        fe_func_003CD250((u8 *)p);
    }
}
/* localdecomp:end func_L01_004605C0 */
