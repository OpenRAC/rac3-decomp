#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016A758();
extern u8 *func_0016A768();
/* --- end of declarations from other files --- */

extern DmeLock D_001D7E18;
extern s32 func_00152AA8(DmeLock *, u32 *);
extern s32 D_001A2AA4;
extern u8 D_001BBF68[];

/* localdecomp:start func_0016A738 */
void func_0016A738(void) {
    func_00152AA8(&D_001D7E18, 0);
}
/* localdecomp:end func_0016A738 */

/* localdecomp:start func_0016A758 */
s32 func_0016A758(void) {
    return D_001A2AA4;
}
/* localdecomp:end func_0016A758 */

/* localdecomp:start func_0016A768 */
u8 * func_0016A768(void) {
    return D_001BBF68;
}
/* localdecomp:end func_0016A768 */
