#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L40_003D9CA0 */
extern struct Moby *moby_spawn(s32 a0, s32 a1);
/*
 * Spawns a helper moby of class 0x1AF3 at the position of another moby. The new moby is linked to
 * its owner, carries a one-byte argument in its pVar and is made visible (+0x34 |= 0x41).
 * @param owner the owner moby; nothing is made when its state byte is negative.
 * @param arg stored in the new moby's pVar.
 * @return the new moby, or 0.
 */
struct Moby *moby_spawn_linked_effect(struct Moby *owner, s32 arg) {
    struct Moby *child;
    struct MobySpawnLinkedEffectVars *pvar;
    if (*(s8 *)&owner->state < 0) {
        return 0;
    }
    child = moby_spawn(6899, 128);
    if (child != 0) {
        pvar = child->pvar;
        child->update_dist = 64;
        child->state = 0;
        child->parent = owner;
        pvar->unk_43 = arg;
        child->collision = 0;
        child->mode_flags |= 0x41;
        child->position = owner->position;
    }
    return child;
}
/* localdecomp:end func_L40_003D9CA0 */
