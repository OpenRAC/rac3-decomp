#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"

/* localdecomp:start func_L02_003AB1F0 */
extern void moby_remove(void);

/* Removes the moby passed in by the caller. */
void florana_moby_remove_passthrough(void) {
    char buf[0x20];
    moby_remove();
}
/* localdecomp:end func_L02_003AB1F0 */

LINKER_REMNANT("asm/levels", func_L02_003AB210);
