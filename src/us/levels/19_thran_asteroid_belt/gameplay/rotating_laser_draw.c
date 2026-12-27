#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern u8 hero_position_us[];
extern s32 rand_below_us(s32);
extern f32 vec_distance_us(void *, void *);
extern void rotating_laser_draw_us(struct Moby *obj);
extern s32 sphere_frustum_classify_us(void *, f32);


/* localdecomp:start func_L19_003CD780 */
extern void jagged_curve_draw(void *, void *);
extern void laser_end_sparks_spawn_us(void *, s32, s32, s32, s32, f32, f32);

/* Draw callback of the rotating laser: draws each beam when its end or the emitter is in view and
   throws sparks at its far end, less often the farther the hero is. */
void rotating_laser_draw_us(struct Moby *obj) {
    RotatingLaserDrawVars *d = obj->pvar;
    vu0_v4 p;
    vu0_v4 q;
    vu0_v4 r;
    f32 dist;
    s32 i;
    s32 n;
    s32 lvl;
    vu0_v4 *pp;

    p = obj->position;
    p.w = 0.05f;
    dist = vec_distance_us(&obj->position, hero_position_us);
    for (i = 0; i < d->unk_08; i++) {
        pp = (vu0_v4 *)((u8 *)d + 0x50 + i * 0xB0);
        q = *pp;
        q.w = 1.0f;
        if (sphere_frustum_classify_us(&q, 64.0f) >= 0 || sphere_frustum_classify_us(&p, 64.0f) >= 0)
            jagged_curve_draw((u8 *)pp - 0x10, d->unk_300);
        n = 0xF;
        lvl = 1;
        if (dist >= 10.0f) {
            n = 0xA;
            lvl = 2;
        } else if (dist >= 20.0f) {
            n = 5;
            lvl = 3;
        } else if (dist >= 30.0f) {
            n = 1;
            lvl = 4;
        } else if (dist > 35.0f) {
            lvl = 0;
        }
        if (lvl == 1 || (lvl > 0 && rand_below_us(lvl) == 0)) {
            r = d->e[i].pos;
            laser_end_sparks_spawn_us(&r, (n), d->colour, (n), -1, 0.5f, 1.0f);
        }
    }
}
/* localdecomp:end func_L19_003CD780 */
