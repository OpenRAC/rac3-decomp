#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_save.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_005FF538 */


extern struct GravitySlotsMp gravity_slots_mp[128];
extern void gravity_up_at_mp(GatlingVec4 *, struct GravitySlotsMp *, s32);

/* Claims a free one of 128 gravity slots for owner, stores the three factors and the up
   direction at pos (or at the owner's position), and returns its index, or -1 if all are in use. */
s32 gravity_slot_alloc(struct Moby *owner, GatlingVec4 *pos, f32 x, f32 y, f32 z) {
    GatlingVec4 v;
    struct GravitySlotsMp *slot;
    s32 i;

    slot = gravity_slots_mp;
    for (i = 0; i < 128; i++, slot++) {
        if (slot->owner == 0) {
            if (pos != 0) {
                v.q = pos->q;
            } else {
                v.q = *(vu0_q *)&owner->position;
            }
            slot->owner = owner;
            slot->x = x;
            slot->y = y;
            slot->z = z;
            gravity_up_at_mp(&v, slot, 1);
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_005FF538 */
