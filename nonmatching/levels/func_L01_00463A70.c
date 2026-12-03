/* w15k (2026-12-03): 20 diff at all 49 places (01-36, 39, 40-53), file flags, divs row 'func_L01_00463A70 2 2 2'
 * (verified: gen_divs_nops.counts on the retail .s gives [2, 2, 2]; without the row 354). Rewritten with typed structs
 * (rac2 UpdateCollidingEffectParticle layout: Cfg/Motion/Part): same 20, same diff rows. The count depends on the
 * `red` local (s32 red = (s32)(r * 255.0f) before the byte stores): without it 25; a review may call it steering.
 * Left (both sched2 ties, the DAG looks the same as retail's):
 * (1) unpack: retail issues the 65535.0f load after g's cvt, so all three divs are ready together and go r,g,b by LUID;
 *     here sched2 issues it with b's cvt (t=9, memory unit free), so b's div is ready first. No source form found that
 *     delays it (6 more unpack forms incl. an inline helper, '+' for '|', operand order: 20-402).
 * (2) pack: retail ties the final 'or' before the first sb (sched1 LUID) and gives g255 a1 / alpha a0 (local-alloc
 *     priority); here r65535's mul is picked over r255's fix (class vs last insn, anti dep on $f6 scratch).
 *     Scripted search over all 1457 orders of the three byte stores and ri/gi/bi/ai locals (any subset, any order,
 *     any interleave): best 20, pack never better than 11 rows. All 23 other OR-term orders: 21-59. rac2 ri/gi/bi/ai +
 *     packed |= form: 25-28. A dir byte local for the three step tests: 97. Flag lines (-fno-sched-interblock etc.): no gain. */
#include "common.h"

/* localdecomp:start func_L01_00463A70 */
#include "vu0.h"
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
} Cfg_00463A70;
typedef struct {
    f32 velocity[3];
    Cfg_00463A70 *config;
    f32 alpha, spin;
    u8 frac[3], dir;
} Motion_00463A70;
typedef struct {
    u8 type[4];
    u32 color;
    u8 spin, mode;
    s16 life;
    f32 size;
    f32 pos[4];
    Motion_00463A70 m;
} Part_00463A70;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00448F30(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_L01_0040E6B8(void *, void *, f32);
extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);
extern u8 D_L01_001EAA00[];

void func_L01_00463A70(Part_00463A70 *p) {
    f32 pos[4];
    f32 hit[4];
    f32 tmp[4];
    f32 off[4];
    f32 mat[16];
    Motion_00463A70 *v = &p->m;
    Cfg_00463A70 *cfg = v->config;
    f32 r, g, b, k, a;
    s32 red;

    pos[0] = p->pos[0] + v->velocity[0];
    pos[1] = p->pos[1] + v->velocity[1];
    pos[2] = p->pos[2] + v->velocity[2];

    if ((cfg->flags & 1) && func_003D3CB0(p->pos, pos, 4, p, 0) != 0) {
        tmp[0] = v->velocity[0];
        tmp[1] = v->velocity[1];
        tmp[2] = v->velocity[2];
        func_L01_00448F30(hit, tmp, D_L01_001EAA00 + 0x40, cfg->bounce);
        v->velocity[0] = hit[0];
        v->velocity[1] = hit[1];
        v->velocity[2] = hit[2];
        func_0038CF68(off, D_L01_001EAA00 + 0x40, 0.055f);
        vec_add_ab(p->pos, D_L01_001EAA00 + 0x20, off);
    } else {
        *(vu0_q *)p->pos = *(vu0_q *)pos;
    }

    if (cfg->flags & 2) {
        r = (f32)(s32)(((p->color & 0xFF) << 8) | v->frac[0]) / 65535.0f;
        g = (f32)(s32)((p->color & 0xFF00) | v->frac[1]) / 65535.0f;
        b = (f32)(s32)(((p->color >> 8) & 0xFF00) | v->frac[2]) / 65535.0f;
        if (v->dir & 0x10) {
            r = r - cfg->colorStep[0] * 1.2f;
        } else {
            r = r + cfg->colorStep[0] * 1.2f;
        }
        if (v->dir & 0x20) {
            g = g - cfg->colorStep[1] * 1.2f;
        } else {
            g = g + cfg->colorStep[1] * 1.2f;
        }
        if (v->dir & 0x40) {
            b = b - cfg->colorStep[2] * 1.2f;
        } else {
            b = b + cfg->colorStep[2] * 1.2f;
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
        red = (s32)(r * 255.0f);
        v->frac[0] = (s32)(r * 65535.0f);
        v->frac[1] = (s32)(g * 65535.0f);
        v->frac[2] = (s32)(b * 65535.0f);
        p->color = (red & 0xFF) | (((s32)(g * 255.0f) & 0xFF) << 8) |
                   (((s32)(b * 255.0f) & 0xFF) << 16) | ((s32)(v->alpha * 255.0f) << 24);
    } else if (cfg->flags & 4) {
        p->color = (p->color & 0xFFFFFF) | ((s32)(v->alpha * 255.0f) << 24);
    }

    if (cfg->flags & 4) {
        if (v->dir & 0x80) {
            v->alpha = v->alpha - cfg->alphaStep * 1.2f;
        } else {
            v->alpha = v->alpha + cfg->alphaStep * 1.2f;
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
            func_0038D328(mat, cfg->owner + 0xF0);
            func_0038D028(hit, cfg, mat);
        } else {
            *(vu0_q *)hit = *(vu0_q *)cfg;
        }
        vec_add_ab(pos, pos, hit);
        func_L01_0040E6B8(pos, pos, cfg->damping);
        v->velocity[0] = pos[0];
        v->velocity[1] = pos[1];
        v->velocity[2] = pos[2];
    }

    k = p->size + cfg->sizeStep * 1.2f;
    p->size = k;
    if (k < cfg->sizeMin) {
        p->size = cfg->sizeMin;
    }
    if (p->size > cfg->sizeMax) {
        p->size = cfg->sizeMax;
    }

    a = v->spin + cfg->spinStep * 1.2f;
    v->spin = a;
    if (v->alpha <= 0.0f || func_0038CB00(&p->life) != 0 ||
        p->pos[0] < cfg->minimum[0] || p->pos[1] < cfg->minimum[1] || p->pos[2] < cfg->minimum[2] ||
        cfg->maximum[0] < p->pos[0] || cfg->maximum[1] < p->pos[1] || cfg->maximum[2] < p->pos[2]) {
        func_003CD250(p);
    }
}
/* localdecomp:end func_L01_00463A70 */
