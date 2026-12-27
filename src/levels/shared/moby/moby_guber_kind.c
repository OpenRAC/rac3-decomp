#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_collision_records.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L40_0053F018 */
/*
 * Gives the kind byte of the unit-table entry at moby +0x90: 1 when this console owns the unit, 0
 * without an entry or when it does not.
 * @param p the moby.
 */
u32 moby_guber_kind(struct Moby *moby) {
    struct GuberRecord *entry = moby->guber;
    if (entry != 0) {
        return entry->unk_30;
    }
    return 0;
}
/* localdecomp:end func_L40_0053F018 */

/* localdecomp:start func_L40_0053F038 */
extern s32 net_client_index[];
/*
 * Makes this console the owner of a unit: kind 1, the time of the change (`net_client_index`[0])
 * and the second value stored.
 * @param a0 the moby.
 * @param a1 the value for +0x40.
 * @return 1 when the moby has an entry, else 0.
 */
s32 moby_guber_take_ownership(s32 moby, s32 value2) {
    s32 entry = (s32)((struct Moby *)moby)->guber;
    if (entry != 0) {
        ((struct MobyGuberGiveAwayEntry *)entry)->unk_30 = 1;
        ((struct MobyGuberGiveAwayEntry *)entry)->time = net_client_index[0];
        ((struct MobyGuberGiveAwayEntry *)entry)->unk_40 = value2;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0053F038 */

/* localdecomp:start func_L40_0053F068 */
/*
 * Marks a unit as owned by another console from a time on: kind 0, the time and a value stored
 * (the hand-over's due time and the new owner).
 * @param a0 the moby.
 * @param a1 the time.
 * @param a2 the value.
 * @return 1 when the moby has an entry, else 0.
 */
s32 moby_guber_give_away(s32 moby, s32 time, s32 value2) {
    s32 entry = (s32)((struct Moby *)moby)->guber;
    if (entry != 0) {
        ((struct MobyGuberGiveAwayEntry *)entry)->unk_40 = value2;
        ((struct MobyGuberGiveAwayEntry *)entry)->time = time;
        ((struct MobyGuberGiveAwayEntry *)entry)->unk_30 = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0053F068 */
