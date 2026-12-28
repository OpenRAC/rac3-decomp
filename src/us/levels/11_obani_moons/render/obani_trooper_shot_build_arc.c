#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_gravity_up(void *, void *, s32);
extern void obani_trooper_shot_build_arc_us(struct Moby *);
extern s32 vec3_cross_us(void *, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_below_us(s32);

/* localdecomp:start func_L11_003AD8F0 */

__asm__(".extern D_L11_001DE210, 4");
__asm__(".extern D_L11_001DE214, 4");
__asm__(".extern D_L11_001DE1E8_003AD8F0, 4");
__asm__(".extern D_L11_001DE1EC_003AD8F0, 4");
__asm__(".extern D_L11_001DE200, 4");
extern s32 trooper_arc_min_life_frames_us;
extern s32 trooper_arc_max_life_frames_us;
extern f32 D_L11_001DE1E8_003AD8F0;
extern f32 D_L11_001DE1EC_003AD8F0;
extern f32 D_L11_001DE200;
extern vu0_v4 D_L11_002A2820_003AD8F0[][32];
extern vu0_v4 D_L11_002A4020_003AD8F0[][32];
extern vu0_v4 D_L11_002A5820_003AD8F0[][4][4];
extern vu0_v4 D_L11_002A6420_003AD8F0[][4][4];
extern u8 D_L11_001E1700_003AD8F0[];
extern s32 rand_int_us(s32, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_angle_us();
extern void matrix_from_angles_us(void *, void *);
extern void matrix_to_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);

static __inline__ void vcopy_3AF6B8(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Builds a new electric arc for the shot: 32 jittered points and their drift velocities, smoothed
   with their neighbors, and four short side branches off random points, then sets how many frames
   the arc lasts and the angles of its frame. */
void obani_trooper_shot_build_arc_us(struct Moby *arg)
{
    vu0_v4 A[32];
    vu0_v4 B[32];
    vu0_v4 t0;
    vu0_v4 t1;
    vu0_v4 m[4];
    vu0_v4 c;
    struct ObaniTrooperShotVars *v;
    s32 r;
    s32 n1;
    s32 n2;
    f32 w;
    f32 f;
    s32 i;
    s32 p;
    s32 q;
    s32 j;
    s32 jj;
    s32 k;
    s32 kk;
    vu0_q row;

    n1 = trooper_arc_min_life_frames_us;
    n2 = trooper_arc_max_life_frames_us;
    arg->position.w = 1.0f;
    v = arg->pvar;
    r = rand_int_us(n1, n2);
    v->arc_frames_left = r;
    v->arc_life = r;
    w = rand_range_us(v->half_width * 1.9f, v->half_width * 2.1f);
    for (i = 0; i < 32; i++) {
        f = (f32)i / 31.0f;
        f = (0.5f - f) * w;
        if (i < 3 || i > 28) {
            qzero(&A[i]);
            qzero(&B[i]);
        } else {
            vec_random_direction_length(&A[i], 0.0f, D_L11_001DE1E8_003AD8F0);
            vec_random_direction_length(&B[i], 0.0f, D_L11_001DE1EC_003AD8F0 * NTSC_FRAME_TIME);
        }
        A[i].w = 1.0f;
        A[i].y += f;
    }
    for (p = 0; p < 32; p++) {
        if (p == 0 || p == 31) {
            vcopy_3AF6B8(&D_L11_002A2820_003AD8F0[v->arc_slot][p], &A[p]);
            vcopy_3AF6B8(&D_L11_002A4020_003AD8F0[v->arc_slot][p], &B[p]);
        } else {
            vec_add_ab(&t0, &A[p - 1], &A[p]);
            vec_add_ba(&t0, &t0, &A[p + 1]);
            vec_scale_us(&D_L11_002A2820_003AD8F0[v->arc_slot][p], &t0, 0.333f);
            vec_add_ba(&t0, &B[p - 1], &B[p]);
            vec_add_ba(&t0, &t0, &B[p + 1]);
            vec_scale_us(&D_L11_002A4020_003AD8F0[v->arc_slot][p], &t0, 0.333f);
        }
    }
    for (q = 0; q < 4; q++) {
        vec_random_direction_length(&t0, D_L11_001DE1E8_003AD8F0, D_L11_001DE1E8_003AD8F0);
        k = (s32)rand_range_us((f32)q * 6.0f, (f32)(q + 1) * 6.0f) + 4;
        (v->roots)[q] = k;
        vcopy_3AF6B8(&D_L11_002A5820_003AD8F0[v->arc_slot][0][q], &D_L11_002A2820_003AD8F0[v->arc_slot][k]);
        vcopy_3AF6B8(&D_L11_002A6420_003AD8F0[v->arc_slot][0][q], &D_L11_002A4020_003AD8F0[v->arc_slot][k]);
        for (j = 1; j < 4; j++) {
            vec_random_direction_length(&t1, 0.1f, 0.1f);
            vec_random_direction_length(&D_L11_002A6420_003AD8F0[v->arc_slot][j][q], 0.0f, D_L11_001DE1EC_003AD8F0 * NTSC_FRAME_TIME);
            vec_add_ba(&D_L11_002A5820_003AD8F0[v->arc_slot][j][q], &D_L11_002A5820_003AD8F0[v->arc_slot][j - 1][q], &t0);
            vec_add_ba(&D_L11_002A5820_003AD8F0[v->arc_slot][j][q], &D_L11_002A5820_003AD8F0[v->arc_slot][j][q], &t1);
        }
    }
    if (vec_distance_xy_us(&arg->position, D_L11_001E1700_003AD8F0) >= 4.0f) {
        v->rotation_z = arg->rotation.z;
        v->rotation_y = arg->rotation.y;
        v->rotation_y += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
        v->angle = rand_angle_us();
        matrix_from_angles_us(m, &v->angle);
        row = *(vu0_q *)&v->pos;
        *(vu0_q *)&m[0] = row;
        moby_gravity_up(arg, &t0, 1);
        row = *(vu0_q *)&t0;
        *(vu0_q *)&m[2] = row;
        vec3_cross_us(&m[1], &m[0], &m[2]);
        vec_set_length_us(&m[0], &m[0], 1.0f);
        vec_set_length_us(&m[1], &m[1], 1.0f);
        vec_set_length_us(&m[2], &m[2], 1.0f);
        row = *(vu0_q *)&arg->position;
        *(vu0_q *)&m[3] = row;
        matrix_to_angles_us(m, &v->angle);
        for (kk = 0; kk < 32; kk += 8) {
            vec4_transform_us(&t1, &D_L11_002A2820_003AD8F0[v->arc_slot][kk], m);
            vcopy_3AF6B8(&c, &D_L11_002A4020_003AD8F0[v->arc_slot][kk]);
            c.w = D_L11_001DE200;
            rand_below_us(2);
        }
        for (jj = 0; jj < 2; jj++) {
            vec4_transform_us(&c, &D_L11_002A5820_003AD8F0[v->arc_slot][3][jj], m);
            vcopy_3AF6B8(&t1, &D_L11_002A6420_003AD8F0[v->arc_slot][3][jj]);
            t1.w = D_L11_001DE200;
            rand_below_us(2);
        }
    }
}
/* localdecomp:end func_L11_003AD8F0 */
