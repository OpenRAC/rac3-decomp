#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
#include "vu0.h"
extern s32 rand_below_us(s32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern vu0_v4 D_L20_001E2E00_003F0878;
extern void vec_random_direction_length(void *, f32, f32);

/* localdecomp:start func_L20_003F0878 */
/* from `twin_lightning_bolt_spawn` (same level) */
typedef struct {
    vu0_v4 p[32];
    vu0_v4 q[32];
    vu0_v4 grid[4][4];
    vu0_v4 gvel[4][4];
    f32 ang[3];
} Rope;

typedef struct {
    u8 pad0[0x28];
    s32 total;
    u8 pad2C[0x42 - 0x2C];
    s16 timer;
    u8 pad44[4];
    u8 idx[4];
    u8 pad4C[4];
    Rope r[2];
} V_003F2918;


extern s32 D_L20_001DF438_003F0878;
extern s32 D_L20_001DF43C_003F0878;
extern f32 D_L20_001DF410_003F0878;
extern f32 D_L20_001DF414_003F0878;
extern s32 D_L20_001DF41C_003F0878;
extern s32 D_L20_001DF420_003F0878;
extern f32 D_L20_001DF428_003F0878;
extern s32 D_L20_001DF430_003F0878;
extern s32 D_L20_001DF434_003F0878;
__asm__(".extern D_L20_001DF438_003F0878, 4");
__asm__(".extern D_L20_001DF43C_003F0878, 4");
__asm__(".extern D_L20_001DF410_003F0878, 4");
__asm__(".extern D_L20_001DF414_003F0878, 4");
__asm__(".extern D_L20_001DF41C_003F0878, 4");
__asm__(".extern D_L20_001DF420_003F0878, 4");
__asm__(".extern D_L20_001DF428_003F0878, 4");
__asm__(".extern D_L20_001DF430_003F0878, 4");
__asm__(".extern D_L20_001DF434_003F0878, 4");
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern f32 rand_angle_us(void);
extern void matrix_from_angles_us(void *, void *);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one vector (d = s). */
static __inline__ void copy_003F2918(vu0_v4 *d, vu0_v4 *s) {
    *d = *s;
}

/* Rebuilds the orb's two ribbons for a new strike: picks how long it lasts, lays 32 jittered and
   smoothed points and velocities along a random line, and starts four side branches from each. If
   the orb is at least 4 units from the point `final_boss_camera_position` (probably the camera),
   it also throws particles from points on each ribbon. */
void energy_orb_ribbons_reset_us(void *arg) {
    struct Moby *obj = arg;
    vu0_v4 a[32];
    vu0_v4 b[32];
    V_003F2918 *v;
    s32 r;
    f32 spread;

    obj->position.w = 1.0f;
    v = obj->pvar;
    r = rand_int_us(D_L20_001DF438_003F0878, D_L20_001DF43C_003F0878);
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
                vec_random_direction_length(&a[i], 0.0f, D_L20_001DF410_003F0878);
                vec_random_direction_length(&b[i], 0.0f, D_L20_001DF414_003F0878 * NTSC_FRAME_TIME);
            }
            a[i].w = 1.0f;
            a[i].y += f;
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy_003F2918(&v->r[0].p[i], &a[i]);
                copy_003F2918(&v->r[0].q[i], &b[i]);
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
                copy_003F2918(&v->r[1].p[i], &a[i]);
                copy_003F2918(&v->r[1].q[i], &b[i]);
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

            vec_random_direction_length(&t0, D_L20_001DF410_003F0878, D_L20_001DF410_003F0878);
            n = (s32)rand_range_us((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            v->idx[k] = n;
            copy_003F2918(&v->r[0].grid[0][k], &v->r[0].p[n]);
            copy_003F2918(&v->r[0].gvel[0][k], &v->r[0].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&v->r[0].gvel[j][k], 0.0f, D_L20_001DF414_003F0878 * NTSC_FRAME_TIME);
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

            vec_random_direction_length(&t0, D_L20_001DF410_003F0878, D_L20_001DF410_003F0878);
            n = (s32)rand_range_us((f32)k * 6.0f, (f32)(k + 1) * 6.0f) + 4;
            v->idx[k] = n;
            copy_003F2918(&v->r[1].grid[0][k], &v->r[1].p[n]);
            copy_003F2918(&v->r[1].gvel[0][k], &v->r[1].q[n]);
            for (j = 1; j < 4; j++) {
                vu0_v4 t1;
                vec_random_direction_length(&t1, 0.1f, 0.1f);
                vec_random_direction_length(&v->r[1].gvel[j][k], 0.0f, D_L20_001DF414_003F0878 * NTSC_FRAME_TIME);
                vec_add_ab(&v->r[1].grid[j][k], &v->r[1].grid[j - 1][k], &t0);
                vec_add_ab(&v->r[1].grid[j][k], &v->r[1].grid[j][k], &t1);
            }
            k++;
        }
    }
    {
        f32 d = vec_distance_xy_us(&obj->position, &D_L20_001E2E00_003F0878);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            v->r[0].ang[2] = obj->rotation.z;
            v->r[0].ang[1] = obj->rotation.y;
            v->r[0].ang[1] += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            v->r[0].ang[0] = rand_angle_us();
            matrix_from_angles_us(m, v->r[0].ang);
            copy_003F2918(&m[3], &obj->position);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[0].p[i], m);
                    copy_003F2918(&vel, &v->r[0].q[i]);
                    vel.w = D_L20_001DF428_003F0878;
                    c = rand_below_us(2) ? D_L20_001DF430_003F0878 : D_L20_001DF434_003F0878;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DF41C_003F0878, D_L20_001DF420_003F0878, i >> 1, 0xF,
                        (rand_below_us(10) + 20), c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[0].grid[3][i], m);
                    copy_003F2918(&vel, &v->r[0].gvel[3][i]);
                    vel.w = D_L20_001DF428_003F0878;
                    c = rand_below_us(2) ? D_L20_001DF430_003F0878 : D_L20_001DF434_003F0878;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DF41C_003F0878, D_L20_001DF420_003F0878, v->idx[i] >> 1, 0xF,
                        (rand_below_us(10) + 20), D_L20_001DF434_003F0878);
                }
            }
        }
    }
    {
        f32 d = vec_distance_xy_us(&obj->position, &D_L20_001E2E00_003F0878);

        if (d >= 4.0f) {
            vu0_v4 m[4];
            vu0_v4 out;
            vu0_v4 vel;

            v->r[1].ang[2] = obj->rotation.z;
            v->r[1].ang[1] = obj->rotation.y;
            v->r[1].ang[1] += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            v->r[1].ang[0] = rand_angle_us();
            matrix_from_angles_us(m, v->r[1].ang);
            copy_003F2918(&m[3], &obj->position);
            {
                s32 i;

                for (i = 0; i < 32; i += 8) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[1].p[i], m);
                    copy_003F2918(&vel, &v->r[1].q[i]);
                    vel.w = D_L20_001DF428_003F0878;
                    c = rand_below_us(2) ? D_L20_001DF430_003F0878 : D_L20_001DF434_003F0878;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DF41C_003F0878, D_L20_001DF420_003F0878, i >> 1, 0xF,
                        (rand_below_us(10) + 20), c);
                }
            }
            {
                s32 i;

                for (i = 0; i < 2; i++) {
                    s32 c;

                    vec4_transform_us(&out, &v->r[1].grid[3][i], m);
                    copy_003F2918(&vel, &v->r[1].gvel[3][i]);
                    vel.w = D_L20_001DF428_003F0878;
                    c = rand_below_us(2) ? D_L20_001DF430_003F0878 : D_L20_001DF434_003F0878;
                    particle_spawn_three_phase_us(&out, &vel, &vel, D_L20_001DF41C_003F0878, D_L20_001DF420_003F0878, v->idx[i] >> 1, 0xF,
                        (rand_below_us(10) + 20), D_L20_001DF434_003F0878);
                }
            }
        }
    }
}
/* localdecomp:end func_L20_003F0878 */
