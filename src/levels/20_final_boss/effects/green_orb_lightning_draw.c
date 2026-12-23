#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* localdecomp:start func_L20_003E90C0 */
/* Draws the object's two ropes (r[0], r[1]): per rope a ribbon of 0x1F quads along its points, then a walk of the
 * 4x3 grid, every quad a GS packet built on the stack and drawn with `fx_quad_draw`. The same code is in three
 * places of level 20 (`twin_lightning_bolt_draw`, `red_orb_lightning_draw`, `green_orb_lightning_draw`); they differ in the gp slots.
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
 * expressions it hoists (the packet pointers, m + 0x28, m + 0xC40), and reload numbers their stack slots in that
 * order: retail's slot order needs 315 buckets, literals give 309, these variables 315.
 * The grid walk of rope 1 reads r[0].grid[k + 2][n] where it reads r[1] elsewhere: retail's 0x4B0 offset. */
typedef struct { f32 x, y; } GreenOrbBoltUv;
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    GreenOrbBoltUv uv[4];
    long g0;
    long g1;
    long g2;
    long g3;
} GreenOrbBoltQuad;
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} GreenOrbBoltStrand;
typedef struct {
    u8 pad0[8];
    s32 total;
    u8 padC[0x22 - 0xC];
    s16 timer;
    s32 color;
    u8 idx[4];
    u8 pad2C[4];
    GreenOrbBoltStrand r[2];
} GreenOrbBoltVars;
extern vu0_v4 final_boss_camera_position;
__asm__(".extern D_L20_001DF198, 4");
__asm__(".extern D_L20_001DF19C, 4");
__asm__(".extern D_L20_001DF1A0, 4");
__asm__(".extern D_L20_001DF1A4, 4");
__asm__(".extern D_L20_001DF1A8, 4");
__asm__(".extern D_L20_001DF1B8, 4");
extern s32 green_orb_bolt_texture;
extern s32 green_orb_bolt_blend_a;
extern s32 green_orb_bolt_blend_b;
extern s32 green_orb_bolt_blend_c;
extern s32 green_orb_bolt_blend_d;
extern GreenOrbBoltUv green_orb_bolt_uvs[] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/* Copies one quadword vector. */
static __inline__ void vcopy_003E90C0(vu0_v4 *dst, vu0_v4 *src)
{
    *(vu0_q *)dst = *(vu0_q *)src;
}

