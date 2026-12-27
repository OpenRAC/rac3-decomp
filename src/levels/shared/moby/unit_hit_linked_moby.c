#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L40_00413158 */

typedef union {
    f32 v[4];
    vu0_q q;
} __attribute__((aligned(16))) Vec4;

extern u8 *unit_linked_mobys[];
extern void damage_queue_add_unpushed(u8 *, s32, s32, Vec4 *, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x160];
    /* 0x160 */ s32 unk_160;
} UnitHitLinkedMobyVars;


/*
 * Finds the moby in the 16-entry table `unit_linked_mobys` whose pVar +0x160 is the unit moby (the
 * callers pass the new unit and its class, but the definition only declares the first) and queues
 * a 5.0 hit on it with flag 0x10000 and a white colour (damage_queue_add_unpushed). Called by the
 * class create callbacks.
 * @param unit_moby the unit just created.
 */
void unit_hit_linked_moby(s32 unit_moby)
{
    s32 index;
    struct Moby *linked;

    if (unit_moby == 0) {
        return;
    }
    for (index = 0; index < 16; index++) {
        linked = unit_linked_mobys[index];
        if (linked != 0 && ((UnitHitLinkedMobyVars *)linked->pvar)->unk_160 == unit_moby) {
            Vec4 colour;

            colour.q = 0;
            colour.v[0] = 1.0f;
            colour.v[1] = 1.0f;
            colour.v[2] = 1.0f;
            colour.v[3] = 1.0f;
            damage_queue_add_unpushed(linked, unit_moby, 0x10000, &colour, 5.0f);
            return;
        }
    }
}
/* localdecomp:end func_L40_00413158 */
