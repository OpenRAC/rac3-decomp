#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"

/* declared by functions of L40_00420998.c, which this file was cut from */

/* declared by functions of L40_00421920.c, which this file was cut from */
extern struct Moby *trail_effect_spawn(void *, void *, void *, void *, void *, void *, s32, s32, s32);

/* localdecomp:start func_L40_00421FE0 */

extern struct Moby *moby_spawn(s32, s32);
extern void get_moby_color(u8 *, s32 *, s32 *, s32 *);

/*
 * Spawns a trail effect moby (class 0x1C5E) tied to the parent moby: copies the parent's position,
 * four corner vectors (start0, start1, end0, end1), 1/steps as its step and the parent's packed
 * colour.
 * @return the new moby, or 0.
 */
struct Moby *trail_effect_spawn(void *parent, void *start0, void *start1, void *end0, void *end1, void *p5, s32 steps, s32 x7, s32 x8) {
    struct Moby *parent_moby = parent;
    struct Moby *trail = moby_spawn(0x1C5E, 0x80);
    struct TrailEffectVars *pvar;
    s32 r, g, b;

    if (trail != 0) {
        trail->parent = parent_moby;
        trail->update_dist = 0xFF;
        pvar = trail->pvar;
        trail->position = parent_moby->position;
        pvar->parent_moby_48 = parent_moby;
        *(vu0_q *)&pvar->unk_00 = *(vu0_q *)start0;
        *(vu0_q *)&pvar->unk_20 = *(vu0_q *)end0;
        *(vu0_q *)&pvar->unk_10 = *(vu0_q *)start1;
        *(vu0_q *)&pvar->unk_30 = *(vu0_q *)end1;
        pvar->parent_moby_40 = parent_moby;
        pvar->unk_5C = 1.0f / (f32)steps;
        get_moby_color(parent_moby, &r, &g, &b);
        pvar->unk_54 = 0x80000000 + (b << 16) + (g << 8) + r;
    }
    return trail;
}
/* localdecomp:end func_L40_00421FE0 */
