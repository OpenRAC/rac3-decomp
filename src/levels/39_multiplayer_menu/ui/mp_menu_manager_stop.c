#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_manager_stop.h"
#include "structs/ui_types.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);


typedef void (*Fn_00686768)(void *);

/* localdecomp:start func_L39_00685FF0 */
/*
 * Stops the lobby's screen manager: clears the state bytes and the record's field, runs
 * `mp_lobby_release_lists` on the record, destroys the manager through its vtable (+8, flag 2) and
 * returns the manager's address.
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

/* Closes the menu manager and takes it out of the chat. */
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
