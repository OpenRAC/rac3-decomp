#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
extern f32 vec_distance_xy_us(f32 *, f32 *);
#include "vu0.h"
#include "structs/render_types.h"
extern u8 D_L20_001E2E00_003E6638[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);

/* localdecomp:start func_L20_003E6638 */

extern s32 D_L20_001DF240_003E6638;
__asm__(".extern D_L20_001DF240_003E6638, 4");
extern s32 green_orb_bolt_life_max_us;
__asm__(".extern D_L20_001DF244, 4");
extern f32 D_L20_001DF218_003E6638;
__asm__(".extern D_L20_001DF218_003E6638, 4");
extern f32 D_L20_001DF21C_003E6638;
__asm__(".extern D_L20_001DF21C_003E6638, 4");
extern f32 D_L20_001DF230_003E6638;
__asm__(".extern D_L20_001DF230_003E6638, 4");
extern s32 green_orb_spark_texture_a_us;
__asm__(".extern D_L20_001DF238, 4");
extern s32 D_L20_001DF23C_003E6638;
__asm__(".extern D_L20_001DF23C_003E6638, 4");
extern s32 D_L20_001DF224_003E6638;
__asm__(".extern D_L20_001DF224_003E6638, 4");
extern s32 D_L20_001DF228_003E6638;
__asm__(".extern D_L20_001DF228_003E6638, 4");
extern s32 rand_int_us(s32, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void matrix_from_angles_us(void *, void *);
extern s32 rand_below_us(s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void vcopy_003E84B0(vu0_v4 *d, vu0_v4 *s)
{
    *(vu0_q *)d = *(vu0_q *)s;
}

/* the two-set version of `obani_trooper_shot_build_arc` */
void green_orb_lightning_build_us(struct Moby *p) {
    vu0_v4 a[32];
    vu0_v4 b[32];
    GreenOrbLightningBuildView *s;
    s32 r;
    s32 n1;
    s32 n2;
    f32 h;
    f32 f;
    s32 i;
    s32 j0;
    s32 j1;
    s32 col0;
    s32 row0;
    s32 col1;
    s32 row1;
    s32 pt0;
    s32 br0;
    s32 pt1;
    s32 br1;

    s = p->pvar;
    n1 = D_L20_001DF240_003E6638;
    n2 = green_orb_bolt_life_max_us;
    p->position.w = 1.0f;
    r = rand_int_us(n1, n2);
    s->life = (s16)r;
    s->count = r;
    h = rand_range_us(4.0f, 5.0f);
    for (i = 0; i < 32; i++) {
        f = (f32)i / 31.0f;
        f = (0.5f - f) * h;
        if (i < 3 || i > 28) {
            qzero(&a[i]);
            qzero(&b[i]);
        } else {
            vec_random_direction_length(&a[i], 0.0f, D_L20_001DF218_003E6638);
            vec_random_direction_length(&b[i], 0.0f, D_L20_001DF21C_003E6638 * NTSC_FRAME_TIME);
        }
        a[i].w = 1.0f;
        a[i].y += f;
    }
    for (j0 = 0; j0 < 32; j0++) {
        vu0_v4 t;

        if (j0 == 0 || j0 == 31) {
            vcopy_003E84B0(&s->set[0].pos[j0], &a[j0]);
            vcopy_003E84B0(&s->set[0].vel[j0], &b[j0]);
        } else {
            vec_add_ab(&t, &a[j0 - 1], &a[j0]);
            vec_add_ab(&t, &t, &a[j0 + 1]);
            vec_scale_us(&s->set[0].pos[j0], &t, 0.333f);
            vec_add_ba(&t, &b[j0 - 1], &b[j0]);
            vec_add_ba(&t, &t, &b[j0 + 1]);
            vec_scale_us(&s->set[0].vel[j0], &t, 0.333f);
        }
    }
    for (j1 = 0; j1 < 32; j1++) {
        vu0_v4 t;

        if (j1 == 0 || j1 == 31) {
            vcopy_003E84B0(&s->set[1].pos[j1], &a[j1]);
            vcopy_003E84B0(&s->set[1].vel[j1], &b[j1]);
        } else {
            vec_add_ab(&t, &a[j1 - 1], &a[j1]);
            vec_add_ab(&t, &t, &a[j1 + 1]);
            vec_scale_us(&s->set[1].pos[j1], &t, 0.333f);
            vec_add_ba(&t, &b[j1 - 1], &b[j1]);
            vec_add_ba(&t, &t, &b[j1 + 1]);
            vec_scale_us(&s->set[1].vel[j1], &t, 0.333f);
        }
    }
    {
        /* scratch vectors of the grids and of set 0's bolt (C++ block scope: freed for set 1's) */
        vu0_v4 t;
        vu0_v4 u;

        {
            for (col0 = 0; col0 < 4; col0++) {
                s32 k;

                vec_random_direction_length(&t, D_L20_001DF218_003E6638, D_L20_001DF218_003E6638);
                k = (s32)rand_range_us((f32)col0 * 6.0f, (f32)(col0 + 1) * 6.0f) + 4;
                s->idx[col0] = k;
                vcopy_003E84B0(&s->set[0].g[0][col0], &s->set[0].pos[k]);
                vcopy_003E84B0(&s->set[0].g[4][col0], &s->set[0].vel[k]);
                for (row0 = 1; row0 < 4; row0++) {
                    vec_random_direction_length(&u, 0.1f, 0.1f);
                    vec_random_direction_length(&s->set[0].g[row0 + 4][col0], 0.0f, D_L20_001DF21C_003E6638 * NTSC_FRAME_TIME);
                    vec_add_ab(&s->set[0].g[row0][col0], &s->set[0].g[row0 - 1][col0], &t);
                    vec_add_ab(&s->set[0].g[row0][col0], &s->set[0].g[row0][col0], &u);
                }
            }
            for (col1 = 0; col1 < 4; col1++) {
                s32 k;

                vec_random_direction_length(&t, D_L20_001DF218_003E6638, D_L20_001DF218_003E6638);
                k = (s32)rand_range_us((f32)col1 * 6.0f, (f32)(col1 + 1) * 6.0f) + 4;
                s->idx[col1] = k;
                vcopy_003E84B0(&s->set[1].g[0][col1], &s->set[1].pos[k]);
                vcopy_003E84B0(&s->set[1].g[4][col1], &s->set[1].vel[k]);
                for (row1 = 1; row1 < 4; row1++) {
                    vec_random_direction_length(&u, 0.1f, 0.1f);
                    vec_random_direction_length(&s->set[1].g[row1 + 4][col1], 0.0f, D_L20_001DF21C_003E6638 * NTSC_FRAME_TIME);
                    vec_add_ab(&s->set[1].g[row1][col1], &s->set[1].g[row1 - 1][col1], &t);
                    vec_add_ab(&s->set[1].g[row1][col1], &s->set[1].g[row1][col1], &u);
                }
            }
        }
        if (vec_distance_xy_us(&p->position.x, (f32 *)D_L20_001E2E00_003E6638) >= 4.0f) {
            vu0_v4 m[4];

            s->set[0].rot.z = p->rotation.z;
            s->set[0].rot.y = p->rotation.y;
            s->set[0].rot.y += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            s->set[0].rot.x = rand_angle_us();
            matrix_from_angles_us(m, &s->set[0].rot);
            m[3] = *(vu0_v4 *)&p->position;
            for (pt0 = 0; pt0 < 32; pt0 += 8) {
                s32 color;

                vec4_transform_us(&t, &s->set[0].pos[pt0], m);
                vcopy_003E84B0(&u, &s->set[0].vel[pt0]);
                u.w = D_L20_001DF230_003E6638;
                color = rand_below_us(2) ? green_orb_spark_texture_a_us : D_L20_001DF23C_003E6638;
                particle_spawn_three_phase_us(&t, &u, &u, D_L20_001DF224_003E6638, D_L20_001DF228_003E6638, pt0 >> 1, 15,
                                  (rand_below_us(10) + 20), color);
            }
            for (br0 = 0; br0 < 2; br0++) {
                s32 color;

                vec4_transform_us(&t, &s->set[0].g[3][br0], m);
                vcopy_003E84B0(&u, &s->set[0].g[7][br0]);
                u.w = D_L20_001DF230_003E6638;
                color = rand_below_us(2) ? green_orb_spark_texture_a_us : D_L20_001DF23C_003E6638;   /* unused: branches pass D_L20_001DF23C_003E6638 */
                particle_spawn_three_phase_us(&t, &u, &u, D_L20_001DF224_003E6638, D_L20_001DF228_003E6638, s->idx[br0] >> 1, 15,
                                  (rand_below_us(10) + 20), D_L20_001DF23C_003E6638);
            }
        }
    }
    if (vec_distance_xy_us(&p->position.x, (f32 *)D_L20_001E2E00_003E6638) >= 4.0f) {
        vu0_v4 m[4];
        vu0_v4 t;
        vu0_v4 u;

        s->set[1].rot.z = p->rotation.z;
        s->set[1].rot.y = p->rotation.y;
        s->set[1].rot.y += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
        s->set[1].rot.x = rand_angle_us();
        matrix_from_angles_us(m, &s->set[1].rot);
        m[3] = *(vu0_v4 *)&p->position;
        for (pt1 = 0; pt1 < 32; pt1 += 8) {
            s32 color;

            vec4_transform_us(&t, &s->set[1].pos[pt1], m);
            vcopy_003E84B0(&u, &s->set[1].vel[pt1]);
            u.w = D_L20_001DF230_003E6638;
            color = rand_below_us(2) ? green_orb_spark_texture_a_us : D_L20_001DF23C_003E6638;
            particle_spawn_three_phase_us(&t, &u, &u, D_L20_001DF224_003E6638, D_L20_001DF228_003E6638, pt1 >> 1, 15,
                              (rand_below_us(10) + 20), color);
        }
        for (br1 = 0; br1 < 2; br1++) {
            s32 color;

            vec4_transform_us(&t, &s->set[1].g[3][br1], m);
            vcopy_003E84B0(&u, &s->set[1].g[7][br1]);
            u.w = D_L20_001DF230_003E6638;
            color = rand_below_us(2) ? green_orb_spark_texture_a_us : D_L20_001DF23C_003E6638;   /* unused: branches pass D_L20_001DF23C_003E6638 */
            particle_spawn_three_phase_us(&t, &u, &u, D_L20_001DF224_003E6638, D_L20_001DF228_003E6638, s->idx[br1] >> 1, 15,
                              (rand_below_us(10) + 20), D_L20_001DF23C_003E6638);
        }
    }
}
/* localdecomp:end func_L20_003E6638 */
