#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00431338 */
extern u8 *moby_guber_event_find(s32, s32, s32);
extern void guber_event_read(u8 *, void *, s32);

/* damage_event_take: takes the moby's pending damage event (kind 1): rewinds its read cursor and returns the damage float and, in out_by_player, the 8 bytes of per-player damage. Returns 0 without an event.
 * @return the damage */
f32 damage_event_take(s32 moby, void *out_by_player) {
    f32 damage = 0.0f;
    u8 *event = moby_guber_event_find(moby, 1, 1);
    if (event != 0) {
        event[84] = 0;
        guber_event_read(event, &damage, 4);
        guber_event_read(event, out_by_player, 8);
    }
    return damage;
}
/* localdecomp:end func_L40_00431338 */
