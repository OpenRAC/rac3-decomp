#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern LobbyEventCallback func_0017DDD8(void);
extern void *func_0017DDE8(void);
/* --- end of declarations from other files --- */

extern LobbyEventCallback D_001A3118;
extern void *D_001A311C;

/* localdecomp:start func_0017DDC0 */
void func_0017DDC0(LobbyEventCallback first, void *second) {
    D_001A3118 = first;
    D_001A311C = second;
}
/* localdecomp:end func_0017DDC0 */

/* localdecomp:start func_0017DDD8 */
LobbyEventCallback func_0017DDD8(void) {
    return D_001A3118;
}
/* localdecomp:end func_0017DDD8 */

/* localdecomp:start func_0017DDE8 */
void *func_0017DDE8(void) {
    return D_001A311C;
}
/* localdecomp:end func_0017DDE8 */

/* localdecomp:start func_0017DDF8 */
void func_0017DDF8(void) {
    D_001A3118 = 0;
    D_001A311C = 0;
}
/* localdecomp:end func_0017DDF8 */
