#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013BE30 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E8D8;

typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
} Rpc_12E8D8;

extern Cd_12E8D8 D_001CB080_0013BE30;
extern Rpc_12E8D8 D_001CB100_0013BE30;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern s32 func_00129E18();
extern void func_0013B1E0();

s32 func_0013BE30(s32 port, s32 slot)
{
    if (D_001CB080_0013BE30.server == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    D_001CB100_0013BE30.port = port;
    D_001CB100_0013BE30.slot = slot;
    if (func_00129E18(&D_001CB080_0013BE30, 0x11, 1, &D_001CB100_0013BE30, 0x30, D_001CC640, 4, func_0013B1E0, 0) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 0x11;
    return 0;
}
/* localdecomp:end func_0013BE30 */
