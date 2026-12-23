#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_0050C430 */
extern void *default_method_table(void);
extern s32 pem_like_decode_run(s32, void *, s32, s32, s32, s32);

/* pem_like_decode_default: Runs the decoder chain `pem_like_decode_run` with no state and the default method table returned by `default_method_table`.
 * Parameters: a0 to a3 are passed on as the main step arguments. Returns what the chain returns. */
s32 pem_like_decode_default(s32 p1, s32 p2, s32 p3, s32 p4) {
    return pem_like_decode_run(0, default_method_table(), p1, p2, p3, p4);
}
/* localdecomp:end func_L39_0050C430 */

/* localdecomp:start func_L39_0050C498 */
extern u8 script_vm_default_program[];

/* default_method_table: Returns the address of the default method table `script_vm_default_program`. */
void *default_method_table(void) {
    return script_vm_default_program;
}
/* localdecomp:end func_L39_0050C498 */

LINKER_REMNANT("asm/levels", func_L39_0050C4A8);

