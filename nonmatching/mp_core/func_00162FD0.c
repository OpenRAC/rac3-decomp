/* Near miss of func_00162FD0 (src/mp_core/162EB0.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 9 diff (tools/check.py --target mp_core).
   What differs: retail returns 2 for svc == 0 through an inline `jr $ra` (a bnez over it,
   with -2 in $v0 for the *out store) and returns 0 with `move $v0, $zero`; this C hoists
   result = 2 into $t1. The loop matches. Tried: early returns (27), a `svc != 0` block then
   return 2 (23), nested ifs with a final return 2 (28), a goto to a shared return 2 (28). */
#include "structs/mp_dme_item.h"

s32 func_00162FD0(DmeService *svc, u32 *out)
{
    u32 i;
    s32 type;
    s32 result = 2;

    if (out != 0) {
        *out = -2;
        if (svc == 0) {
            return 2;
        }
        result = 0;
        for (i = 0; i < svc->count; i++) {
            type = svc->entries[i].type;
            if (type == 4 || type == 7) {
                *out = i;
                break;
            }
        }
    }
    return result;
}
