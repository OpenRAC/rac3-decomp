#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00165948(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00165948 */
/* PeerTransportApi (structs/mp_dme_item.h) with every slot named; 0x58 is never set here.
   The slots hold functions of several types, so they are plain pointers; the functions
   keep the prototypes of their own files (unprototyped here where that is compatible). */
typedef struct {
    void *entry00;
    void *entry04;
    void *release;
    void *entry0C;
    void *entry10;
    void *entry14;
    void *entry18;
    void *entry1C;
    void *entry20;
    void *entry24;
    void *entry28;
    void *getAddress;
    void *entry30;
    void *entry34;
    void *entry38;
    void *entry3C;
    void *entry40;
    void *send;
    void *entry48;
    void *receive;
    void *entry50;
    void *entry54;
    void *entry58;
    void *entry5C;
    void *entry60;
    void *entry64;
    void *refresh;
} PeerTransportTable_165948;

extern PeerTransportTable_165948 D_001D7D58;
extern PeerTransportTable_165948 *D_001A1B78;
extern u8 *func_00165AF8();
extern s32 func_00165B08();
extern void func_00165CF8();
extern s32 func_00165DC8();
extern s32 func_00165E40();
extern s32 func_00165E58();
extern s32 func_00165EB0();
extern s32 func_00165ED0();
extern s32 func_00165FE8();
extern s32 func_00166100();
extern s32 func_00166198();
extern s32 func_001661F8();
extern s32 func_00166280();
extern s32 func_001662A8();
extern void func_00166490();
extern void func_00166520();
extern s32 func_00166530(DmeEndpointState *, DmeRemote *, u8, s32, s32);
extern s32 func_00166778();
extern s32 func_00166870(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);
extern s32 func_00166A40();
extern s32 func_00166C90();
extern s32 func_00166DD8();
extern s32 func_00166EE8();
extern s32 func_00166F30();
extern s32 func_00166FD8();
extern s32 func_00167150();

/* Fill the peer transport table, then publish it in D_001A1B78. */
void func_00165948(void) {
    PeerTransportTable_165948 *api = &D_001D7D58;

    api->entry00 = func_00165AF8;
    api->entry04 = func_00165B08;
    api->release = func_00165CF8;
    api->entry0C = func_00165DC8;
    api->entry10 = func_00165E40;
    api->entry14 = func_00165E58;
    api->entry18 = func_00165EB0;
    api->entry1C = func_00165ED0;
    api->entry20 = func_00165FE8;
    api->entry24 = func_00166100;
    api->entry28 = func_00166198;
    api->getAddress = func_001661F8;
    api->entry30 = func_00166280;
    api->entry34 = func_001662A8;
    api->entry38 = func_00166490;
    api->entry3C = func_00166520;
    api->entry40 = func_00166530;
    api->send = func_00166778;
    api->entry48 = func_00166870;
    api->receive = func_00166A40;
    api->entry50 = func_00166C90;
    api->entry54 = func_00166DD8;
    api->entry5C = func_00166EE8;
    api->entry60 = func_00166F30;
    api->entry64 = func_00166FD8;
    api->refresh = func_00167150;
    D_001A1B78 = api;
}
/* localdecomp:end func_00165948 */
