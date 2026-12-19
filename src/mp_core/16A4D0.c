#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0016A4D0 */
/* ServerApi (structs/mp_dme_transport.h) with every slot named. The slots hold functions of several
   types, so they are plain pointers; the functions keep the prototypes of their own files. */
typedef struct {
    void *open;
    void *entry04;
    void *entry08;
    void *initialize;
    void *shutdown;
    void *stopDiscovery;
    void *entry18;
    void *disconnect;
    void *entry20;
    void *poll;
    void *pollDiscovery;
    void *entry2C;
    void *entry30;
    void *entry34;
    void *probe;
    void *entry3C;
    void *entry40;
    void *entry44;
    void *entry48;
    void *getAddress;
    void *configure;
    void *entry54;
    void *setFirst;
    void *setSecond;
    void *defaults;
    void *entry64;
    void *entry68;
    void *entry6C;
} ServerApiTable_16A4D0;

extern ServerApiTable_16A4D0 D_001D7E30;
extern ServerApiTable_16A4D0 *D_001A1B64;
extern s32 func_0016A758();
extern u8 *func_0016A768();
extern s32 func_0016A778();
extern s32 func_0016A848();
extern s32 func_0016A980();
extern s32 func_0016A9C0();
extern s32 func_0016AA80();
extern s32 func_0016AAD0();
extern s32 func_0016AB10();
extern s32 func_0016AB80();
extern s32 func_0016ABD0();
extern s32 func_0016AC10();
extern s32 func_0016ACE0();
extern s32 func_0016ADE8();
extern s32 func_0016AE18();
extern s32 func_0016AEB0();
extern s32 func_0016B078();
extern s32 func_0016B0D0();
extern s32 func_0016B128();
extern s32 func_0016B1A0();
extern s32 func_0016B210();
extern s32 func_0016B298();
extern s32 func_0016B370();
extern s32 func_0016B3F8();
extern void func_0016B480();
extern void func_0016B4D8();
extern s32 func_0016B4E0();
extern s32 func_0016B538();

/* Fill the server API table, then publish it in D_001A1B64. */
void func_0016A4D0(void) {
    ServerApiTable_16A4D0 *api = &D_001D7E30;

    api->open = func_0016AA80;
    api->entry04 = func_0016A758;
    api->entry08 = func_0016A768;
    api->initialize = func_0016A778;
    api->shutdown = func_0016A848;
    api->stopDiscovery = func_0016A980;
    api->entry18 = func_0016A9C0;
    api->disconnect = func_0016AAD0;
    api->entry20 = func_0016AB10;
    api->poll = func_0016AB80;
    api->pollDiscovery = func_0016ABD0;
    api->entry2C = func_0016AC10;
    api->entry30 = func_0016ACE0;
    api->entry34 = func_0016ADE8;
    api->probe = func_0016AE18;
    api->entry3C = func_0016AEB0;
    api->entry40 = func_0016B078;
    api->entry44 = func_0016B0D0;
    api->entry48 = func_0016B128;
    api->getAddress = func_0016B1A0;
    api->configure = func_0016B210;
    api->entry54 = func_0016B298;
    api->setFirst = func_0016B370;
    api->setSecond = func_0016B3F8;
    api->defaults = func_0016B480;
    api->entry64 = func_0016B4D8;
    api->entry68 = func_0016B4E0;
    api->entry6C = func_0016B538;
    D_001A1B64 = api;
}
/* localdecomp:end func_0016A4D0 */
