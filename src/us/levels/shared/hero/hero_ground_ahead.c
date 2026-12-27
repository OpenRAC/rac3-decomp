#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"

extern struct Hero hero_us;
extern s32 coll_line_us(void *from, void *to, s32 mask, void *skip, s32 unk);

/* localdecomp:start func_L01_00503188 */
extern vu0_v4 coll_hit_point_us_l01;
/* Returns 1 when there is ground close ahead: with him moving roughly the way he faces and fast
   enough, a collision line 0.75 of his radius ahead hits less than 0.395 above his height and
   less than 1 below it. The walk uses this to avoid starting a fall. Returns 0 in up mode 2. */
s32 hero_ground_ahead_us(void)
{
    extern f32 fast_atan2_us(f32,f32);
    extern f32 angle_between_us(f32,f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    struct Hero *h = (&hero_us);
    vu0_v4 pos, end;
    f32 distance;
    if (h->gravity_mode == 2) return 0;
    if (h->speed_own_b < h->radius / 20.0f) return 0;
    if (angle_between_us(fast_atan2_us(h->vel.x,h->vel.y),h->rot.z) > 0.5235987901687622f) return 0;
    pos = h->pos;
    pos.x += fast_cos_us(h->rot.z) * (h->radius * 0.75f);
    pos.y += fast_sin_us(h->rot.z) * (h->radius * 0.75f);
    end = pos;
    pos.z += 0.4950000047683716f;
    end.z -= 1.0f;
    if (coll_line_us(&pos,&end,2,h->body_moby,0)) {
        distance = coll_hit_point_us_l01.z - h->pos.z;
        if (distance < 0.39500001072883606f && distance > -1.0f) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00503188 */
