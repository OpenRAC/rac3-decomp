#include "common.h"
#include "names/levels/data_22.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/variants/levels/22_mylon/gameplay/update_joba_pulse_controller.h"
#include "pvars/mylon.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L22_0034CAD8 */
extern s32 D_L22_001F2D80[];
extern s32 joba_ring_queued_frame_mylon;
__asm__(".extern D_L22_001E17C8, 16");
extern s32 level_frame_count;
__asm__(".extern D_L22_001DF8C0, 16");
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void joba_pulse_ring_draw(struct Moby *);

/* from rac2-decomp's func_L11_0045B5C8 */
void UpdateJobaPulseController(struct Moby *moby) {
    struct UpdateJobaPulseControllerVars *pvars = moby->pvar;
    u16 state_frames;
    s32 level;
    s32 old;
    s32 current;
    if (D_L22_001F2D80[0] != 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        pvars->unk_00 = 0x1000000;
        pvars->level = 1;
        pvars->unk_04 = 1;
        break;
    case 1:
        if (moby->state_time >= 0x2D) {
            moby->state_time = 0;
            pvars->unk_04 = -pvars->unk_04;
        }
        level = pvars->level + pvars->unk_04;
        old = joba_ring_queued_frame_mylon;
        current = level_frame_count;
        pvars->unk_00 = level << 24;
        pvars->level = level;
        if (old != current) {
            joba_ring_queued_frame_mylon = current;
            draw_callback2_add(joba_pulse_ring_draw, moby);
        }
        break;
    }
    state_frames = moby->state_time;
    if (state_frames <= 0xFFFE) {
        moby->state_time = state_frames + 1;
    }
}
/* localdecomp:end func_L22_0034CAD8 */

/* localdecomp:start func_L22_0034CBD8 */


__asm__(".extern D_L22_001DD200, 4");
__asm__(".extern D_L22_001DD230, 4");
__asm__(".extern D_L22_001DD210, 4");
__asm__(".extern D_L22_001DD240, 4");
__asm__(".extern D_L22_001DD280, 4");
extern s32 joba_ring_first_texture_mylon;
extern s32 joba_ring_second_texture_mylon;
extern s32 joba_ring_first_colour_mylon;
extern s32 joba_ring_second_colour_mylon;
extern s32 joba_ring_uvs_mylon;
extern s32 joba_ring_first_corners_mylon;
extern s32 joba_ring_second_corners_mylon;
extern void matrix_from_angles(void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern void mat4_multiply(void *, void *, void *);
extern void fx_quad_build(void *, s32, s32, void *, void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback: draws a ring of 0x30 steps of textured quads around the moby. A spin taken from
   the frame counter is applied only when the ring's bounding sphere is in view. */
void joba_pulse_ring_draw(struct Moby *moby) {
    JobaRingMatrixUs m0;
    JobaRingMatrixUs m1;
    JobaRingMatrixUs m2;
    JobaRingQuadUs quads[2];
    vu0_v4 angles;
    vu0_v4 pt;
    JobaRingStepMatrixUs m3;
    struct JobaPulseRingVars *tint;
    s32 i;
    s32 j;
    s32 k;
    s32 s;

    tint = moby->pvar;
    *(vu0_q *)&pt = 0;
    *(vu0_q *)&m2.r[3] = 0;
    m2.r[3].x = 30.0f;
    m2.r[3].w = 1.0f;
    pt.x = (f32)(level_frame_count % 500) / 600.0f;
    pt.x = (pt.x + pt.x) * 3.1415927f - 3.1415927f;
    angles = pt;
    matrix_from_angles(&m1, &angles);
    matrix_from_angles(&m0, &moby->rotation);
    m0.r[3] = moby->position;
    m0.r[3].w = 1.0f;
    vec4_transform(&pt, &m2.r[3], &m0);
    pt.w = 30.0f;
    if (sphere_frustum_classify(&pt, 512.0f) != -1) {
        mat4_multiply(&m0, &m0, &m1);
    }
    fx_quad_build(&quads[0], joba_ring_first_texture_mylon, joba_ring_first_colour_mylon, &joba_ring_uvs_mylon, &joba_ring_first_corners_mylon, 1);
    fx_quad_build(&quads[1], joba_ring_second_texture_mylon, joba_ring_second_colour_mylon, &joba_ring_uvs_mylon, &joba_ring_second_corners_mylon, 1);
    for (k = 0; k < 4; k++) {
        quads[0].c[k] += tint->unk_00;
        quads[1].c[k] += tint->unk_00;
    }
    qzero(&angles);
    angles.x = 0.1308997f;
    mat3_from_euler_vu0(&m2, &angles);
    matrix_multiply(&m3, &m2, &m2);
    for (i = 0; i < 0x30; i++) {
        s = (i & 1) ? 2 : 0;
        for (j = 0; j < 2; j++) {
            vec_rotate_by_matrix(&quads[j].v[s], &quads[j].v[s], &m3);
            vec_rotate_by_matrix(&quads[j].v[s + 1], &quads[j].v[s + 1], &m3);
            fx_quad_draw(&quads[j], &m0, 1);
        }
    }
}
/* localdecomp:end func_L22_0034CBD8 */
