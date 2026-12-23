#include "common.h"

/* localdecomp:start func_L39_004F5C40 */
extern u8 D_L39_004F5C58[];

/* install_free_method_b: Stores the address D_L39_004F5C58 at +8 of p and returns 0 (installs a method pointer). */
s32 func_L39_004F5C40(u8 *p) {
    *(void **)(p + 8) = D_L39_004F5C58;
    return 0;
}
/* localdecomp:end func_L39_004F5C40 */
