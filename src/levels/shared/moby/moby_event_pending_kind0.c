#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041E458 */
extern void *moby_guber_event_find(s32, s32, s32);
/* moby_event_pending_kind0: 1 when the moby has a queued guber event of kind 0 (moby_guber_event_find).
 * @return 1 or 0 */
s32 moby_event_pending_kind0(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_0041E458 */

/* localdecomp:start func_L40_0041E480 */
extern void *moby_guber_event_find(s32, s32, s32);
/* moby_event_pending_kind1: 1 when the moby has a queued guber event of kind 1 (moby_guber_event_find).
 * @return 1 or 0 */
s32 moby_event_pending_kind1(s32 moby) {
    return moby_guber_event_find(moby, 1, 0) != 0;
}
/* localdecomp:end func_L40_0041E480 */
