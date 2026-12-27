#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"


/* localdecomp:start func_L01_002FFBC8 */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void moby_point_position(struct HookGadgetHookOwner *, s32, u8 *);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_update_bounds(struct Moby *);
/*
 * Spawns a moby of class 0xD1 attached to owner: it takes owner's matrix and the position of
 * owner's point 0, keeps owner and a float in its pvars and starts in state 0. Returns the new
 * moby, or 0 when none is free.
 */
struct Moby *hook_gadget_hook_spawn(struct HookGadgetHookOwner *owner, f32 f12) {
    struct Moby *moby;
    struct HookGadgetHookVars *pvars;
    moby = moby_spawn(209, 128);
    if (moby != 0) {
        pvars = moby->pvar;
        pvars->owner = owner;
        pvars->unk_04 = f12;
        moby->in_view = 0;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby_set_colour(moby, 128, 128, 128);
        moby_point_position(owner, 0, &moby->position);
        moby->matrix[0] = owner->unk_C0;
        moby->matrix[1] = owner->unk_D0;
        moby->matrix[2] = owner->unk_E0;
        if (moby->cur_seq != 0)
            moby_anim_blend(moby, 0, 0, 8);
        moby_update_bounds(moby);
        moby->state = 0;
        moby->mode_flags |= 5;
        moby->in_view = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_002FFBC8 */
