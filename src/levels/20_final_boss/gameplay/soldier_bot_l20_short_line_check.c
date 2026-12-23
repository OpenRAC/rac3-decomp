#include "common.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/level_20.h"
#include "vu0.h"

/* localdecomp:start func_L20_003FEFC0 */
extern void vec_set_length(void *, void *, f32);
extern u8 *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern u8 *coll_hit_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);

/* Casts a short line (3 units, flattened) from height h above the moby toward the point at pvars
   +0x220. Returns 1 if nothing is in the way, or if the moby hit is the target or has class
   0x1E02; else 0. */
s32 soldier_bot_l20_short_line_check(u8 *moby, f32 height)
{
    vu0_v4 start;
    vu0_v4 end;
    u8 *pvars;
    u8 *hit_moby;
    s32 result;
    *(vu0_q *)&start = *(vu0_q *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    start.z += height;
    vec_sub_ba(&end, pvars + 0x220, &start);
    end.z = 0.0f;
    vec_set_length(&end, &end, 3.0f);
    vec_add_ab(&end, &end, &start);
    if (coll_line(&start, &end, 0x10, moby, 0) == 0) {
        return 1;
    }
    hit_moby = coll_hit_moby[0];
    result = 0;
    if (hit_moby != 0 && (*(s16 *)(hit_moby + 0xAA) == 7682 || hit_moby == *(u8 **)(pvars + 0x230))) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L20_003FEFC0 */
