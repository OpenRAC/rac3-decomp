#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00695368 */
/*
 * Refreshes the CLAN MESSAGE screen's text: shows the clan's message (text 0x101E, or 0xFD5 and
 * 0xFD6 for the two states) in the footer (`mp_menu_footer_centre_set`) and clears the clan data's change
 * flag (`mp_clan_request_messages`).
 */
/* ptr is passed to vt->fnB8 as its 2nd arg: retail leaves it live in $a1 for the jalr */
typedef struct MpClanTextWidgetVtbl {
    u8 pad0[0x1C];
    void (*fn1C)(void *, s32, s32);
    u8 pad20[0xB8 - 0x20];
    void (*fnB8)(void *, s32);
} MpClanTextWidgetVtbl;
typedef struct MpClanTextWidget {
    u8 pad0[0x60];
    MpClanTextWidgetVtbl *vt;
} MpClanTextWidget;
typedef struct MpClanTextMessageList {
    u8 pad0[4];
    s32 f4;
    s32 **f8;
} MpClanTextMessageList;
typedef struct MpClanTextLobby { u8 pad[0x38]; u8 *f38; } MpClanTextLobby;
typedef struct MpClanTextMessage { u8 pad[0xC8]; u8 fC8; s32 fCC; s32 fD0; } MpClanTextMessage;
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 text_get(s32);
extern s32 mp_clan_request_messages(void *);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);

void mp_clan_message_screen_update(u8 *menu)
{
    u8 *clan;
    MpClanTextMessageList *message_list;
    s32 change_count;
    s32 message_count;
    MpClanTextWidgetVtbl *methods;
    MpClanTextMessage *message;
    MpClanTextWidget *widget;

    message_list = 0;
    clan = (u8 *)mp_lobby_context[0x38 / 4];
    if (clan[0x3EC] != 0) {
        s32 idx = *(s32 *)(clan + 0x3F0);
        if (idx >= 0) {
            message_list = (MpClanTextMessageList *)(clan + 0x404 + idx * 12);
        }
    }
    if (menu[0x2AC] != 0) {
        if (clan[0x3F4] == 0) {
            *(s32 *)(menu + 0x2A8) = *(s32 *)(clan + 0x3FC);
            mp_clan_request_messages(clan);
            menu[0x2AC] = 0;
        }
        if (menu[0x2AC] != 0) {
            return;
        }
    }
    change_count = *(s32 *)(clan + 0x3FC);
    if (*(s32 *)(menu + 0x2A8) == change_count) {
        return;
    }
    *(s32 *)(menu + 0x2A8) = change_count;
    message_count = message_list->f4;
    *(s32 *)(menu + 0x2B0) = message_count;
    if (message_count == 0) {
        methods = (*(MpClanTextWidget **)(menu + 0x114))->vt;
        methods->fnB8(*(void **)(menu + 0x114), text_get(0x101E));
        widget = *(MpClanTextWidget **)(menu + 0x114);
        widget->vt->fn1C(widget, 2, 0);
        if (clan[0x34] != 0) {
            mp_menu_footer_centre_set(menu, text_get(0xFD5), 0x706EC8FF, 1.0f, 1.0f);
        }
    } else {
        message = *(MpClanTextMessage **)message_list->f8;
        if (message->fC8 != 0) {
            *(s32 *)(menu + 0x2B4) = message->fCC;
            *(s32 *)(menu + 0x2B8) = message->fD0;
        } else {
            *(s32 *)(menu + 0x2B4) = -1;
        }
        widget = *(MpClanTextWidget **)(menu + 0x114);
        widget->vt->fnB8(widget, (s32)message);
        widget = *(MpClanTextWidget **)(menu + 0x114);
        widget->vt->fn1C(widget, 1, 0);
        if (clan[0x34] != 0) {
            mp_menu_footer_centre_set(menu, text_get(0xFD6), 0x706EC8FF, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L39_00695368 */

LINKER_REMNANT("asm/levels", func_L39_00695520);
