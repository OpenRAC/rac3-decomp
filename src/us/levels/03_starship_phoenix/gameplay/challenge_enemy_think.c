#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_00330100 */
#include "vu0.h"
extern f32 D_001DD150_sda[2];
__asm__(".extern D_001DD150_sda, 8");
extern long fx_tex0_us(s32);
extern void random_point_near_us(s32, unsigned long);
extern void fx_quad_draw_us(void *, s32, s32);

/* corner i of the quad: 0 and 1 on the left, 1 and 3 at the top */
static __inline__ s32 left_003307D0(s32 i) { return i < 2; }
static __inline__ s32 top_003307D0(s32 i) { return i & 1; }

/* Draws a large flat four-cornered surface centered on the moby (corners 75 units out along x and
   y): a still layer and then a scrolling one. */
void challenge_draw_scrolling_plane_us(void *arg) {
    struct Moby *a = arg;
    ChallengePlaneVars *s = a->pvar;
    vu0_v4 pos;
    ChallengePlaneQuad q;
    f32 off[4];
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    for (i = 0; i < 2; i++) {
        s->scroll[i] = s->scroll[i] + D_001DD150_sda[i];
        if (s->scroll[i] > 1.0f) s->scroll[i] = s->scroll[i] - 1.0f;
    }
    pos = a->position;
    q.tex0 = fx_tex0_us(s->unk_FC + 0x64);
    q.unk_80 = 0xFF9000000260L;
    q.unk_88 = 0x800000006AL;
    q.unk_70 = 0;
    q.color[3] = (s32)0xFFFF8040;
    q.color[2] = (s32)0xFFFF8040;
    q.color[1] = (s32)0xFFFF8040;
    q.color[0] = (s32)0xFFFF8040;
    for (j = 0; j < 4; j++) {
        if (left_003307D0(j)) q.uv[j][0] = -7.0f; else q.uv[j][0] = 7.0f;
        if (top_003307D0(j)) q.uv[j][1] = -7.0f; else q.uv[j][1] = 7.0f;
    }
    for (k = 0; k < 4; k++) {
        qzero(off);
        {
            s32 axis = (u32)(k - 1) < 2;
            f32 sign = left_003307D0(k) ? 1.0f : -1.0f;
            off[axis] = sign * 75.0f;
        }
        vec_add_ab(&q.v[k], &pos, off);
    }
    random_point_near_us(0x47, 0x51001);
    fx_quad_draw_us(&q, 0, 0);
    q.tex0 = fx_tex0_us(s->unk_FC + 0x64);
    q.unk_88 = 0x8000000058L;
    for (m = 0; m < 4; m++) {
        q.uv[m][0] = s->scroll[0] + (left_003307D0(m) ? -6.0f : 6.0f);
        q.uv[m][1] = s->scroll[1] + (top_003307D0(m) ? -6.0f : 6.0f);
    }
    fx_quad_draw_us(&q, 0, 0);
    random_point_near_us(0x47, 0x5360B);
}
/* localdecomp:end func_L03_00330100 */
