#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F4C70 */
/* crypto_param_unsupported: Returns the error code 0x21D (parameter not supported) without doing anything. It stands in for a parameter create function that this algorithm does not accept. */
s32 crypto_param_unsupported(void) {
    return 0x21D;
}
/* localdecomp:end func_L39_004F4C70 */

LINKER_REMNANT("asm/levels", func_L39_004F4C78);

LINKER_REMNANT("asm/levels", func_L39_004F4C80);

LINKER_REMNANT("asm/levels", func_L39_004F4C88);

LINKER_REMNANT("asm/levels", func_L39_004F4C90);
