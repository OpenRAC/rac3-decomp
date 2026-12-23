#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"

/* localdecomp:start func_L16_003CBF50 */
#include "vu0.h"

extern u8 *moby_array;
extern u8 *path_table[];
extern f32 path_advance(void *, f32, f32, f32);
extern void path_point_offset(void *, void *, f32, f32);
extern void vec_scale(void *, void *, f32);

typedef struct {
    u8 pad0[0x1F0];
    s32 a1F0[3];
    s32 a1FC[3];
    u8 pad208[0xC];
    s16 h214;
    s16 h216;
} KerwanBossLeadVars;

/* Leads a throw at the hero's anchor moby: shifts the point by how far that moby will travel
   along its spline in the given number of frames, then subtracts the drift over the same time,
   and writes the result to the last vector. */
void kerwan_boss_lead_target(u8 *moby, vu0_v4 *point, void *drift, vu0_v4 *out_point, f32 frames)
{
    KerwanBossLeadVars *pvars = *(KerwanBossLeadVars **)(moby + 0x68);
    s32 idx;
    u8 *node_moby;
    u8 *node_pvars;
    u8 *spline;
    vu0_v4 future_point;
    vu0_v4 offset;
    f32 spline_pos;

    if (pvars->h214 != 0) {
        node_moby = moby_array + (pvars->a1FC[pvars->h216] << 8);
    } else {
        node_moby = moby_array + (pvars->a1F0[pvars->h216] << 8);
    }
    if (node_moby != 0) {
        node_pvars = *(u8 **)(node_moby + 0x68);
        spline = path_table[*(s32 *)(node_pvars + 0x78)];
        spline_pos = path_advance(spline, *(f32 *)(node_pvars + 0x88), *(f32 *)(node_pvars + 0x84) * frames, *(f32 *)(node_pvars + 0x8C));
        path_point_offset(spline, &offset, spline_pos, *(f32 *)(node_pvars + 0x8C));
        vec_sub_ba(&offset, &offset, node_moby + 0x10);
        vec_add_ab(&future_point, point, &offset);
    } else {
        *out_point = *point;
    }
    vec_scale(&offset, drift, frames);
    vec_sub_ab(out_point, &future_point, &offset);
}
/* localdecomp:end func_L16_003CBF50 */
