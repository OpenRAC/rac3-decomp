#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern u32 func_0014BD10(void);
/* --- end of declarations from other files --- */

extern DmeRuntime *D_001A1B38;
extern Endpoint D_001CD4B0[2];
extern SocketApi *D_001A1B6C;
extern const char D_001B6E08[];
extern s32 func_0011E718(const char *, ...);

/* localdecomp:start func_0014BCF8 */
void func_0014BCF8(void) {
}
/* localdecomp:end func_0014BCF8 */

/* localdecomp:start func_0014BD00 */
s32 func_0014BD00(void) {
    return D_001A1B38->application;
}
/* localdecomp:end func_0014BD00 */

/* localdecomp:start func_0014BD10 */
u32 func_0014BD10(void) {
    u32 address = D_001CD4B0[1].address;

    if (!address) {
        s32 result = D_001A1B6C->getAddress(&address);

        if (result) {
            func_0011E718(D_001B6E08, result);
        }
        D_001CD4B0[1].address = address;
    }
    return address;
}
/* localdecomp:end func_0014BD10 */

/* localdecomp:start func_0014BD78 */
u32 func_0014BD78(void) {
    if (!D_001CD4B0[0].address) {
        D_001CD4B0[0].address = func_0014BD10();
    }
    return D_001CD4B0[0].address;
}
/* localdecomp:end func_0014BD78 */
