#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001645B0(DmeService *service, DmeRemote *remote, s32 value);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001645B0 */
extern void func_00165400(DmeService *, DmeRemote *, s32);
void func_001645B0(DmeService *service, DmeRemote *remote, s32 value) {
    func_00165400(service, remote, value);
}
/* localdecomp:end func_001645B0 */
