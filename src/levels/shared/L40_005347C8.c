#include "common.h"

/* localdecomp:start func_L40_005347C8 */
extern void *func_L39_00662678(s32 *, u32, s32);

/* guber_event_exists: Tells whether a guber has an event of the given kind queued (guber_event_find).
 * @param a0 the guber.
 * @param a1 the kind.
 */
s32 func_L40_005347C8(s32 *guber, u32 kind) {
    return func_L39_00662678(guber, kind, 0) != 0;
}
/* localdecomp:end func_L40_005347C8 */
