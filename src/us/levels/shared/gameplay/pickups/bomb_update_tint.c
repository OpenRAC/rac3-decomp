#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L01_002F9A40 */
extern void timer_tick_us(void *);

/*
 * Ticks the timer in the object's sub-struct and sets the packed color by blending from a
 * red-orange tint toward gray (128,128,128) as the timer counts from 30 down to 0.
 */
void bomb_update_tint_us(struct Moby *obj) {
    struct BombVars *sub = obj->pvar;
    vu0_v4 v;
    f32 t;
    s32 x;
    s32 y;
    s32 z;

    *(vu0_q *)&v = 0;
    v.x = 128.0f;
    v.y = 128.0f;
    v.z = 128.0f;
    v.w = 255.0f;
    timer_tick_us(&sub->bounces);
    t = (f32) sub->bounces / 30.0f;
    x = (v.x - 255.0f) * t + 255.0f;
    y = (v.y - 64.0f) * t + 64.0f;
    z = (v.z - 64.0f) * t + 64.0f;
    obj->glow_color = ((((z << 16) | 0xFF000000) | (y << 8)) | x);
}
/* localdecomp:end func_L01_002F9A40 */
