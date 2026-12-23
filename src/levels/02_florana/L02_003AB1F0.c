#include "common.h"

/* localdecomp:start func_L02_003AB1F0 */
extern void func_003C2880(void);

/* Removes the moby passed in by the caller. */
void func_L02_003AB1F0(void) {
    char buf[0x20];
    func_003C2880();
}
/* localdecomp:end func_L02_003AB1F0 */

LINKER_REMNANT("asm/levels", func_L02_003AB210);
