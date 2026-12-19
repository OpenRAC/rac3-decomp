#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern ClientInfo *func_0014A490(DmeConnection *, s32);
extern ClientInfo *func_0014A4F0(DmeConnection *, s32);
extern s32 func_0014A668(DmeConnection *, s32);
extern void func_00172178(ClientInfo *);

/* localdecomp:start func_00172020 */
void func_00172020(DmeConnection *context, s32 key) {
    ClientInfo *entry;

    entry = func_0014A490(context, key);
    if (entry == 0) {
        entry = func_0014A4F0(context, key);
        if (entry == 0) {
            return;
        }
    }

    entry->playerObject = 0x1000;
    func_0014A668(context, -1);
    func_00172178(entry);
}
/* localdecomp:end func_00172020 */
