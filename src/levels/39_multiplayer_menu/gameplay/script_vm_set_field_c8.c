#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00516228 */
/* from rac4-decomp's func_L00_00552038, renamed */
/* script_vm_set_field_C8: Stores a value at +0xC8 of a script VM. Returns 0.
 * Parameters: a0 the VM, a1 the value. */
s32 script_vm_set_field_C8(u8 *a0, s32 a1) {
    *(s32 *)(a0 + 0xC8) = a1;
    return 0;
}
/* localdecomp:end func_L39_00516228 */
