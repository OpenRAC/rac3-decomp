#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "pvars/mylon.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern s32 D_L22_001DF8C0_0034C148;
extern void joba_pulse_ring_draw_us(struct Moby *);

/* localdecomp:start func_L22_0034C148 */


__asm__(".extern D_L22_001DD240_0034C148, 4");
__asm__(".extern D_L22_001DD270, 4");
__asm__(".extern D_L22_001DD250, 4");
__asm__(".extern D_L22_001DD280_0034C148, 4");
__asm__(".extern D_L22_001DD2C0, 4");
extern s32 D_L22_001DD240_0034C148;
extern s32 joba_pulse_ring_second_texture_us;
extern s32 joba_pulse_ring_first_colour_us;
extern s32 joba_pulse_ring_second_colour_us;
extern s32 joba_pulse_ring_uvs_us;
extern s32 D_L22_001DD280_0034C148;
extern s32 joba_pulse_ring_second_corners_us;
extern void matrix_from_angles_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void mat4_multiply_us(void *, void *, void *);
extern void fx_quad_build_us(void *, s32, s32, void *, void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void fx_quad_draw_us(void *, void *, s32);

/* Draws a spinning ring of 0x30 steps of fx_quad_draw quads around the moby, rotating two quad
 * records each step; the ring turns with a global frame counter and is drawn only when the sphere
 * is in view. */
void joba_pulse_ring_draw_us(struct Moby *p) {
    JobaRingMatrixUs m0;
    JobaRingMatrixUs m1;
    JobaRingMatrixUs m2;
    JobaRingQuadUs recs[2];
    vu0_v4 ang;
    vu0_v4 pt;
    JobaRingStepMatrixUs m3;
    struct JobaPulseRingVars *pv;
    s32 i;
    s32 j;
    s32 k;
    s32 s;

    pv = p->pvar;
    *(vu0_q *)&pt = 0;
    *(vu0_q *)&m2.r[3] = 0;
    m2.r[3].x = 30.0f;
    m2.r[3].w = 1.0f;
    pt.x = (f32)(D_L22_001DF8C0_0034C148 % 600) / 600.0f;
    pt.x = (pt.x + pt.x) * 3.1415927f - 3.1415927f;
    ang = pt;
    matrix_from_angles_us(&m1, &ang);
    matrix_from_angles_us(&m0, &p->rotation);
    m0.r[3] = p->position;
    m0.r[3].w = 1.0f;
    vec4_transform_us(&pt, &m2.r[3], &m0);
    pt.w = 30.0f;
    if (sphere_frustum_classify_us(&pt, 512.0f) != -1) {
        mat4_multiply_us(&m0, &m0, &m1);
    }
    fx_quad_build_us(&recs[0], D_L22_001DD240_0034C148, joba_pulse_ring_first_colour_us, &joba_pulse_ring_uvs_us, &D_L22_001DD280_0034C148, 1);
    fx_quad_build_us(&recs[1], joba_pulse_ring_second_texture_us, joba_pulse_ring_second_colour_us, &joba_pulse_ring_uvs_us, &joba_pulse_ring_second_corners_us, 1);
    for (k = 0; k < 4; k++) {
        recs[0].c[k] += pv->unk_00;
        recs[1].c[k] += pv->unk_00;
    }
    qzero(&ang);
    ang.x = 0.1308997f;
    mat3_from_euler_vu0_us(&m2, &ang);
    matrix_multiply_us(&m3, &m2, &m2);
    for (i = 0; i < 0x30; i++) {
        s = (i & 1) ? 2 : 0;
        for (j = 0; j < 2; j++) {
            vec_rotate_by_matrix_us(&recs[j].v[s], &recs[j].v[s], &m3);
            vec_rotate_by_matrix_us(&recs[j].v[s + 1], &recs[j].v[s + 1], &m3);
            fx_quad_draw_us(&recs[j], &m0, 1);
        }
    }
}
/* localdecomp:end func_L22_0034C148 */
