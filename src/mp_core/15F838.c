#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *func_0015F840(void);
/* --- end of declarations from other files --- */

/* The jump at 0015F82C targets 0015F840. */
LINKER_REMNANT("asm/mp_core/remnants", func_0015F838);

/* localdecomp:start func_0015F840 */
/* SocketApi (structs/mp_socket.h) with every slot named. The slots hold functions of several
   types, so they are plain pointers; the functions keep the prototypes of their own files. */
typedef struct {
    void *entry00;
    void *entry04;
    void *entry08;
    void *entry0C;
    void *entry10;
    void *connect;
    void *close;
    void *send;
    void *sendTo;
    void *entry24;
    void *receive;
    void *receiveFrom;
    void *entry30;
    void *entry34;
    void *getAddress;
    void *query;
    void *operation;
    void *entry44;
    void *entry48;
    void *reset;
    void *operate;
    void *entry54;
    void *entry58;
    void *entry5C;
    void *entry60;
} SocketApiTable_15F840;

extern SocketApiTable_15F840 D_001D3970;
extern SocketApiTable_15F840 *D_001A1B6C;
extern s32 func_0015F9E0();
extern u8 *func_0015F9F0();
extern s32 func_0015FA00();
extern void func_0015FA68();
extern s32 func_0015FAA8();
extern void func_0015FB10();
extern s32 func_0015FB40();
extern void func_0015FC18();
extern s32 func_0015FC68();
extern s32 func_0015FD48();
extern s32 func_0015FE10();
extern s32 func_0015FEB8();
extern s32 func_0015FFA8();
extern s32 func_00160070();
extern s32 func_00160110();
extern s32 func_001601A8();
extern void func_00160220();
extern s32 func_00160258();
extern s32 func_001602A8();
extern s32 func_001602F8();
extern s32 func_00160378();
extern s32 func_001619B8();
extern s32 func_001619E8();
extern s32 func_00161A18();
extern s32 func_00161B18();

/* Fill the socket API table, publish it in D_001A1B6C and return it. */
void *func_0015F840(void) {
    SocketApiTable_15F840 *api = &D_001D3970;

    api->entry00 = func_0015F9E0;
    api->entry04 = func_0015F9F0;
    api->entry08 = func_0015FA00;
    api->entry0C = func_0015FA68;
    api->entry10 = func_0015FB10;
    api->connect = func_0015FB40;
    api->close = func_0015FC18;
    api->send = func_0015FC68;
    api->sendTo = func_0015FD48;
    api->entry24 = func_0015FE10;
    api->receive = func_0015FEB8;
    api->receiveFrom = func_0015FFA8;
    api->entry30 = func_00160070;
    api->entry34 = func_00160110;
    api->getAddress = func_001619B8;
    api->query = func_001619E8;
    api->operation = func_00161A18;
    api->entry44 = func_001601A8;
    api->entry48 = func_00160220;
    api->reset = func_00161B18;
    api->operate = func_00160258;
    api->entry54 = func_001602A8;
    api->entry58 = func_001602F8;
    api->entry5C = func_0015FAA8;
    api->entry60 = func_00160378;
    D_001A1B6C = api;
    return api;
}
/* localdecomp:end func_0015F840 */
