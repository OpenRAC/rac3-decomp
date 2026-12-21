#include "common.h"

/* localdecomp:start func_L39_004F5588 */
extern u8 D_L39_004F55A0[];

/* install_hmac_free_method: Stores the address of func_L39_004F55A0 (the key buffers free function) at +8 of p. Returns 0. */
s32 func_L39_004F5588(u8 *p) {
    *(void **)(p + 8) = D_L39_004F55A0;
    return 0;
}
/* localdecomp:end func_L39_004F5588 */
