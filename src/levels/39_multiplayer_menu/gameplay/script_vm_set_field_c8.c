#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0xC8];
    /* 0xC8 */ s32 unk_C8;
} ScriptVmSetFieldC8Data;


/* localdecomp:start func_L39_00516228 */
/* from rac4-decomp's func_L00_00552038, renamed */
/* Stores a value of a script VM. Returns 0. Parameters: a0 the VM, a1 the value. */
s32 script_vm_set_field_C8(ScriptVmSetFieldC8Data *a0, s32 a1) {
    a0->unk_C8 = a1;
    return 0;
}
/* localdecomp:end func_L39_00516228 */
