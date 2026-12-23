#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_stop.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct MpMenuManager {
    u8 pad[0x110];
    u8 *arr[1];
} MpMenuManager;

/* localdecomp:start func_L39_00685FF0 */
/*
 * mp_menu_manager_stop: Stops the lobby's screen manager: clears the state bytes and the
 * record's field at +0x20, runs `mp_lobby_release_lists` on the record, destroys the manager through
 * its vtable (+8, flag 2) and returns the manager's address.
 */
typedef struct MpLobbyChatHandlerSlot {
    u8 pad0[0x20];
    s32 chat_message_handler;
} MpLobbyChatHandlerSlot;
typedef struct MpMenuManagerMethods {
    u8 pad0[8];
    void (*destroy)(void *, s32);
} MpMenuManagerMethods;
typedef struct MpMenuManagerObject {
    u8 pad0[0x60];
    MpMenuManagerMethods *vtable;
} MpMenuManagerObject;

extern MpLobbyChatHandlerSlot *mp_lobby_context __attribute__((section(".data")));
extern u8 mp_chat_text_enabled[];
extern u8 mp_chat_notice_enabled[];
extern MpMenuManagerObject *mp_menu_manager;
extern void mp_lobby_release_lists(void *);

MpMenuManagerObject *mp_menu_manager_stop(void) {
    MpLobbyChatHandlerSlot *state = mp_lobby_context;
    MpMenuManagerObject *manager;

    mp_chat_text_enabled[0] = 0;
    mp_chat_notice_enabled[0] = 0;
    state->chat_message_handler = 0;
    mp_lobby_release_lists(state);
    mp_menu_manager->vtable->destroy(mp_menu_manager, 2);
    manager = mp_menu_manager;
    mp_menu_manager = 0;
    return manager;
}
/* localdecomp:end func_L39_00685FF0 */
