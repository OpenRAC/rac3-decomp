#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00519018 */
/* follows `net_malloc` (from rac4-decomp's func_L00_005668D8) */
extern s32 net_free_hook[];
extern void mp_free(void);

/*
 * Frees memory of the network library, through the hook if one is set. Frees a block from the
 * socket layer's allocator: calls the free hook in `net_free_hook` when one is set, otherwise
 * `mp_free`. The pointer is passed in a0.
 */
void net_free(void) {
    void (*free_hook)(void) = (void (*)(void))net_free_hook[0];
    if (free_hook != 0) {
        free_hook();
        return;
    }
    mp_free();
}
/* localdecomp:end func_L39_00519018 */

LINKER_REMNANT("asm/levels", func_L39_00519050);
