#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_00177C80);

/* localdecomp:start func_00177C88 */
s32 func_00177C88(u32 *session, u32 value) {
    session[30] = value;
    ((u32 *)session[26])[13] = value;
    return 0;
}
/* localdecomp:end func_00177C88 */

/* localdecomp:start func_00177CA0 */
s32 func_00177CA0(const u32 *session, u32 *out) {
    *out = session[30];
    return 0;
}
/* localdecomp:end func_00177CA0 */

/* localdecomp:start func_00177CB0 */
u32 func_00177CB0(const u32 *session) {
    return session[38];
}
/* localdecomp:end func_00177CB0 */

/* localdecomp:start func_00177CB8 */
u32 func_00177CB8(const u32 *session) {
    return session[25];
}
/* localdecomp:end func_00177CB8 */
