#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00518FE0 */
/*
 * net_malloc: Allocator used by the socket layer. Calls the allocator hook stored in
 * `net_malloc_hook` when one is set; otherwise falls back to `mp_malloc`. The takes-a-size
 * prototype is hidden: callers cast it to s32 -> pointer. See net_free (`net_free`) for
 * the free side.
 */
extern s32 net_malloc_hook[];
extern void mp_malloc(void);

/* from rac4-decomp's func_L00_005668D8, renamed */
void net_malloc(void) {
    void (*alloc_hook)(void) = (void (*)(void))net_malloc_hook[0];
    if (alloc_hook != 0) {
        alloc_hook();
        return;
    }
    mp_malloc();
}
/* localdecomp:end func_L39_00518FE0 */
