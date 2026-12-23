#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005FF538 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad[16];
    f32 x;
    f32 y;
    f32 z;
    u8 *owner;
} GravitySlotMp;

extern GravitySlotMp gravity_slots_mp[128];
extern void gravity_up_at_mp(Vec4 *, GravitySlotMp *, s32);

/* Claims a free one of 128 gravity slots for owner, stores the three factors and the up
   direction at pos (or at the owner's position), and returns its index, or -1 if all are in use. */
s32 gravity_slot_alloc(u8 *owner, Vec4 *pos, f32 x, f32 y, f32 z) {
    Vec4 v;
    GravitySlotMp *slot;
    s32 i;

    slot = gravity_slots_mp;
    for (i = 0; i < 128; i++, slot++) {
        if (slot->owner == 0) {
            if (pos != 0) {
                v.q = pos->q;
            } else {
                v.q = *(u128_t *)(owner + 16);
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
