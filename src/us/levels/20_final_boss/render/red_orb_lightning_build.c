#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/render_types.h"
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);

/* localdecomp:start func_L20_003E45C8 */

extern s32 D_L20_001DF198_003E45C8;
__asm__(".extern D_L20_001DF198_003E45C8, 4");
extern s32 D_L20_001DF19C_003E45C8;
__asm__(".extern D_L20_001DF19C_003E45C8, 4");
extern f32 D_L20_001DF170_003E45C8;
__asm__(".extern D_L20_001DF170_003E45C8, 4");
extern f32 D_L20_001DF174_003E45C8;
__asm__(".extern D_L20_001DF174_003E45C8, 4");
extern f32 D_L20_001DF188_003E45C8;
__asm__(".extern D_L20_001DF188_003E45C8, 4");
extern s32 D_L20_001DF190_003E45C8;
__asm__(".extern D_L20_001DF190_003E45C8, 4");
extern s32 red_orb_spark_texture_b_us;
__asm__(".extern D_L20_001DF194, 4");
extern s32 D_L20_001DF17C_003E45C8;
__asm__(".extern D_L20_001DF17C_003E45C8, 4");
extern s32 D_L20_001DF180_003E45C8;
__asm__(".extern D_L20_001DF180_003E45C8, 4");
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void matrix_from_angles_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_angle_us(void);
extern f32 vec_distance_xy_us(f32 *, f32 *);
extern u8 D_L20_001E2E00_003E45C8[];
__asm__(".extern D_L20_001E2E00_003E45C8, 16");

/*
 * The vector class's assignment (an inline operator= in the original C++): *d = *p
 * `red_orb_lightning_build_us`: builds the final boss's two lightning bolts (32 smoothed points
 * each, plus four branches of eight points) and spawns the bolt effects
 * (`particle_spawn_three_phase_us`) along them when the moby is at least 4 units from
 * D_L20_001E2E00_003E45C8.
 */
static __inline__ void cp_003E6378(vu0_v4 *d, vu0_v4 *p) {
    *d = *p;
}

