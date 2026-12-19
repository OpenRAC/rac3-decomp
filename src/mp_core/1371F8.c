#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x24];
    s32 server;
    u8 pad28[0x04];
} RpcClient_1371F8;

extern const char D_001B5430[], D_001B5440[], D_001B5448[], D_001B5458[], D_001B5470[];
extern RpcClient_1371F8 D_001CAB80;
extern s32 D_001CABA8;
extern s32 D_001CABAC;
extern s32 func_0012C220(const char *);
extern void func_00128BF0(const char *, ...);
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_00127108(s32);
extern s32 func_0012BF88(s32, s32, const char *, s32 *);
extern s32 func_0012C190(s32);

/* localdecomp:start func_001371F8 */
s32 func_001371F8(void) {
    s32 id;

    D_001CABA8 = id = func_0012C220(D_001B5430);
    if (id < 0) {
        func_00128BF0(D_001B5440, D_001B5448);
        func_00128BF0(D_001B5458, D_001B5430);
        D_001CABAC = 0;
    } else {
        while (1) {
            if (func_00129C38(&D_001CAB80, 0x75488909, 0) < 0) {
                func_00128BF0(D_001B5440, D_001B5448);
                func_00128BF0(D_001B5470);
            }
            if (D_001CAB80.server != 0)
                break;
            func_00127108(10000);
        }
        D_001CABAC = 1;
    }
    return id > 0 ? 0 : id;
}
/* localdecomp:end func_001371F8 */
/* localdecomp:start func_001372E8 */
s32 func_001372E8(s32 mode) {
    s32 result = 0;

    if (!(mode & 2) && D_001CABAC) {
        if (func_0012BF88(D_001CABA8, 0, 0, &result) < 0)
            goto out;
        result = func_0012C190(D_001CABA8);
        if (result >= 0) {
            D_001CABAC = 0;
            result = 0;
        }
        return result;
    }
    return 0;
out:
    return result;
}
/* localdecomp:end func_001372E8 */
