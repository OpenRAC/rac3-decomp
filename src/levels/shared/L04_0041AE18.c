#include "common.h"

/* localdecomp:start func_L04_0041AE18 */
typedef struct {
    f32 v[9][4];
} S418580;
extern void func_0038D000(void *a0, void *a1, void *a2);
extern void func_0038D5F0(void *a0, void *a1, void *a2);
extern void func_003D2DA0(void *a0, s32 a1, s32 a2);
/* Draws a ring or arc of quads: rotates each template quad's far edge by the matrix once, then
   draws it repeatedly, turning alternate edges by twice that rotation to make each next segment. */
void func_L04_0041AE18(S418580 *quads, s32 quad_count, void *half_step, s32 segments, s32 draw_arg) {
    f32 full_step[12];
    s32 i;
    s32 segment;
    s32 edge;
    s32 q;

    for (i = 0; i < quad_count; i++) {
        func_0038D000(quads[i].v[2], quads[i].v[2], half_step);
        func_0038D000(quads[i].v[3], quads[i].v[3], half_step);
    }
    func_0038D5F0(full_step, half_step, half_step);
    for (segment = 0; segment < segments; segment++) {
        if (segment & 1) edge = 2; else edge = 0;
        for (q = 0; q < quad_count; q++) {
            func_0038D000(quads[q].v[edge], quads[q].v[edge], full_step);
            func_0038D000(quads[q].v[edge + 1], quads[q].v[edge + 1], full_step);
            func_003D2DA0(&quads[q], draw_arg, 1);
        }
    }
}
/* localdecomp:end func_L04_0041AE18 */
