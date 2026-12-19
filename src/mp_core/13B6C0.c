#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_0013B838();
extern s32 func_0013B838(s32 mode, s32 *cmd, s32 *result);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B6C0 */
typedef struct {
    u8 pad0[0x24];
    s32 server;
} Cd_12E168;

typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 rest;
    u8 pad10[0x14 - 0x10];
    u32 head;
    u8 *tail;
    u8 pad1C[0x20 - 0x1C];
    u8 data[16];
} Rpc_12E168;

extern Cd_12E168 D_001CB080_0013B6C0;
extern Rpc_12E168 D_001CB100_0013B6C0;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_001264E0(s32);
extern s32 func_00129E18();
extern void func_0013B1E0();

s32 func_0013B6C0(s32 fd, u8 *buf, s32 size)
{
    u32 i;
    s32 n;

    if (D_001CB080_0013B6C0.server == 0) {
        return -100;
    }
    if (func_001262B0(D_001A183C) < 0) {
        return -200;
    }
    D_001CB100_0013B6C0.fd = fd;
    if (size < 0x11) {
        D_001CB100_0013B6C0.head = size;
        D_001CB100_0013B6C0.rest = 0;
        D_001CB100_0013B6C0.tail = 0;
    } else {
        {
            u8 *p = buf - 0x10;
            n = (u8 *)((u32)(buf - 1) & ~0xF) - p;
        }
        D_001CB100_0013B6C0.head = n;
        D_001CB100_0013B6C0.rest = size - n;
        D_001CB100_0013B6C0.tail = buf + n;
    }
    for (i = 0; i < D_001CB100_0013B6C0.head; i++) {
        D_001CB100_0013B6C0.data[i] = buf[i];
    }
    func_001264E0(0);
    if (func_00129E18(&D_001CB080_0013B6C0, 6, 1, &D_001CB100_0013B6C0, 0x30, D_001CC640, 4, func_0013B1E0, 0) != 0) {
        func_00126280(D_001A183C);
        return -91;
    }
    D_001A1838[0] = 6;
    return 0;
}
/* localdecomp:end func_0013B6C0 */

/* localdecomp:start func_0013B838 */
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern int func_00126280();
extern int func_001262B0();
extern int D_001A183C;
extern u8 D_001CC640[];
extern s32 D_001A183C;
extern s32 D_001A1838[];
/* libmc: wait for or poll the pending memory card command (sceMcSync-style); 2.9-ee-991111 */
extern void func_001262A0_0013B838(s32);
extern s32 D_001A1840;

s32 func_0013B838(s32 mode, s32 *cmd, s32 *result) {
    s32 busy;

    if (D_001A1838[0] == 0) {
        return -1;
    }
    busy = 0;
    if (func_001262B0(D_001A1840) < 0) {
        busy = 1;
    }
    if (mode == 0 && busy) {
        func_001262A0_0013B838(D_001A1840);
        busy = 0;
    }
    busy = !busy;
    if (cmd != 0) {
        *cmd = D_001A1838[0];
    }
    if (busy != 0) {
        D_001A1838[0] = 0;
        if (result != 0) {
            *result = *(s32 *)D_001CC640;
        }
        func_00126280(D_001A183C);
    }
    return busy;
}
/* localdecomp:end func_0013B838 */
