#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00175908(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00175908 */
/* StreamApi (structs/mp_dme.h) with every slot named and one more at 0x40; the entries are
   unprototyped so each function keeps the prototype of its own file. */
typedef struct {
    s32 (*initialize)();
    s32 (*shutdown)();
    s32 (*poll)();
    s32 (*open)();
    s32 (*disconnect)();
    s32 (*connect)();
    s32 (*isActive)();
    s32 (*openClient)();
    s32 (*closeClient)();
    s32 (*entry24)();
    s32 (*configure)();
    s32 (*entry2C)();
    s32 (*getStream)();
    s32 (*entry34)();
    s32 (*stopStream)();
    s32 (*getStatus)();
    s32 (*entry40)();
} StreamApiTable_175908;

extern StreamApiTable_175908 D_001E7DB0;
extern StreamApiTable_175908 *D_001A1B68;
extern s32 func_00174B08();
extern s32 func_00174B68();
extern s32 func_00174B98();
extern s32 func_00174BE0();
extern s32 func_00174E50();
extern s32 func_00174EB0();
extern s32 func_00174F38();
extern s32 func_00175190();
extern s32 func_00175210();
extern s32 func_00175298();
extern s32 func_001746E8();
extern s32 func_00174768();
extern s32 func_001747D8();
extern s32 func_001748A8();
extern s32 func_00174988();
extern s32 func_001749F0();
extern s32 func_00174A60();

/* Fill the stream API table, then publish it in D_001A1B68. */
void func_00175908(void) {
    StreamApiTable_175908 *api = &D_001E7DB0;

    api->initialize = func_00174B08;
    api->shutdown = func_00174B68;
    api->poll = func_00174B98;
    api->open = func_00174BE0;
    api->disconnect = func_00174E50;
    api->connect = func_00174EB0;
    api->isActive = func_00174F38;
    api->openClient = func_00175190;
    api->closeClient = func_00175210;
    api->entry24 = func_00175298;
    api->configure = func_001746E8;
    api->entry2C = func_00174768;
    api->getStream = func_001747D8;
    api->entry34 = func_001748A8;
    api->stopStream = func_00174988;
    api->getStatus = func_001749F0;
    api->entry40 = func_00174A60;
    D_001A1B68 = api;
}
/* localdecomp:end func_00175908 */
