#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/level_20.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vector.h"

/* localdecomp:start func_L20_003CF108 */
/*
 * The same code is in three places of level 20 (`twin_lightning_bolt_draw`,
 * `red_orb_lightning_draw`, `green_orb_lightning_draw`); they differ in the gp slots.
 * -fno-sched-interblock (a file of its own): the quad loops are scheduling regions of under 100
 * insns without line notes, so sched1 would move their int-to-float conversion and counter
 * increment into the loop head. Retail keeps them in the tail, which -g (line notes enlarge the
 * regions) gives as well, as in `obani_trooper_shot_draw_arc`. Rope 1 has its own copy of every
 * local (r2, i2, ...): one set shared by both ropes would be set twice across blocks and could not
 * be the block-local registers retail has. lo, seg, split, hi, ksplit, usplit and odd hold
 * constants: gcse's constant propagation folds each into its compare or mask, so the code is the
 * same as with literals, but each is an insn when gcse sizes its expression hash table (insns / 2,
 * made odd). That size decides the order in which gcse creates the reaching registers of the eight
 * address expressions it hoists (the packet pointers, m + 0x28, m + 0xC40), and reload numbers
 * their stack slots in that order: retail's slot order needs 315 buckets, literals give 309, these
 * variables 315. The grid walk of rope 1 reads r[0].grid[k + 2][n] where it reads r[1] elsewhere:
 * retail's 0x4B0 offset.
 */
