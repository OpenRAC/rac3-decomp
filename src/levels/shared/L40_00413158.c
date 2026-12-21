#include "common.h"

/* localdecomp:start func_L40_00413158 */
typedef int u128_412938 __attribute__((mode(TI)));

typedef union {
    f32 v[4];
    u128_412938 q;
} __attribute__((aligned(16))) Vec4;

extern u8 *D_L40_002497F8[];
extern void func_L01_00446BC8(u8 *, s32, s32, Vec4 *, f32);

/* unit_hit_linked_moby: finds the moby in the 16-entry table D_L40_002497F8 whose pVar +0x160 is the unit moby (the callers pass the new unit and its class, but the definition only declares the first)
 * and queues a 5.0 hit on it with flag 0x10000 and a white colour (damage_queue_add_unpushed). Called by the class create callbacks.
 * @param unit_moby the unit just created */
void func_L40_00413158(s32 unit_moby)
{
    s32 index;
    u8 *linked;

    if (unit_moby == 0) {
        return;
    }
    for (index = 0; index < 16; index++) {
        linked = D_L40_002497F8[index];
        if (linked != 0 && *(s32 *)(*(u8 **)(linked + 104) + 352) == unit_moby) {
            Vec4 colour;

            colour.q = 0;
            colour.v[0] = 1.0f;
            colour.v[1] = 1.0f;
            colour.v[2] = 1.0f;
            colour.v[3] = 1.0f;
            func_L01_00446BC8(linked, unit_moby, 0x10000, &colour, 5.0f);
            return;
        }
    }
}
/* localdecomp:end func_L40_00413158 */
