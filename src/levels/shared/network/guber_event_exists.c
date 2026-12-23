#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_005347C8 */
extern void *guber_event_find(s32 *, u32, s32);

/* guber_event_exists: Tells whether a guber has an event of the given kind queued (guber_event_find).
 * @param a0 the guber.
 * @param a1 the kind.
 */
s32 guber_event_exists(s32 *guber, u32 kind) {
    return guber_event_find(guber, kind, 0) != 0;
}
/* localdecomp:end func_L40_005347C8 */
