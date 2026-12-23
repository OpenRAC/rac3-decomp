#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* localdecomp:start func_L20_003F3528 */
/* Draws the object's two ropes (r[0], r[1]): per rope a ribbon of 0x1F quads along its points, then a walk of the
 * 4x3 grid, every quad a GS packet built on the stack and drawn with `fx_quad_draw`. The same code is in three
 * other places in Level 20 (`twin_lightning_bolt_draw`, `red_orb_lightning_draw`, `green_orb_lightning_draw`).
 * This object has an extra 0x20 bytes at the start of its state and uses its own small data.
 *
 * -fno-sched-interblock (a file of its own): the quad loops are scheduling regions of under 100 insns without line
 * notes, so sched1 would move their int-to-float conversion and counter increment into the loop head. Retail keeps
 * them in the tail, which -g (line notes enlarge the regions) gives as well, as in `obani_trooper_shot_draw_arc`.
 *
 * Rope 1 has its own copy of every local (r2, i2, ...): one set shared by both ropes would be set twice across
 * blocks and could not be the block-local registers retail has.
 *
 * lo, seg, split, hi, ksplit, usplit and odd hold constants: gcse's constant propagation folds each into its compare
 * or mask, so the code is the same as with literals, but each is an insn when gcse sizes its expression hash table
 * (insns / 2, made odd). That size decides the order in which gcse creates the reaching registers of the eight address
 * expressions it hoists (the packet pointers, m + 0x48, m + 0xC60), and reload numbers their stack slots in that
 * order: retail's slot order needs 315 buckets, literals give 309, these variables 315.
 * The grid walk of rope 1 reads r[0].grid[k + 2][n] where it reads r[1] elsewhere. */
typedef struct { f32 x, y; } EnergyOrbRibbonUv;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    EnergyOrbRibbonUv uv[4];
    long g0;
    long g1;
    long g2;
    long g3;
} EnergyOrbRibbonQuad;
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} EnergyOrbRibbonStrand;
typedef struct {
    u8 pad0[0x28];
    s32 total;
    u8 pad2C[0x42 - 0x2C];
    s16 timer;
    s32 color;
    u8 idx[4];
    u8 pad4C[4];
    EnergyOrbRibbonStrand r[2];
} EnergyOrbRibbonVars;
extern vu0_v4 final_boss_camera_position;
__asm__(".extern D_L20_001DF38C, 4");
__asm__(".extern D_L20_001DF390, 4");
__asm__(".extern D_L20_001DF394, 4");
__asm__(".extern D_L20_001DF398, 4");
__asm__(".extern D_L20_001DF39C, 4");
__asm__(".extern D_L20_001DF3B0, 4");
extern s32 energy_orb_ribbon_texture;
extern s32 energy_orb_ribbon_blend_a;
extern s32 energy_orb_ribbon_blend_b;
extern s32 energy_orb_ribbon_blend_c;
extern s32 energy_orb_ribbon_blend_d;
extern EnergyOrbRibbonUv energy_orb_ribbon_uvs[] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Copies one vector (d = s). */
static __inline__ void vcopy_003F3528(vu0_v4 *dst, vu0_v4 *src)
{
    *(vu0_q *)dst = *(vu0_q *)src;
}

