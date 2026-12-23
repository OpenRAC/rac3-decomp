#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00695198 */
/*
 * mp_clan_message_screen_leave: Closes the CLAN MESSAGE screen (screen 7, vtable
 * `mp_clan_message_screen_vtable`) (vtable +0xF0): pops the menu slot and closes the menu.
 */
extern void mp_menu_close(void *);
extern void mp_clan_message_screen_leave(void *);

extern void mp_menu_slot_pop();
void mp_clan_message_screen_leave(void *menu) {
    mp_menu_slot_pop(menu);
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00695198 */

/* localdecomp:start func_L39_006951C8 */
/*
 * mp_clan_message_screen_input: Handles one menu event for the CLAN MESSAGE screen (screen 7,
 * vtable `mp_clan_message_screen_vtable`) and returns 1 when used. Cross (7) opens the keyboard
 * (mp_menu_text_input) to edit the clan message and sends it with the clan calls
 * (`mp_clan_post_message`, `mp_clan_edit_message`, `mp_clan_delete_message`); the other events go to the menu's
 * default handling (mp_menu_input) and the clan checks `mp_clan_message_screen_check_state` and `mp_clan_message_screen_update`.
 */
typedef struct MpClanEditTextWidgetVtbl MpClanEditTextWidgetVtbl;
typedef struct { u8 pad[0x60]; MpClanEditTextWidgetVtbl *vt; } MpClanEditTextWidget;
struct MpClanEditTextWidgetVtbl {
    u8 pad[0xC4];
    s32 (*text)(MpClanEditTextWidget *);
};
typedef struct { u8 pad[0x34]; u8 is_leader; } MpClanEditRecord;
typedef struct { u8 pad[0x38]; MpClanEditRecord *f38; } MpClanEditLobby;
typedef struct {
    u8 pad0[0x114];
    MpClanEditTextWidget *f114;
    u8 pad1[0x2AC - 0x118];
    u8 refresh_pending;
    u8 pad2[0x2B4 - 0x2AD];
    s32 message_id;
} MpClanEditScreen;
__asm__(".extern D_L39_0024D760, 16");
extern MpClanEditLobby *mp_lobby_context;
__asm__(".extern D_L39_00247914, 16");
extern void *mp_menu_manager;
extern u8 D_L39_00247F60[];
extern s32 mp_clan_message_screen_check_state(MpClanEditScreen *);
extern void mp_clan_message_screen_update(u8 *);
extern s32 mp_menu_input(MpClanEditScreen *, s32);
extern void level_sound_play_now(s32, s32, s32);
extern void mp_strncpy(s32, s32, s32);
extern void mp_menu_text_input(void *, u8 *, u8 *, s32, s32, s32, s32);
extern void mp_clan_delete_message(MpClanEditRecord *);
extern void mp_clan_edit_message(MpClanEditRecord *, s32, u8 *);
extern void mp_clan_post_message(MpClanEditRecord *, u8 *);

s32 mp_clan_message_screen_input(MpClanEditScreen *menu, s32 event)
{
    u8 message[200];
    s32 message_id;
    s32 x;
    MpClanEditRecord *clan = mp_lobby_context->f38;

    if (mp_clan_message_screen_check_state(menu) != 0) {
        return 1;
    }
    mp_clan_message_screen_update((u8 *)menu);
    if (mp_menu_input(menu, event) != 0) {
        return 1;
    }
    if (clan->is_leader == 0 || menu->refresh_pending != 0 || event != 6) {
        return 0;
    }
    level_sound_play_now(4, 0, 0);
    mp_strncpy((s32)message, menu->f114->vt->text(menu->f114), 200);
    message[199] = 0;
    x = menu->message_id;
    if (x == 0) {
        message[0] = 0;
    }
    mp_menu_text_input(mp_menu_manager, D_L39_00247F60, message, 0, 200, 0, 0);
    message_id = menu->message_id;
    x = message[0];
    if (x == 0) {
        /* An emptied text deletes the message; otherwise edit the existing one or post a new
           one. */
        mp_clan_delete_message(clan);
    } else if (message_id > 0) {
        mp_clan_edit_message(clan, message_id, message);
    } else {
        mp_clan_post_message(clan, message);
    }
    x = 1;
    menu->refresh_pending = x;
    return 1;
}
/* localdecomp:end func_L39_006951C8 */
