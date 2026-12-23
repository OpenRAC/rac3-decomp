#include "common.h"

/* localdecomp:start func_L39_0050C430 */
extern void *func_L39_0050C498(void);
extern s32 func_L39_0050C338(s32, void *, s32, s32, s32, s32);

/* pem_like_decode_default: Runs the decoder chain func_L39_0050C338 with no state and the default method table returned by func_L39_0050C498.
 * Parameters: a0 to a3 are passed on as the main step arguments. Returns what the chain returns. */
s32 func_L39_0050C430(s32 p1, s32 p2, s32 p3, s32 p4) {
    return func_L39_0050C338(0, func_L39_0050C498(), p1, p2, p3, p4);
}
/* localdecomp:end func_L39_0050C430 */

/* localdecomp:start func_L39_0050C498 */
extern u8 D_L39_0046F340[];

/* default_method_table: Returns the address of the default method table D_L39_0046F340. */
void *func_L39_0050C498(void) {
    return D_L39_0046F340;
}
/* localdecomp:end func_L39_0050C498 */

LINKER_REMNANT("asm/levels", func_L39_0050C4A8);

