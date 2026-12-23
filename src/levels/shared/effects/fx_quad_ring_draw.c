#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_0041AE18 */
typedef struct {
    f32 v[9][4];
} FxRingQuad;
extern void vec_rotate_by_matrix(void *a0, void *a1, void *a2);
extern void matrix_multiply(void *a0, void *a1, void *a2);
extern void fx_quad_draw(void *a0, s32 a1, s32 a2);
/* Draws a ring or arc of quads: rotates each template quad's far edge by the matrix once, then
   draws it repeatedly, turning alternate edges by twice that rotation to make each next segment. */
void fx_quad_ring_draw(FxRingQuad *quads, s32 quad_count, void *half_step, s32 segments, s32 draw_arg) {
    f32 full_step[12];
    s32 i;
    s32 segment;
    s32 edge;
    s32 q;

    for (i = 0; i < quad_count; i++) {
        vec_rotate_by_matrix(quads[i].v[2], quads[i].v[2], half_step);
        vec_rotate_by_matrix(quads[i].v[3], quads[i].v[3], half_step);
    }
    matrix_multiply(full_step, half_step, half_step);
    for (segment = 0; segment < segments; segment++) {
        if (segment & 1) edge = 2; else edge = 0;
        for (q = 0; q < quad_count; q++) {
            vec_rotate_by_matrix(quads[q].v[edge], quads[q].v[edge], full_step);
            vec_rotate_by_matrix(quads[q].v[edge + 1], quads[q].v[edge + 1], full_step);
            fx_quad_draw(&quads[q], draw_arg, 1);
        }
    }
}
/* localdecomp:end func_L04_0041AE18 */
