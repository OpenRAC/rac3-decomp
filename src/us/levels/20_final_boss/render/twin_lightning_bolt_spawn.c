#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);

/* localdecomp:start func_L20_003CCB38 */
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} TwinBoltStrand;

typedef struct {
    u8 pad0[8];
    s32 total;
    u8 padC[0x22 - 0xC];
    s16 timer;
    s32 color;
    u8 idx[4];
    u8 pad2C[4];
    TwinBoltStrand r[2];
} TwinBoltVars;


extern s32 D_L20_001DEBB0_003CCB38;
extern s32 D_L20_001DEBB4_003CCB38;
extern f32 D_L20_001DEB88_003CCB38;
extern f32 D_L20_001DEB8C_003CCB38;
extern s32 D_L20_001DEB94_003CCB38;
extern s32 D_L20_001DEB98_003CCB38;
extern f32 D_L20_001DEBA0_003CCB38;
extern s32 D_L20_001DEBA8_003CCB38;
extern s32 orb_spark_texture_b_us;
__asm__(".extern D_L20_001DEBB0_003CCB38, 4");
__asm__(".extern D_L20_001DEBB4_003CCB38, 4");
__asm__(".extern D_L20_001DEB88_003CCB38, 4");
__asm__(".extern D_L20_001DEB8C_003CCB38, 4");
__asm__(".extern D_L20_001DEB94_003CCB38, 4");
__asm__(".extern D_L20_001DEB98_003CCB38, 4");
__asm__(".extern D_L20_001DEBA0_003CCB38, 4");
__asm__(".extern D_L20_001DEBA8_003CCB38, 4");
__asm__(".extern D_L20_001DEBAC, 4");
extern f32 D_L20_001E2E00_003CCB38[];
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 vec_distance_xy_us(f32 *, f32 *);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern void matrix_from_angles_us(void *, void *);
extern s32 rand_below_us(s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void copy_003CE4F8(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Builds a pair of lightning bolts in the moby's pvars from the same random base points, with a
   random lifetime, and, if the camera is at least 4 units away, spawns glow particles along each,
   turned by the moby's angles with some random spread. */
void twin_lightning_bolt_spawn_us(struct Moby *obj) {
    vu0_v4 a[32];
    vu0_v4 b[32];
    TwinBoltVars *v;
    s32 r;
    f32 spread;

    obj->position.w = 1.0f;
    v = obj->pvar;
    r = rand_int_us(D_L20_001DEBB0_003CCB38, D_L20_001DEBB4_003CCB38);
    v->timer = r;
    v->total = v->timer;
    spread = rand_range_us(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 f = (f32)i / 31.0f;

            f = (0.5f - f) * spread;
            if (i < 3 || i > 28) {
                qzero(&a[i]);
                qzero(&b[i]);
            } else {
                vec_random_direction_length(&a[i], 0.0f, D_L20_001DEB88_003CCB38);
                vec_random_direction_length(&b[i], 0.0f, D_L20_001DEB8C_003CCB38 * NTSC_FRAME_TIME);
            }
            a[i].w = 1.0f;
            a[i].y += f;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&v->r[0].p[i], &a[i]);
                copy_003CE4F8(&v->r[0].q[i], &b[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &a[i - 1], &a[i]);
                vec_add_ab(&t, &t, &a[i + 1]);
                vec_scale_us(&v->r[0].p[i], &t, 0.333f);
                vec_add_ab(&t, &b[i - 1], &b[i]);
                vec_add_ab(&t, &t, &b[i + 1]);
                vec_scale_us(&v->r[0].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003CE4F8(&v->r[1].p[i], &a[i]);
                copy_003CE4F8(&v->r[1].q[i], &b[i]);
            } else {
                vu0_v4 t;
                vec_add_ab(&t, &a[i - 1], &a[i]);
                vec_add_ab(&t, &t, &a[i + 1]);
                vec_scale_us(&v->r[1].p[i], &t, 0.333f);
                vec_add_ab(&t, &b[i - 1], &b[i]);
                vec_add_ab(&t, &t, &b[i + 1]);
                vec_scale_us(&v->r[1].q[i], &t, 0.333f);
            }
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            vec_random_direction_length(&t0, D_L20_001DEB88_003CCB38, D_L20_001DEB88_003CCB38);
            n = (s32)rand_range_us((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            v->idx[k] = n;
            copy_003CE4F8(&v->r[0].grid[0][k], &v->r[0].p[n]);
            copy_003CE4F8(&v->r[0].gvel[0][k], &v->r[0].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&v->r[0].gvel[j][k], 0.0f, D_L20_001DEB8C_003CCB38 * NTSC_FRAME_TIME);
                vec_add_ab(&v->r[0].grid[j][k], &v->r[0].grid[j - 1][k], &t0);
                vec_add_ab(&v->r[0].grid[j][k], &v->r[0].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        s32 k = 0;

        while (k < 4) {
            vu0_v4 t0;
            s32 n;
            s32 j;

            vec_random_direction_length(&t0, D_L20_001DEB88_003CCB38, D_L20_001DEB88_003CCB38);
            n = (s32)rand_range_us((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            v->idx[k] = n;
            copy_003CE4F8(&v->r[1].grid[0][k], &v->r[1].p[n]);
            copy_003CE4F8(&v->r[1].gvel[0][k], &v->r[1].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&v->r[1].gvel[j][k], 0.0f, D_L20_001DEB8C_003CCB38 * NTSC_FRAME_TIME);
                vec_add_ab(&v->r[1].grid[j][k], &v->r[1].grid[j - 1][k], &t0);
                vec_add_ab(&v->r[1].grid[j][k], &v->r[1].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        f32 d = vec_distance_xy_us(&obj->position.x, D_L20_001E2E00_003CCB38);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            v->r[0].ang[2] = obj->rotation.z;
            v->r[0].ang[1] = obj->rotation.y;
            v->r[0].ang[1] += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            v->r[0].ang[0] = rand_angle_us();
            matrix_from_angles_us(m, v->r[0].ang);
            copy_003CE4F8(&m[3], &obj->position);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[0].p[i], m);
                    copy_003CE4F8(&vel, &v->r[0].q[i]);
                    vel.w = D_L20_001DEBA0_003CCB38;
                    c = rand_below_us(2) ? D_L20_001DEBA8_003CCB38 : orb_spark_texture_b_us;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DEB94_003CCB38, D_L20_001DEB98_003CCB38, i >> 1, 0xF,
                        (rand_below_us(10) + 20), c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[0].grid[3][i], m);
                    copy_003CE4F8(&vel, &v->r[0].gvel[3][i]);
                    vel.w = D_L20_001DEBA0_003CCB38;
                    c = rand_below_us(2) ? D_L20_001DEBA8_003CCB38 : orb_spark_texture_b_us;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DEB94_003CCB38, D_L20_001DEB98_003CCB38, v->idx[i] >> 1, 0xF,
                        (rand_below_us(10) + 20), orb_spark_texture_b_us);
                }
            }
        }
    }
    {
        f32 d = vec_distance_xy_us(&obj->position.x, D_L20_001E2E00_003CCB38);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            v->r[1].ang[2] = obj->rotation.z;
            v->r[1].ang[1] = obj->rotation.y;
            v->r[1].ang[1] += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            v->r[1].ang[0] = rand_angle_us();
            matrix_from_angles_us(m, v->r[1].ang);
            copy_003CE4F8(&m[3], &obj->position);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[1].p[i], m);
                    copy_003CE4F8(&vel, &v->r[1].q[i]);
                    vel.w = D_L20_001DEBA0_003CCB38;
                    c = rand_below_us(2) ? D_L20_001DEBA8_003CCB38 : orb_spark_texture_b_us;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DEB94_003CCB38, D_L20_001DEB98_003CCB38, i >> 1, 0xF,
                        (rand_below_us(10) + 20), c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[1].grid[3][i], m);
                    copy_003CE4F8(&vel, &v->r[1].gvel[3][i]);
                    vel.w = D_L20_001DEBA0_003CCB38;
                    c = rand_below_us(2) ? D_L20_001DEBA8_003CCB38 : orb_spark_texture_b_us;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DEB94_003CCB38, D_L20_001DEB98_003CCB38, v->idx[i] >> 1, 0xF,
                        (rand_below_us(10) + 20), orb_spark_texture_b_us);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003CCB38 */
