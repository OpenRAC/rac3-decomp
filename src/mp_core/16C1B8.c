#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0016C1B8();
/* --- end of declarations from other files --- */

extern s32 func_001521C0(void *);
extern s32 func_00151638(DmeRing *);

/* localdecomp:start func_0016C1B8 */
void func_0016C1B8(u8 *connection) {
    if (connection) {
        func_00151638((DmeRing *)(connection + 0x50));
        func_00151638((DmeRing *)(connection + 0x68));
        func_001521C0(&connection);
    }
}
/* localdecomp:end func_0016C1B8 */
