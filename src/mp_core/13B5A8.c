#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x24];
    void *server;
} RpcClient;

typedef struct {
    s32 command;
    s32 arg1;
    s32 arg2;
    s32 size;
    u8 pad10[8];
    void *data;
    void *work;
    u8 pad20[0x10];
} RpcRequest;

extern RpcClient D_001CB080;
extern RpcRequest D_001CB100;
extern u8 D_001CB580[0xC0];
extern s32 D_001CC640;
extern s32 D_001A1838;
extern s32 D_001A183C;
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001293E0(void *, s32);
extern void func_0013B4F8(u32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_0013B5A8 */
s32 func_0013B5A8(s32 command, void *data, s32 size) {
    if (!D_001CB080.server) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    D_001CB100.command = command;
    D_001CB100.data = data;
    D_001CB100.size = size;
    D_001CB100.work = D_001CB580;
    func_001293E0(data, size);
    func_001293E0(D_001CB580, 0xC0);
    if (func_00129E18(&D_001CB080, 5, 1, &D_001CB100, 0x30, &D_001CC640, 4, func_0013B4F8, D_001CB580) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838 = 5;
    return 0;
}
/* localdecomp:end func_0013B5A8 */
