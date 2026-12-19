#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_0017B4D8(const u32 *session);
extern void func_0017B4E0(u32 *session, u32 mask);
extern void func_0017B4F0(u32 *session, u32 mask);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017B4D8 */
u32 func_0017B4D8(const u32 *session) {
    return session[532];
}
/* localdecomp:end func_0017B4D8 */

/* localdecomp:start func_0017B4E0 */
void func_0017B4E0(u32 *session, u32 mask) {
    session[532] |= mask;
}
/* localdecomp:end func_0017B4E0 */

/* localdecomp:start func_0017B4F0 */
void func_0017B4F0(u32 *session, u32 mask) {
    session[532] &= ~mask;
}
/* localdecomp:end func_0017B4F0 */