typedef struct {
    vu0_v4 v[4];
    s32 c[4];
    Vec2f uv[4];
    long g0;
    long texture;
    long g2;
    long alpha;
} TwinLightningBoltQuad;
typedef struct {
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    f32 angles[3];
} TwinLightningBoltStrand;
typedef struct {
    u8 pad0[8];
    s32 lifetime;
    u8 padC[0x22 - 0xC];
    s16 timer;
    s32 color;
    u8 fork_start[4];
    u8 pad2C[4];
    TwinLightningBoltStrand r[2];
} TwinLightningBoltVars;
extern vu0_v4 final_boss_camera_position;
__asm__(".extern D_L20_001DEB08, 4");
__asm__(".extern D_L20_001DEB0C, 4");
__asm__(".extern D_L20_001DEB10, 4");
__asm__(".extern D_L20_001DEB14, 4");
__asm__(".extern D_L20_001DEB18, 4");
__asm__(".extern D_L20_001DEB28, 4");
extern s32 twin_lightning_bolt_texture;
extern s32 twin_lightning_bolt_blend_a;
extern s32 twin_lightning_bolt_blend_b;
extern s32 twin_lightning_bolt_blend_c;
extern s32 twin_lightning_bolt_blend_d;
extern Vec2f twin_lightning_bolt_uvs[] __attribute__((section(".sdata")));
extern long fx_tex0(s32);
extern void matrix_from_angles(void *, void *);
extern void matrix_transpose_rotation(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void fx_quad_draw(void *, void *, s32);

/*
 * Copies one quadword vector. Draws the object's two ropes (r[0], r[1]): per rope a ribbon of 0x1F
 * quads along its points, then a walk of the 4x3 grid, every quad a GS packet built on the stack
 * and drawn with `fx_quad_draw`.
 */
static __inline__ void vcopy_003CF108(vu0_v4 *dest, vu0_v4 *src)
{
    *(vu0_q *)dest = *(vu0_q *)src;
}

/* Draws the two lightning bolts as ribbons that turn to the camera. */
void twin_lightning_bolt_draw(struct Moby *moby)
{
    TwinLightningBoltVars *pvars = moby->pvar;
    TwinLightningBoltQuad quads[3];
    vu0_v4 matrix[4];
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 previous_side;
    vu0_v4 side;
    vu0_v4 view;
    vu0_v4 tangent;
    long texture;
    long alpha;
    s32 segment;
    s32 corner;
    s32 fork_segment;
    s32 fork;
    s32 start_index;
    s32 vertex;
    s32 fork_corner;
    s32 lo = 0;
    s32 seg = 0x1E;
    s32 split = 2;
    s32 hi = 0x1F;
    s32 ksplit = 2;
    s32 odd = 1;
    s32 usplit = 2;
    long texture2;
    long alpha2;
    s32 segment2;
    s32 corner2;
    s32 fork_segment2;
    s32 fork2;
    s32 start_index2;
    s32 vertex2;
    s32 fork_corner2;
    s32 lo2 = 0;
    s32 seg2 = 0x1E;
    s32 split2 = 2;
    s32 hi2 = 0x1F;
    s32 ksplit2 = 2;
    s32 odd2 = 1;
    s32 usplit2 = 2;

    matrix_from_angles(matrix, pvars->r[0].angles);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = moby->position;
    vec_sub_ba(&camera_local, &final_boss_camera_position, &moby->position);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture = fx_tex0(twin_lightning_bolt_texture);
    alpha = twin_lightning_bolt_blend_a | ((long)twin_lightning_bolt_blend_b << 2) |
         ((long)twin_lightning_bolt_blend_c << 4) | ((long)twin_lightning_bolt_blend_d << 6) | 0x8000000000L;
    quads[0].texture = quads[1].texture = quads[2].texture = texture;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].alpha = quads[1].alpha = quads[2].alpha = alpha;
    for (vertex = 0; vertex < 4; vertex++) {
        quads[0].uv[vertex].y = quads[1].uv[vertex].y = quads[2].uv[vertex].y = twin_lightning_bolt_uvs[vertex].y;
        quads[0].c[vertex] = quads[1].c[vertex] = quads[2].c[vertex] = pvars->color;
    }
    qzero(&side);
    for (segment = 0; segment < 0x1F; segment++) {
        previous_side = side;
        if (segment < seg) {
            vec_sub_ab(&tangent, &pvars->r[0].points[segment], &pvars->r[0].points[segment + 2]);
            vec_sub_ba(&view, &pvars->r[0].points[segment + 1], &camera_local);
            vec3_cross(&side, &view, &tangent);
            vec_set_length(&side, &side, 0.1f);
        } else {
            qzero(&side);
        }
        for (corner = 0; corner < 4; corner++) {
            if (corner < split) {
                vcopy_003CF108(&quads[0].v[corner], &pvars->r[0].points[segment]);
                if (corner & odd) {
                    vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &previous_side);
                } else {
                    vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &previous_side);
                }
            } else {
                vcopy_003CF108(&quads[0].v[corner], &pvars->r[0].points[segment + 1]);
                if (corner & 1) {
                    vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
                } else {
                    vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
                }
            }
            quads[0].uv[corner].x = twin_lightning_bolt_uvs[corner].x + (f32)(segment % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], matrix, 0);
    }
    for (fork = 0; fork < 4; fork++) {
        qzero(&side);
        start_index = pvars->fork_start[fork];
        if (start_index < hi && start_index >= lo) {
            for (fork_segment = 0; fork_segment < 3; fork_segment++) {
                previous_side = side;
                if (fork_segment < ksplit) {
                    vec_sub_ab(&tangent, &pvars->r[0].fork_points[fork_segment][fork], &pvars->r[0].fork_points[fork_segment + 2][fork]);
                    vec_sub_ba(&view, &pvars->r[0].fork_points[fork_segment + 1][fork], &camera_local);
                    vec3_cross(&side, &view, &tangent);
                    vec_set_length(&side, &side, 0.1f);
                } else {
                    qzero(&side);
                }
                if (fork_segment == 0) {
                    previous_side = side;
                }
                for (fork_corner = 0; fork_corner < 4; fork_corner++) {
                    if (fork_corner < usplit) {
                        vcopy_003CF108(&quads[0].v[fork_corner], &pvars->r[0].fork_points[fork_segment][fork]);
                        if (fork_corner & 1) {
                            vec_add_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &previous_side);
                        } else {
                            vec_sub_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &previous_side);
                        }
                    } else {
                        vcopy_003CF108(&quads[0].v[fork_corner], &pvars->r[0].fork_points[fork_segment + 1][fork]);
                        if (fork_corner & 1) {
                            vec_add_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &side);
                        } else {
                            vec_sub_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &side);
                        }
                    }
                    quads[0].uv[fork_corner].x = twin_lightning_bolt_uvs[fork_corner].x + (f32)(fork_segment % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], matrix, 0);
            }
        }
    }
    matrix_from_angles(matrix, pvars->r[1].angles);
    matrix_transpose_rotation(inverse, matrix);
    matrix[3] = moby->position;
    vec_sub_ba(&camera_local, &final_boss_camera_position, &moby->position);
    vec_rotate_by_matrix(&camera_local, &camera_local, inverse);
    texture2 = fx_tex0(twin_lightning_bolt_texture);
    alpha2 = twin_lightning_bolt_blend_a | ((long)twin_lightning_bolt_blend_b << 2) |
          ((long)twin_lightning_bolt_blend_c << 4) | ((long)twin_lightning_bolt_blend_d << 6) | 0x8000000000L;
    quads[0].texture = quads[1].texture = quads[2].texture = texture2;
    quads[0].g2 = quads[1].g2 = quads[2].g2 = 0xFF9000000260L;
    quads[0].g0 = quads[1].g0 = quads[2].g0 = 0;
    quads[0].alpha = quads[1].alpha = quads[2].alpha = alpha2;
    for (vertex2 = 0; vertex2 < 4; vertex2++) {
        quads[0].uv[vertex2].y = quads[1].uv[vertex2].y = quads[2].uv[vertex2].y = twin_lightning_bolt_uvs[vertex2].y;
        quads[0].c[vertex2] = quads[1].c[vertex2] = quads[2].c[vertex2] = pvars->color;
    }
    qzero(&side);
    for (segment2 = 0; segment2 < 0x1F; segment2++) {
        previous_side = side;
        if (segment2 < seg2) {
            vec_sub_ab(&tangent, &pvars->r[1].points[segment2], &pvars->r[1].points[segment2 + 2]);
            vec_sub_ba(&view, &pvars->r[1].points[segment2 + 1], &camera_local);
            vec3_cross(&side, &view, &tangent);
            vec_set_length(&side, &side, 0.1f);
        } else {
            qzero(&side);
        }
        for (corner2 = 0; corner2 < 4; corner2++) {
            if (corner2 < split2) {
                vcopy_003CF108(&quads[0].v[corner2], &pvars->r[1].points[segment2]);
                if (corner2 & odd2) {
                    vec_add_ab(&quads[0].v[corner2], &quads[0].v[corner2], &previous_side);
                } else {
                    vec_sub_ab(&quads[0].v[corner2], &quads[0].v[corner2], &previous_side);
                }
            } else {
                vcopy_003CF108(&quads[0].v[corner2], &pvars->r[1].points[segment2 + 1]);
                if (corner2 & 1) {
                    vec_add_ab(&quads[0].v[corner2], &quads[0].v[corner2], &side);
                } else {
                    vec_sub_ab(&quads[0].v[corner2], &quads[0].v[corner2], &side);
                }
            }
            quads[0].uv[corner2].x = twin_lightning_bolt_uvs[corner2].x + (f32)(segment2 % 4) * 0.25f;
        }
        fx_quad_draw(&quads[0], matrix, 0);
    }
    for (fork2 = 0; fork2 < 4; fork2++) {
        qzero(&side);
        start_index2 = pvars->fork_start[fork2];
        if (start_index2 < hi2 && start_index2 >= lo2) {
            for (fork_segment2 = 0; fork_segment2 < 3; fork_segment2++) {
                previous_side = side;
                if (fork_segment2 < ksplit2) {
                    vec_sub_ab(&tangent, &pvars->r[1].fork_points[fork_segment2][fork2], &pvars->r[0].fork_points[fork_segment2 + 2][fork2]);
                    vec_sub_ba(&view, &pvars->r[1].fork_points[fork_segment2 + 1][fork2], &camera_local);
                    vec3_cross(&side, &view, &tangent);
                    vec_set_length(&side, &side, 0.1f);
                } else {
                    qzero(&side);
                }
                if (fork_segment2 == 0) {
                    previous_side = side;
                }
                for (fork_corner2 = 0; fork_corner2 < 4; fork_corner2++) {
                    if (fork_corner2 < usplit2) {
                        vcopy_003CF108(&quads[0].v[fork_corner2], &pvars->r[1].fork_points[fork_segment2][fork2]);
                        if (fork_corner2 & 1) {
                            vec_add_ab(&quads[0].v[fork_corner2], &quads[0].v[fork_corner2], &previous_side);
                        } else {
                            vec_sub_ab(&quads[0].v[fork_corner2], &quads[0].v[fork_corner2], &previous_side);
                        }
                    } else {
                        vcopy_003CF108(&quads[0].v[fork_corner2], &pvars->r[1].fork_points[fork_segment2 + 1][fork2]);
                        if (fork_corner2 & 1) {
                            vec_add_ab(&quads[0].v[fork_corner2], &quads[0].v[fork_corner2], &side);
                        } else {
                            vec_sub_ab(&quads[0].v[fork_corner2], &quads[0].v[fork_corner2], &side);
                        }
                    }
                    quads[0].uv[fork_corner2].x = twin_lightning_bolt_uvs[fork_corner2].x + (f32)(fork_segment2 % 4) * 0.25f;
                }
                fx_quad_draw(&quads[0], matrix, 0);
            }
        }
    }
}
/* localdecomp:end func_L20_003CF108 */