void green_orb_lightning_draw(u8 *moby)
{
    GreenOrbBoltVars *pvars = *(GreenOrbBoltVars **)(moby + 0x68);
    GreenOrbBoltQuad quads[3];
    vu0_v4 matrix[4];
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 prev_side;
    vu0_v4 side;
    vu0_v4 to_camera;
    vu0_v4 tangent;
    long texture;
    long alpha_reg;
    s32 seg_index;
    s32 corner;
    s32 link;
    s32 branch;
    s32 root;
    s32 uv_row;
    s32 branch_corner;
    s32 lo = 0;
    s32 seg = 0x1E;
    s32 split = 2;
    s32 hi = 0x1F;
    s32 ksplit = 2;
    s32 odd = 1;
    s32 usplit = 2;
    /* From here down are the second bolt's own locals (r2, i2 and so on in the comment above,
       where m is now pvars). */
    long texture_2;
    long alpha_reg_2;
    s32 seg_index_2;
    s32 corner_2;
    s32 link_2;
    s32 branch_2;
    s32 root_2;
    s32 uv_row_2;
    s32 branch_corner_2;
    s32 lo2 = 0;
    s32 seg2 = 0x1E;
    s32 split2 = 2;
    s32 hi2 = 0x1F;
    s32 ksplit2 = 2;
    s32 odd2 = 1;
    s32 usplit2 = 2;

    matrix_from_angles(matrix, pvars->r[0].ang);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&camera_local, &final_boss_camera_position, moby + 0x10);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture = fx_tex0(green_orb_bolt_texture);
    alpha_reg = (long)green_orb_bolt_blend_a | ((long)green_orb_bolt_blend_b << 2) |
         ((long)green_orb_bolt_blend_c << 4) | ((long)green_orb_bolt_blend_d << 6) | 0x8000000000L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = texture;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = alpha_reg;
    for (uv_row = 0; uv_row < 4; uv_row++) {
        quads[0].uv[uv_row].y = quads[1].uv[uv_row].y = quads[2].uv[uv_row].y = green_orb_bolt_uvs[uv_row].y;
        quads[0].c[uv_row] = quads[1].c[uv_row] = quads[2].c[uv_row] = pvars->color;
    }
    qzero(&side);
    for (seg_index = 0; seg_index < 0x1F; seg_index++) {
        prev_side = side;
        if (seg_index < seg) {
            vec_sub_ab(&tangent, &pvars->r[0].p[seg_index], &pvars->r[0].p[seg_index + 2]);
            vec_sub_ba(&to_camera, &pvars->r[0].p[seg_index + 1], &camera_local);
            vec3_cross(&side, &to_camera, &tangent);
            vec_set_length(&side, &side, 0.1f);
        } else {
            qzero(&side);
        }
        for (corner = 0; corner < 4; corner++) {
            if (corner < split) {
                vcopy_003E90C0(&quads[0].v[corner], &pvars->r[0].p[seg_index]);
                if (corner & odd) {
                    vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &prev_side);
                } else {
                    vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &prev_side);
                }
            } else {
                vcopy_003E90C0(&quads[0].v[corner], &pvars->r[0].p[seg_index + 1]);
                if (corner & 1) {
                    vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
                } else {
                    vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
                }
            }
            quads[0].uv[corner].x = green_orb_bolt_uvs[corner].x + (f32)(seg_index % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], matrix, 0);
    }
    for (branch = 0; branch < 4; branch++) {
        qzero(&side);
        root = pvars->idx[branch];
        if (root < hi && root >= lo) {
            for (link = 0; link < 3; link++) {
                prev_side = side;
                if (link < ksplit) {
                    vec_sub_ab(&tangent, &pvars->r[0].grid[link][branch], &pvars->r[0].grid[link + 2][branch]);
                    vec_sub_ba(&to_camera, &pvars->r[0].grid[link + 1][branch], &camera_local);
                    vec3_cross(&side, &to_camera, &tangent);
                    vec_set_length(&side, &side, 0.1f);
                } else {
                    qzero(&side);
                }
                if (link == 0) {
                    prev_side = side;
                }
                for (branch_corner = 0; branch_corner < 4; branch_corner++) {
                    if (branch_corner < usplit) {
                        vcopy_003E90C0(&quads[0].v[branch_corner], &pvars->r[0].grid[link][branch]);
                        if (branch_corner & 1) {
                            vec_add_ab(&quads[0].v[branch_corner], &quads[0].v[branch_corner], &prev_side);
                        } else {
                            vec_sub_ab(&quads[0].v[branch_corner], &quads[0].v[branch_corner], &prev_side);
                        }
                    } else {
                        vcopy_003E90C0(&quads[0].v[branch_corner], &pvars->r[0].grid[link + 1][branch]);
                        if (branch_corner & 1) {
                            vec_add_ab(&quads[0].v[branch_corner], &quads[0].v[branch_corner], &side);
                        } else {
                            vec_sub_ab(&quads[0].v[branch_corner], &quads[0].v[branch_corner], &side);
                        }
                    }
                    quads[0].uv[branch_corner].x = green_orb_bolt_uvs[branch_corner].x + (f32)(link % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], matrix, 0);
            }
        }
    }
    matrix_from_angles(matrix, pvars->r[1].ang);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&camera_local, &final_boss_camera_position, moby + 0x10);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture_2 = fx_tex0(green_orb_bolt_texture);
    alpha_reg_2 = (long)green_orb_bolt_blend_a | ((long)green_orb_bolt_blend_b << 2) |
          ((long)green_orb_bolt_blend_c << 4) | ((long)green_orb_bolt_blend_d << 6) | 0x8000000000L;
    quads[0].g1 = quads[1].g1 = quads[2].g1 = texture_2;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].g3 = quads[1].g3 = quads[2].g3 = alpha_reg_2;
    for (uv_row_2 = 0; uv_row_2 < 4; uv_row_2++) {
        quads[0].uv[uv_row_2].y = quads[1].uv[uv_row_2].y = quads[2].uv[uv_row_2].y = green_orb_bolt_uvs[uv_row_2].y;
        quads[0].c[uv_row_2] = quads[1].c[uv_row_2] = quads[2].c[uv_row_2] = pvars->color;
    }
    qzero(&side);
    for (seg_index_2 = 0; seg_index_2 < 0x1F; seg_index_2++) {
        prev_side = side;
        if (seg_index_2 < seg2) {
            vec_sub_ab(&tangent, &pvars->r[1].p[seg_index_2], &pvars->r[1].p[seg_index_2 + 2]);
            vec_sub_ba(&to_camera, &pvars->r[1].p[seg_index_2 + 1], &camera_local);
            vec3_cross(&side, &to_camera, &tangent);
            vec_set_length(&side, &side, 0.1f);
        } else {
            qzero(&side);
        }
        for (corner_2 = 0; corner_2 < 4; corner_2++) {
            if (corner_2 < split2) {
                vcopy_003E90C0(&quads[0].v[corner_2], &pvars->r[1].p[seg_index_2]);
                if (corner_2 & odd2) {
                    vec_add_ab(&quads[0].v[corner_2], &quads[0].v[corner_2], &prev_side);
                } else {
                    vec_sub_ab(&quads[0].v[corner_2], &quads[0].v[corner_2], &prev_side);
                }
            } else {
                vcopy_003E90C0(&quads[0].v[corner_2], &pvars->r[1].p[seg_index_2 + 1]);
                if (corner_2 & 1) {
                    vec_add_ab(&quads[0].v[corner_2], &quads[0].v[corner_2], &side);
                } else {
                    vec_sub_ab(&quads[0].v[corner_2], &quads[0].v[corner_2], &side);
                }
            }
            quads[0].uv[corner_2].x = green_orb_bolt_uvs[corner_2].x + (f32)(seg_index_2 % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], matrix, 0);
    }
    for (branch_2 = 0; branch_2 < 4; branch_2++) {
        qzero(&side);
        root_2 = pvars->idx[branch_2];
        if (root_2 < hi2 && root_2 >= lo2) {
            for (link_2 = 0; link_2 < 3; link_2++) {
                prev_side = side;
                if (link_2 < ksplit2) {
                    vec_sub_ab(&tangent, &pvars->r[1].grid[link_2][branch_2], &pvars->r[0].grid[link_2 + 2][branch_2]);
                    vec_sub_ba(&to_camera, &pvars->r[1].grid[link_2 + 1][branch_2], &camera_local);
                    vec3_cross(&side, &to_camera, &tangent);
                    vec_set_length(&side, &side, 0.1f);
                } else {
                    qzero(&side);
                }
                if (link_2 == 0) {
                    prev_side = side;
                }
                for (branch_corner_2 = 0; branch_corner_2 < 4; branch_corner_2++) {
                    if (branch_corner_2 < usplit2) {
                        vcopy_003E90C0(&quads[0].v[branch_corner_2], &pvars->r[1].grid[link_2][branch_2]);
                        if (branch_corner_2 & 1) {
                            vec_add_ab(&quads[0].v[branch_corner_2], &quads[0].v[branch_corner_2], &prev_side);
                        } else {
                            vec_sub_ab(&quads[0].v[branch_corner_2], &quads[0].v[branch_corner_2], &prev_side);
                        }
                    } else {
                        vcopy_003E90C0(&quads[0].v[branch_corner_2], &pvars->r[1].grid[link_2 + 1][branch_2]);
                        if (branch_corner_2 & 1) {
                            vec_add_ab(&quads[0].v[branch_corner_2], &quads[0].v[branch_corner_2], &side);
                        } else {
                            vec_sub_ab(&quads[0].v[branch_corner_2], &quads[0].v[branch_corner_2], &side);
                        }
                    }
                    quads[0].uv[branch_corner_2].x = green_orb_bolt_uvs[branch_corner_2].x + (f32)(link_2 % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], matrix, 0);
            }
        }
    }
}
/* localdecomp:end func_L20_003E90C0 */