/* Builds the arcs of the red orb's lightning for this frame and spawns its sparks. */
void red_orb_lightning_build_us(void *pv) {
    struct Moby *p = pv;
    RedOrbBoltVars *s;
    vu0_v4 pos[32];    /* the bolt's 32 points */
    vu0_v4 vel[32];    /* and their drift */
    vu0_v4 t;
    vu0_v4 r;
    vu0_v4 x;
    vu0_v4 y;
    vu0_v4 z;
    vu0_v4 w;
    f32 h;

    s = p->pvar;
    {
        s32 lo = D_L20_001DF198_003E45C8;
        s32 hi = D_L20_001DF19C_003E45C8;

        p->position.w = 1.0f;
        s->unk_08 = s->count = rand_int_us(lo, hi);
    }
    h = rand_range_us(4.0f, 5.0f);
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            f32 d = i / 31.0f;

            d = (0.5f - d) * h;

            if (i < 3 || i > 28) {
                qzero(&pos[i]);
                qzero(&vel[i]);
            } else {
                vec_random_direction_length(&pos[i], 0.0f, D_L20_001DF170_003E45C8);
                vec_random_direction_length(&vel[i], 0.0f, D_L20_001DF174_003E45C8 * NTSC_FRAME_TIME);
            }
            pos[i].w = 1.0f;
            pos[i].y += d;
        }
    }
    {
        s32 j;

        for (j = 0; j < 32; j++) {
            if (j == 0 || j == 31) {
                cp_003E6378(&s->set[0].v[j], &pos[j]);
                cp_003E6378(&s->set[0].v[j + 32], &vel[j]);
            } else {
                vec_add_ab(&t, &pos[j - 1], &pos[j]);
                vec_add_ab(&t, &t, &pos[j + 1]);
                vec_scale_us(&s->set[0].v[j], &t, 0.333f);
                vec_add_ba(&t, &vel[j - 1], &vel[j]);
                vec_add_ba(&t, &t, &vel[j + 1]);
                vec_scale_us(&s->set[0].v[j + 32], &t, 0.333f);
            }
        }
    }
    {
        s32 j;

        for (j = 0; j < 32; j++) {
            if (j == 0 || j == 31) {
                cp_003E6378(&s->set[1].v[j], &pos[j]);
                cp_003E6378(&s->set[1].v[j + 32], &vel[j]);
            } else {
                vec_add_ab(&t, &pos[j - 1], &pos[j]);
                vec_add_ab(&t, &t, &pos[j + 1]);
                vec_scale_us(&s->set[1].v[j], &t, 0.333f);
                vec_add_ba(&t, &vel[j - 1], &vel[j]);
                vec_add_ba(&t, &t, &vel[j + 1]);
                vec_scale_us(&s->set[1].v[j + 32], &t, 0.333f);
            }
        }
    }
    {
        s32 k;

        for (k = 0; k < 4; k++) {
            s32 n;

            vec_random_direction_length(&t, D_L20_001DF170_003E45C8, D_L20_001DF170_003E45C8);
            n = (s32)rand_range_us(k * 6.0f, (k + 1) * 6.0f) + 4;
            s->idx[k] = n;
            cp_003E6378(&s->set[0].w[0][k], &s->set[0].v[n]);
            cp_003E6378(&s->set[0].w[4][k], &s->set[0].v[n + 32]);
            {
                s32 m;

                for (m = 1; m < 4; m++) {
                    vec_random_direction_length(&r, 0.1f, 0.1f);
                    vec_random_direction_length(&s->set[0].w[m + 4][k], 0.0f, D_L20_001DF174_003E45C8 * NTSC_FRAME_TIME);
                    vec_add_ab(&s->set[0].w[m][k], &s->set[0].w[m - 1][k], &t);
                    vec_add_ba(&s->set[0].w[m][k], &s->set[0].w[m][k], &r);
                }
            }
        }
    }
    {
        s32 l;

        for (l = 0; l < 4; l++) {
            s32 n;

            vec_random_direction_length(&t, D_L20_001DF170_003E45C8, D_L20_001DF170_003E45C8);
            n = (s32)rand_range_us(l * 6.0f, (l + 1) * 6.0f) + 4;
            s->idx[l] = n;
            cp_003E6378(&s->set[1].w[0][l], &s->set[1].v[n]);
            cp_003E6378(&s->set[1].w[4][l], &s->set[1].v[n + 32]);
            {
                s32 m;

                for (m = 1; m < 4; m++) {
                    vec_random_direction_length(&r, 0.1f, 0.1f);
                    vec_random_direction_length(&s->set[1].w[m + 4][l], 0.0f, D_L20_001DF174_003E45C8 * NTSC_FRAME_TIME);
                    vec_add_ab(&s->set[1].w[m][l], &s->set[1].w[m - 1][l], &t);
                    vec_add_ba(&s->set[1].w[m][l], &s->set[1].w[m][l], &r);
                }
            }
        }
    }
    if (vec_distance_xy_us(&p->position.x, (f32 *)D_L20_001E2E00_003E45C8) >= 4.0f) {
        s->set[0].ang.z = p->rotation.z;
        s->set[0].ang.y = p->rotation.y;
        s->set[0].ang.y += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
        s->set[0].ang.x = rand_angle_us();
        matrix_from_angles_us(&x, &s->set[0].ang);
        cp_003E6378(&w, &p->position);
        {
            s32 i;

            for (i = 0; i < 32; i += 8) {
                s32 col;

                vec4_transform_us(&t, &s->set[0].v[i], &x);
                cp_003E6378(&r, &s->set[0].v[i + 32]);
                r.w = D_L20_001DF188_003E45C8;
                col = rand_below_us(2) ? D_L20_001DF190_003E45C8 : red_orb_spark_texture_b_us;
                particle_spawn_three_phase_us(&t, &r, &r, D_L20_001DF17C_003E45C8, D_L20_001DF180_003E45C8, i >> 1, 15,
                                  rand_below_us(10) + 20, col);
            }
        }
        {
            s32 m;

            for (m = 0; m < 2; m++) {
                s32 col;

                vec4_transform_us(&t, &s->set[0].w[3][m], &x);
                cp_003E6378(&r, &s->set[0].w[7][m]);
                r.w = D_L20_001DF188_003E45C8;
                col = rand_below_us(2) ? D_L20_001DF190_003E45C8 : red_orb_spark_texture_b_us;
                particle_spawn_three_phase_us(&t, &r, &r, D_L20_001DF17C_003E45C8, D_L20_001DF180_003E45C8, s->idx[m] >> 1, 15,
                                  rand_below_us(10) + 20, red_orb_spark_texture_b_us);
            }
        }
    }
    if (vec_distance_xy_us(&p->position.x, (f32 *)D_L20_001E2E00_003E45C8) >= 4.0f) {
        s->set[1].ang.z = p->rotation.z;
        s->set[1].ang.y = p->rotation.y;
        s->set[1].ang.y += rand_range_signed_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
        s->set[1].ang.x = rand_angle_us();
        matrix_from_angles_us(&t, &s->set[1].ang);
        cp_003E6378(&y, &p->position);
        {
            s32 i;

            for (i = 0; i < 32; i += 8) {
                s32 col;

                vec4_transform_us(&z, &s->set[1].v[i], &t);
                cp_003E6378(&w, &s->set[1].v[i + 32]);
                w.w = D_L20_001DF188_003E45C8;
                col = rand_below_us(2) ? D_L20_001DF190_003E45C8 : red_orb_spark_texture_b_us;
                particle_spawn_three_phase_us(&z, &w, &w, D_L20_001DF17C_003E45C8, D_L20_001DF180_003E45C8, i >> 1, 15,
                                  rand_below_us(10) + 20, col);
            }
        }
        {
            s32 m;

            for (m = 0; m < 2; m++) {
                s32 col;

                vec4_transform_us(&z, &s->set[1].w[3][m], &t);
                cp_003E6378(&w, &s->set[1].w[7][m]);
                w.w = D_L20_001DF188_003E45C8;
                col = rand_below_us(2) ? D_L20_001DF190_003E45C8 : red_orb_spark_texture_b_us;
                particle_spawn_three_phase_us(&z, &w, &w, D_L20_001DF17C_003E45C8, D_L20_001DF180_003E45C8, s->idx[m] >> 1, 15,
                                  rand_below_us(10) + 20, red_orb_spark_texture_b_us);
            }
        }
    }
}
/* localdecomp:end func_L20_003E45C8 */
