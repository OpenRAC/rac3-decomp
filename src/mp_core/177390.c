#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern LobbyNode *func_0017B668(LobbyNode *, u32);

/* localdecomp:start func_00177390 */
u32 func_00177390(const u32 *session) {
    return session[26];
}
/* localdecomp:end func_00177390 */

/* localdecomp:start func_00177398 */
u32 func_00177398(const u32 *session) {
    return session[27];
}
/* localdecomp:end func_00177398 */

/* localdecomp:start func_001773A0 */
LobbyNode *func_001773A0(void **session, u32 id) {
    return func_0017B668(session[27], id);
}
/* localdecomp:end func_001773A0 */

/* localdecomp:start func_001773B8 */
void func_001773B8(u32 *session, u32 mask) {
    session[28] |= mask;
}
/* localdecomp:end func_001773B8 */

/* localdecomp:start func_001773C8 */
void func_001773C8(u32 *session, u32 mask) {
    session[28] &= ~mask;
}
/* localdecomp:end func_001773C8 */
