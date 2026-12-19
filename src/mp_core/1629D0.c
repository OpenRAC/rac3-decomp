#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001629D0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001629D0 */
/* The peer interface (PeerApi in mp_dme_transport.h), every slot as it is filled here. */
typedef struct {
    s32 (*initialize)();
    void (*shutdown)();
    s32 (*resolve)();
    s32 (*getRoute)();
    void (*getEndpoint)();
    s32 (*getAddress)();
    s32 (*getClient)();
    s32 (*slot1C)();
    s32 (*slot20)();
    s32 (*configure)();
    s32 (*slot28)();
    s32 (*slot2C)();
    s32 (*connect)();
    void (*disconnect)();
    s32 (*poll)();
    s32 (*update)();
    s32 (*send)();
    s32 (*setValue)();
    s32 (*sendAddress)();
    s32 (*slot4C)();
    s32 (*setCapacity)();
} PeerTable_1629D0;
extern PeerTable_1629D0 D_001D7D00;
extern PeerTable_1629D0 *D_001A1B74;
extern s32 func_00162B28();
extern void func_00162D70();
extern s32 func_00162DF0();
extern s32 func_00162E40();
extern void func_00162EB0();
extern s32 func_00162F70();
extern s32 func_00162FD0();
extern s32 func_00163050();
extern s32 func_00163290();
extern s32 func_001634B0();
extern s32 func_001634E0();
extern s32 func_00163560();
extern s32 func_00163788();
extern void func_001639C8();
extern s32 func_00163A88();
extern s32 func_00163AB8();
extern s32 func_00163B20(DmeService *svc, s32 target, u8 flags, const void *data, u32 size);
extern s32 func_00163CC8();
extern s32 func_00163D98();
extern s32 func_00163DC8();
extern s32 func_00163DF0();

/* Fills the peer interface table and publishes it in D_001A1B74. */
void func_001629D0(void) {
    D_001D7D00.initialize = func_00162B28;
    D_001D7D00.shutdown = func_00162D70;
    D_001D7D00.resolve = func_00162DF0;
    D_001D7D00.getRoute = func_00162E40;
    D_001D7D00.getEndpoint = func_00162EB0;
    D_001D7D00.getAddress = func_00162F70;
    D_001D7D00.getClient = func_00162FD0;
    D_001D7D00.slot1C = func_00163050;
    D_001D7D00.slot20 = func_00163290;
    D_001D7D00.configure = func_001634B0;
    D_001D7D00.slot28 = func_001634E0;
    D_001D7D00.slot2C = func_00163560;
    D_001D7D00.connect = func_00163788;
    D_001D7D00.disconnect = func_001639C8;
    D_001D7D00.poll = func_00163A88;
    D_001D7D00.update = func_00163AB8;
    D_001D7D00.send = func_00163B20;
    D_001D7D00.setValue = func_00163CC8;
    D_001D7D00.sendAddress = func_00163D98;
    D_001D7D00.slot4C = func_00163DC8;
    D_001D7D00.setCapacity = func_00163DF0;
    D_001A1B74 = &D_001D7D00;
}
/* localdecomp:end func_001629D0 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00162B28);
