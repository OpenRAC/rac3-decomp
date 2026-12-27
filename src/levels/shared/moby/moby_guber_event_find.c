#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0066DD30 */
extern s32 moby_get_guber(void *);
extern void *guber_event_find(void *, s32, s32);
/* Returns the pending guber event of the given type for a moby's guber, or 0. A nonzero flag
   accepts only events whose byte +0x55 is set. */
void *moby_guber_event_find(struct Moby *moby, s32 type, s32 flag) {
    void *guber = moby_get_guber(moby);
    if (guber != 0) {
        return guber_event_find(guber, type, flag);
    }
    return 0;
}
/* localdecomp:end func_L39_0066DD30 */
