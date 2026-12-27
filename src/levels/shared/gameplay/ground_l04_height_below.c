#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L04_00455AF8 */
extern f32 coll_hit_position[];
extern s32 coll_line(GatlingVec4 *a0, GatlingVec4 *a1, s32 a2, s32 a3, s32 t0);
/* Casts a line from 64 units above pos down to half a unit below it and returns the hit height,
   or the top of the line if nothing is hit. */
f32 ground_l04_height_below(vu0_q *pos) {
    GatlingVec4 line_end;
    GatlingVec4 line_start;
    line_start.q = *pos; line_end.q = *pos; line_start.f[2] += 64.01f; line_end.f[2] -= 0.5f;
    if (coll_line(&line_start, &line_end, 18, 0, 0) != 0) {
        return coll_hit_position[2];
    }
    return line_start.f[2];
}
/* localdecomp:end func_L04_00455AF8 */
