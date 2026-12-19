#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013BD00 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E7A8;

typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} Rpc_12E7A8;

extern Cd_12E7A8 D_001CB080_0013BD00;
extern Rpc_12E7A8 D_001CB130_0013BD00;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern char *func_00120D28(char *, char *, s32);
extern s32 func_00129E18();
extern void func_0013B1E0();

s32 func_0013BD00(s32 port, s32 slot, char *name)
{
    if (D_001CB080_0013BD00.server == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        func_00126280(D_001A183C);
        return -210;
    }
    func_00120D28(D_001CB130_0013BD00.name, name, 0x3FF);
    D_001CB130_0013BD00.port = port;
    D_001CB130_0013BD00.slot = slot;
    D_001CB130_0013BD00.name[0x3FF] = 0;
    D_001CB130_0013BD00.mode = 0;
    if (func_00129E18(&D_001CB080_0013BD00, 0xF, 1, &D_001CB130_0013BD00, 0x414, D_001CC640, 4, func_0013B1E0, 0) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 0xF;
    return 0;
}
/* localdecomp:end func_0013BD00 */
