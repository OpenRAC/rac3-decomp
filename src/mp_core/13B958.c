#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B958 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E400;

typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *f1C;
} Rpc_12E400;

extern Cd_12E400 D_001CB080_0013B958;
extern Rpc_12E400 D_001CB100_0013B958;
extern u8 D_001CB580[];
extern u8 D_001CC640[];
extern s32 *D_001CB0A8;
extern s32 *D_001CB0AC;
extern s32 *D_001CB0B0;
extern s32 D_001A183C;
extern s32 D_001A1838[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001293E0(void *, s32);
extern s32 func_00129E18();
extern void func_0013B900();

s32 func_0013B958(s32 port, s32 slot, s32 *type, s32 *free, s32 *format)
{
    if (D_001CB080_0013B958.server == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    D_001CB100_0013B958.port = port;
    D_001CB100_0013B958.slot = slot;
    D_001CB100_0013B958.f1C = D_001CB580;
    if (type != 0) {
        D_001CB100_0013B958.f14 = 1;
    } else {
        D_001CB100_0013B958.f14 = 0;
    }
    if (free != 0) {
        D_001CB100_0013B958.f10 = 1;
    } else {
        D_001CB100_0013B958.f10 = 0;
    }
    if (format != 0) {
        D_001CB100_0013B958.fC = 1;
    } else {
        D_001CB100_0013B958.fC = 0;
    }
    D_001CB0A8 = type;
    D_001CB0AC = free;
    D_001CB0B0 = format;
    func_001293E0(D_001CB580, 0xC0);
    if (func_00129E18(&D_001CB080_0013B958, 1, 1, &D_001CB100_0013B958, 0x30, D_001CC640, 4, func_0013B900, D_001CB580) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 1;
    return 0;
}
/* localdecomp:end func_0013B958 */

/* localdecomp:start func_0013BAD8 */
extern s32 func_00126280(s32);
extern s32 func_00129E18();
extern int func_00126280();
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    u8 pad0[0x24];
    int serve;
    u8 pad28[0x80 - 0x28];
} Cd_12DA60;
extern int D_001A183C;
extern Cd_12DA60 D_001CB080;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
typedef struct {
    int port;
    int slot;
    int mode;
    int maxent;
    void *table;
    char name[0x400];
} McDir_12E580;
extern McDir_12E580 D_001CB130_0013BAD8;
extern int func_001262B0();
extern int func_00120D28_0013BAD8();
extern void func_001293E0();
extern void func_0013B1E0();

int func_0013BAD8(int port, int slot, char *name, int mode, int maxent, void *table)
{
    if (D_001CB080.serve == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        func_00126280(D_001A183C);
        return -210;
    }
    D_001CB130_0013BAD8.port = port;
    D_001CB130_0013BAD8.slot = slot;
    D_001CB130_0013BAD8.mode = mode;
    D_001CB130_0013BAD8.maxent = maxent;
    D_001CB130_0013BAD8.table = table;
    func_00120D28_0013BAD8(D_001CB130_0013BAD8.name, name, 0x3FF);
    D_001CB130_0013BAD8.name[0x3FF] = 0;
    if (maxent >= 0) {
        func_001293E0(table, maxent << 6);
    }
    if (func_00129E18(&D_001CB080, 0xD, 1, &D_001CB130_0013BAD8, 0x414, D_001CC640, 4, func_0013B1E0, 0)) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 0xD;
    return 0;
}
/* localdecomp:end func_0013BAD8 */
