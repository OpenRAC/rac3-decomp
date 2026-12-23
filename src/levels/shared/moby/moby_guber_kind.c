#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0053F018 */
/* moby_guber_kind: Gives the kind byte (+0x30) of the unit-table entry at moby +0x90: 1 when this console owns the unit, 0 without an entry or when it does not.
 * @param p the moby.
 */
u32 moby_guber_kind(u8 *moby) {
    u8 *entry = *(u8 **)(moby + 144);
    if (entry != 0) {
        return *(u8 *)(entry + 48);
    }
    return 0;
}
/* localdecomp:end func_L40_0053F018 */

/* localdecomp:start func_L40_0053F038 */
extern s32 net_client_index[];
/* moby_guber_take_ownership: Makes this console the owner of a unit: kind 1, the time of the change (`net_client_index`[0]) and the second value stored.
 * @param a0 the moby.
 * @param a1 the value for +0x40.
 * @return 1 when the moby has an entry, else 0.
 */
s32 moby_guber_take_ownership(s32 moby, s32 value2) {
    s32 entry = *(s32 *)(moby + 144);
    if (entry != 0) {
        *(u8 *)(entry + 48) = 1;
        *(s32 *)(entry + 60) = net_client_index[0];
        *(s32 *)(entry + 64) = value2;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0053F038 */

/* localdecomp:start func_L40_0053F068 */
/* moby_guber_give_away: Marks a unit as owned by another console from a time on: kind 0, the time and a value stored (the hand-over's due time and the new owner).
 * @param a0 the moby.
 * @param a1 the time.
 * @param a2 the value.
 * @return 1 when the moby has an entry, else 0.
 */
s32 moby_guber_give_away(s32 moby, s32 time, s32 value2) {
    s32 entry = *(s32 *)(moby + 144);
    if (entry != 0) {
        *(s32 *)(entry + 64) = value2;
        *(s32 *)(entry + 60) = time;
        *(u8 *)(entry + 48) = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L40_0053F068 */
