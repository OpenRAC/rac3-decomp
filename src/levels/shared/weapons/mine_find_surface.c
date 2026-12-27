#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern u8 coll_hit_point_mp[];
extern s32 coll_line(f32 *, u8 *, s32, u8 *, s32);
extern void vec_scale(f32 *, void *, f32);

/* localdecomp:start func_L39_0053C110 */
#include "vu0.h"

__asm__(".extern D_L39_0024ADA8, 4");
extern s32 mine_coll_line_flags;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_v4 gravity;
} MineFindSurfaceVarsView;


/* Looks for the surface under pos along the shot's up direction. Writes the hit point to the
   output and returns 1, or copies pos and returns 0. */
s32 mine_find_surface(struct Moby *moby, vu0_q *out, vu0_q *pos) {
    vu0_v4 below;
    vu0_v4 above;
    vu0_v4 gravity;

    gravity = ((MineFindSurfaceVarsView *)moby->pvar)->gravity;
    vec_scale((f32 *)&below, &gravity, -30.0f);
    vec_add_ba(&below, &below, pos);
    vec_scale((f32 *)&above, &gravity, 0.5f);
    vec_add_ab(&above, &above, pos);
    if (coll_line((f32 *)&above, (u8 *)&below, mine_coll_line_flags | 2, 0, 0)) {
        *out = *(vu0_q *)coll_hit_point_mp;
        return 1;
    }
    *out = *pos;
    return 0;
}
/* localdecomp:end func_L39_0053C110 */
