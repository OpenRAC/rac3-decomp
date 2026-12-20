#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

ASM_FUNC("asm/mp_core/handwritten", func_00195438);
/* localdecomp:start func_00195530 */
typedef struct {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x118];
    s32 state;
    u8 pad124[0x4C];
    s32 x170;
    u8 pad174[8];
    s32 x17C;
} NetState_00195530;

extern NetState_00195530 D_001A5CD0;
extern s32 D_00241508;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0019B788(void);
extern s32 func_0014DD58(ConnectInfo *);
extern s32 func_00139328(void *clock);
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern void func_00195F90(void);
extern void func_0019C970();
extern s32 func_0014ADD0(void *, void *);
extern void func_001953E8(void);
extern s32 func_00127108(s32);
extern void func_00195410(void);
extern s32 func_0014B118(void);
extern s32 func_0014B040(s32 *out, DmeConnection *connection);

s32 func_00195530(ConnectTarget *target)
{
    ConnectInfo info;
    ConnectResult result;
    u8 id[8];
    s32 status;
    s32 port;
    s32 err;

    if (D_001A5CD0.x170 == 1) {
        D_001A5CD0.x4 = 0;
        D_001A5CD0.state = 7;
        return 0;
    }
    if (D_001A5CD0.state >= 10) {
        return 0;
    }
    D_00241508 = 0;
    if (func_0019B788() != 0 && D_001A5CD0.x17C != 0) {
        D_001A5CD0.state = 7;
        return 0;
    }
    status = 2;
    D_001A5CD0.state = 6;
    func_0011D534(&info, 0, sizeof(info));
    func_0011D534(&result, 0, sizeof(result));
    if (func_0014DD58(&info) != 0) {
        return 1;
    }
    func_00139328(id);
    func_0019D500((id[1] << 24 | id[2] << 16 | id[3] << 8 | id[5]) ^ *(volatile s32 *)0x10000800);
    port = func_0019D510() % 500 + 0x1964;
    info.target = *target;
    info.onReady = (void (*)(ConnectEvent *))func_00195F90;
    info.capacity = 8;
    info.port = port;
    info.onClose = 0;
    info.onConnect = 0;
    info.onDisconnect = 0;
    info.onStatus = 0;
    info.statusUser = 0;
    func_0019C970(&info.voice);
    if (func_0014ADD0(&info, &result) != 0) {
        return 1;
    }
    func_001953E8();
    do {
        func_00127108(1000);
        func_00195410();
        err = func_0014B118();
        if (err != 0 && err != 12) {
            D_001A5CD0.state = 8;
            return 1;
        }
        if (func_0014B040(&status, result.connection) != 0) {
            D_001A5CD0.state = 8;
            return 1;
        }
    } while (status == 2);
    if (status != 1) {
        D_001A5CD0.state = 8;
        return 1;
    }
    D_001A5CD0.state = 7;
    D_001A5CD0.x4 = (s32)result.connection;
    return 0;
}
/* localdecomp:end func_00195530 */
