#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B1F8 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12DCA0;

typedef struct {
    s32 port;
    s32 slot;
    s32 mode;
    u8 padC[0x14 - 0xC];
    char name[0x400];
} Rpc_12DCA0;

extern Cd_12DCA0 D_001CB080_0013B1F8;
extern Rpc_12DCA0 D_001CB130;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern char *func_00120D28(char *, char *, s32);
extern s32 func_00129E18();
extern void func_0013B1E0();

s32 func_0013B1F8(s32 port, s32 slot, char *name, s32 mode)
{
    if (D_001CB080_0013B1F8.server == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        func_00126280(D_001A183C);
        return -210;
    }
    func_00120D28(D_001CB130.name, name, 0x3FF);
    D_001CB130.port = port;
    D_001CB130.mode = mode;
    D_001CB130.slot = slot;
    D_001CB130.name[0x3FF] = 0;
    if (func_00129E18(&D_001CB080_0013B1F8, 2, 1, &D_001CB130, 0x414, D_001CC640, 4, func_0013B1E0, 0) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 2;
    return 0;
}
/* localdecomp:end func_0013B1F8 */
