#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"

/* localdecomp:start func_L01_002FFB70 */
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_point_position_us(struct HookGadgetHookOwner *, s32, u8 *);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_update_bounds_us(struct Moby *);

/* Spawns a moby (class 0xD1) tied to the given parent object with a float parameter, grey tint,
 * placed at the parent's point 0 and copying its three matrix rows, then updates its bounds.
 * Returns the new moby or 0. */
struct Moby *hook_gadget_hook_spawn_us(struct HookGadgetHookOwner *a0, f32 f) {
    struct Moby *m = moby_spawn_us(0xD1, 0x80);
    struct HookGadgetHookVars *p;
    if (m != 0) {
        p = m->pvar;
        p->unk_04 = f;
        p->owner = a0;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->in_view = 0;
        moby_set_colour(m, 0x80, 0x80, 0x80);
        moby_point_position_us(a0, 0, &m->position);
        m->matrix[0] = a0->unk_C0;
        m->matrix[1] = a0->unk_D0;
        m->matrix[2] = a0->unk_E0;
        if (m->cur_seq != 0) {
            moby_anim_blend_us(m, 0, 0, 10);
        }
        moby_update_bounds_us(m);
        m->state = 0;
        m->in_view = 0;
        m->mode_flags |= 5;
    }
    return m;
}
/* localdecomp:end func_L01_002FFB70 */
