#include "common.h"

/* localdecomp:start func_L16_003CBF50 */
#include "vu0.h"

extern u8 *D_L16_001E015C;
extern u8 *D_L16_0021ED00[];
extern f32 func_L16_00345DE8(void *, f32, f32, f32);
extern void func_L16_00345F50(void *, void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);

typedef struct {
    u8 pad0[0x1F0];
    s32 a1F0[3];
    s32 a1FC[3];
    u8 pad208[0xC];
    s16 h214;
    s16 h216;
} S_003CBF50;

/* Leads a throw at the hero's anchor moby: shifts the point by how far that moby will travel
   along its spline in the given number of frames, then subtracts the drift over the same time,
   and writes the result to the last vector. */
void func_L16_003CBF50(u8 *moby, vu0_v4 *point, void *drift, vu0_v4 *out_point, f32 frames)
{
    S_003CBF50 *pvars = *(S_003CBF50 **)(moby + 0x68);
    s32 idx;
    u8 *node_moby;
    u8 *node_pvars;
    u8 *spline;
    vu0_v4 future_point;
    vu0_v4 offset;
    f32 spline_pos;

    if (pvars->h214 != 0) {
        node_moby = D_L16_001E015C + (pvars->a1FC[pvars->h216] << 8);
    } else {
        node_moby = D_L16_001E015C + (pvars->a1F0[pvars->h216] << 8);
    }
    if (node_moby != 0) {
        node_pvars = *(u8 **)(node_moby + 0x68);
        spline = D_L16_0021ED00[*(s32 *)(node_pvars + 0x78)];
        spline_pos = func_L16_00345DE8(spline, *(f32 *)(node_pvars + 0x88), *(f32 *)(node_pvars + 0x84) * frames, *(f32 *)(node_pvars + 0x8C));
        func_L16_00345F50(spline, &offset, spline_pos, *(f32 *)(node_pvars + 0x8C));
        vec_sub_ba(&offset, &offset, node_moby + 0x10);
        vec_add_ab(&future_point, point, &offset);
    } else {
        *out_point = *point;
    }
    func_0038CE20(&offset, drift, frames);
    vec_sub_ab(out_point, &future_point, &offset);
}
/* localdecomp:end func_L16_003CBF50 */