void energy_orb_ribbons_draw(u8 *moby)
{
    EnergyOrbRibbonVars *pvars = *(EnergyOrbRibbonVars **)(moby + 0x68);
    EnergyOrbRibbonQuad quads[3];
    vu0_v4 ribbon_mtx[4];
    vu0_v4 inverse_mtx[4];
    vu0_v4 view_point;
    vu0_v4 prev;
    vu0_v4 cur;
    vu0_v4 e1;
    vu0_v4 e0;
    long r;
    long pk;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 b;
    s32 t;
    s32 u;
    s32 lo = 0;
    s32 seg = 0x1E;
    s32 split = 2;
    s32 hi = 0x1F;
    s32 ksplit = 2;
    s32 odd = 1;
    s32 usplit = 2;
    long r2;
    long pk2;
    s32 i2;
    s32 j2;
    s32 k2;
    s32 n2;
    s32 b2;
    s32 t2;
    s32 u2;
    s32 lo2 = 0;
    s32 seg2 = 0x1E;
    s32 split2 = 2;
    s32 hi2 = 0x1F;
    s32 ksplit2 = 2;
    s32 odd2 = 1;
    s32 usplit2 = 2;

    matrix_from_angles(ribbon_mtx, pvars->r[0].ang);
    matrix_transpose_rotation(inverse_mtx, ribbon_mtx);
    ribbon_mtx[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&view_point, &final_boss_camera_position, moby + 0x10);
    vec_rotate_by_matrix(&view_point, &view_point, inverse_mtx);
    r = fx_tex0(energy_orb_ribbon_texture);
    pk = (long)energy_orb_ribbon_blend_a | ((long)energy_orb_ribbon_blend_b << 2) |
         ((long)energy_orb_ribbon_blend_c << 4) | ((long)energy_orb_ribbon_blend_d << 6) | 0x8000000000L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = r;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = pk;
    for (t = 0; t < 4; t++) {
        quads[0].uv[t].y = quads[1].uv[t].y = quads[2].uv[t].y = energy_orb_ribbon_uvs[t].y;
        quads[0].c[t] = quads[1].c[t] = quads[2].c[t] = pvars->color;
    }
    qzero(&cur);
    for (i = 0; i < 0x1F; i++) {
        prev = cur;
        if (i < seg) {
            vec_sub_ab(&e0, &pvars->r[0].p[i], &pvars->r[0].p[i + 2]);
            vec_sub_ba(&e1, &pvars->r[0].p[i + 1], &view_point);
            vec3_cross(&cur, &e1, &e0);
            vec_set_length(&cur, &cur, 0.1f);
        } else {
            qzero(&cur);
        }
        for (j = 0; j < 4; j++) {
            if (j < split) {
                vcopy_003F3528(&quads[0].v[j], &pvars->r[0].p[i]);
                if (j & odd) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &prev);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &prev);
                }
            } else {
                vcopy_003F3528(&quads[0].v[j], &pvars->r[0].p[i + 1]);
                if (j & 1) {
                    vec_add_ab(&quads[0].v[j], &quads[0].v[j], &cur);
                } else {
                    vec_sub_ab(&quads[0].v[j], &quads[0].v[j], &cur);
                }
            }
            quads[0].uv[j].x = energy_orb_ribbon_uvs[j].x + (f32)(i % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], ribbon_mtx, 0);
    }
    for (n = 0; n < 4; n++) {
        qzero(&cur);
        b = pvars->idx[n];
        if (b < hi && b >= lo) {
            for (k = 0; k < 3; k++) {
                prev = cur;
                if (k < ksplit) {
                    vec_sub_ab(&e0, &pvars->r[0].grid[k][n], &pvars->r[0].grid[k + 2][n]);
                    vec_sub_ba(&e1, &pvars->r[0].grid[k + 1][n], &view_point);
                    vec3_cross(&cur, &e1, &e0);
                    vec_set_length(&cur, &cur, 0.1f);
                } else {
                    qzero(&cur);
                }
                if (k == 0) {
                    prev = cur;
                }
                for (u = 0; u < 4; u++) {
                    if (u < usplit) {
                        vcopy_003F3528(&quads[0].v[u], &pvars->r[0].grid[k][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &prev);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &prev);
                        }
                    } else {
                        vcopy_003F3528(&quads[0].v[u], &pvars->r[0].grid[k + 1][n]);
                        if (u & 1) {
                            vec_add_ab(&quads[0].v[u], &quads[0].v[u], &cur);
                        } else {
                            vec_sub_ab(&quads[0].v[u], &quads[0].v[u], &cur);
                        }
                    }
                    quads[0].uv[u].x = energy_orb_ribbon_uvs[u].x + (f32)(k % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], ribbon_mtx, 0);
            }
        }
    }
    matrix_from_angles(ribbon_mtx, pvars->r[1].ang);
    matrix_transpose_rotation(inverse_mtx, ribbon_mtx);
    ribbon_mtx[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&view_point, &final_boss_camera_position, moby + 0x10);
    vec_rotate_by_matrix(&view_point, &view_point, inverse_mtx);
    r2 = fx_tex0(energy_orb_ribbon_texture);
    pk2 = (long)energy_orb_ribbon_blend_a | ((long)energy_orb_ribbon_blend_b << 2) |
          ((long)energy_orb_ribbon_blend_c << 4) | ((long)energy_orb_ribbon_blend_d << 6) | 0x8000000000L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = r2;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = pk2;
    for (t2 = 0; t2 < 4; t2++) {
        quads[0].uv[t2].y = quads[1].uv[t2].y = quads[2].uv[t2].y = energy_orb_ribbon_uvs[t2].y;
        quads[0].c[t2] = quads[1].c[t2] = quads[2].c[t2] = pvars->color;
    }
    qzero(&cur);
    for (i2 = 0; i2 < 0x1F; i2++) {
        prev = cur;
        if (i2 < seg2) {
            vec_sub_ab(&e0, &pvars->r[1].p[i2], &pvars->r[1].p[i2 + 2]);
            vec_sub_ba(&e1, &pvars->r[1].p[i2 + 1], &view_point);
            vec3_cross(&cur, &e1, &e0);
            vec_set_length(&cur, &cur, 0.1f);
        } else {
            qzero(&cur);
        }
        for (j2 = 0; j2 < 4; j2++) {
            if (j2 < split2) {
                vcopy_003F3528(&quads[0].v[j2], &pvars->r[1].p[i2]);
                if (j2 & odd2) {
                    vec_add_ab(&quads[0].v[j2], &quads[0].v[j2], &prev);
                } else {
                    vec_sub_ab(&quads[0].v[j2], &quads[0].v[j2], &prev);
                }
            } else {
                vcopy_003F3528(&quads[0].v[j2], &pvars->r[1].p[i2 + 1]);
                if (j2 & 1) {
                    vec_add_ab(&quads[0].v[j2], &quads[0].v[j2], &cur);
                } else {
                    vec_sub_ab(&quads[0].v[j2], &quads[0].v[j2], &cur);
                }
            }
            quads[0].uv[j2].x = energy_orb_ribbon_uvs[j2].x + (f32)(i2 % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], ribbon_mtx, 0);
    }
    for (n2 = 0; n2 < 4; n2++) {
        qzero(&cur);
        b2 = pvars->idx[n2];
        if (b2 < hi2 && b2 >= lo2) {
            for (k2 = 0; k2 < 3; k2++) {
                prev = cur;
                if (k2 < ksplit2) {
                    vec_sub_ab(&e0, &pvars->r[1].grid[k2][n2], &pvars->r[0].grid[k2 + 2][n2]);
                    vec_sub_ba(&e1, &pvars->r[1].grid[k2 + 1][n2], &view_point);
                    vec3_cross(&cur, &e1, &e0);
                    vec_set_length(&cur, &cur, 0.1f);
                } else {
                    qzero(&cur);
                }
                if (k2 == 0) {
                    prev = cur;
                }
                for (u2 = 0; u2 < 4; u2++) {
                    if (u2 < usplit2) {
                        vcopy_003F3528(&quads[0].v[u2], &pvars->r[1].grid[k2][n2]);
                        if (u2 & 1) {
                            vec_add_ab(&quads[0].v[u2], &quads[0].v[u2], &prev);
                        } else {
                            vec_sub_ab(&quads[0].v[u2], &quads[0].v[u2], &prev);
                        }
                    } else {
                        vcopy_003F3528(&quads[0].v[u2], &pvars->r[1].grid[k2 + 1][n2]);
                        if (u2 & 1) {
                            vec_add_ab(&quads[0].v[u2], &quads[0].v[u2], &cur);
                        } else {
                            vec_sub_ab(&quads[0].v[u2], &quads[0].v[u2], &cur);
                        }
                    }
                    quads[0].uv[u2].x = energy_orb_ribbon_uvs[u2].x + (f32)(k2 % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], ribbon_mtx, 0);
            }
        }
    }
}
/* localdecomp:end func_L20_003F3528 */
