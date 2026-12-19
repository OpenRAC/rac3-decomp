#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { s32 request; s32 result; u8 padding[0x78]; } RpcBuffer;
extern RpcBuffer D_001CC6C0;
extern u8 D_001CC680[];
extern char D_001B6270[];
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void func_0013BF08(void *, ...);

/* localdecomp:start func_0013C120 */
s32 func_0013C120(s32 request) {
    D_001CC6C0.request = request;
    if (func_00129E18(D_001CC680, 2, 0, &D_001CC6C0, 0x80, &D_001CC6C0, 0x80, 0, 0) < 0) {
        func_0013BF08(D_001B6270);
        return 0;
    }
    return D_001CC6C0.result;
}
/* localdecomp:end func_0013C120 */
