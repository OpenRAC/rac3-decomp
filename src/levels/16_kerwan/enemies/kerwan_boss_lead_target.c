#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "structs/kerwan_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_003CBF50 */
#include "vu0.h"

extern u8 *moby_array;
extern u8 *path_table[];
extern f32 path_advance(void *, f32, f32, f32);
extern void path_point_offset(void *, void *, f32, f32);
extern void vec_scale(void *, void *, f32);

typedef struct {
    u8 pad0[0x1F0];
    s32 unk_1F0[3];
    s32 unk_1FC[3];
    u8 pad208[0xC];
    s16 unk_214;
    s16 unk_216;
} KerwanBossLeadVars;

/* Leads a throw at the hero's anchor moby: shifts the point by how far that moby will travel
   along its spline in the given number of frames, then subtracts the drift over the same time,
   and writes the result to the last vector. */
void kerwan_boss_lead_target(struct Moby *moby, vu0_v4 *point, void *drift, vu0_v4 *out_point, f32 frames)
{
    KerwanBossLeadVars *pvars = moby->pvar;
    s32 idx;
    struct Moby *node_moby;
    struct KerwanBossLeadNodeVars *node_pvars;
    u8 *spline;
    vu0_v4 future_point;
    vu0_v4 offset;
    f32 spline_pos;

    if (pvars->unk_214 != 0) {
        node_moby = moby_array + (pvars->unk_1FC[pvars->unk_216] << 8);
    } else {
        node_moby = moby_array + (pvars->unk_1F0[pvars->unk_216] << 8);
    }
    if (node_moby != 0) {
        node_pvars = node_moby->pvar;
        spline = path_table[node_pvars->path_index];
        spline_pos = path_advance(spline, node_pvars->position, node_pvars->unk_84 * frames, node_pvars->side_offset);
        path_point_offset(spline, &offset, spline_pos, node_pvars->side_offset);
        vec_sub_ba(&offset, &offset, &node_moby->position);
        vec_add_ab(&future_point, point, &offset);
    } else {
        *out_point = *point;
    }
    vec_scale(&offset, drift, frames);
    vec_sub_ab(out_point, &future_point, &offset);
}
/* localdecomp:end func_L16_003CBF50 */
