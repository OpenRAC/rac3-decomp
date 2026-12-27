#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_00695368 */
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
    s32 message_count;
    s32 **unk_08;
} MpClanTextMessageList;
typedef struct MpClanTextMessage {
    /* 0x00 */ u8 pad[0xC8];
    /* 0xC8 */ u8 unk_C8;
    /* 0xCC */ s32 unk_CC;
    /* 0xD0 */ s32 unk_D0;
} MpClanTextMessage;
__asm__(".extern D_L39_0024D760, 16");
extern s32 *mp_lobby_context;
extern s32 text_get(s32);
extern s32 mp_clan_request_messages(void *);
extern void mp_menu_footer_centre_set(void *, s32, u32, f32, f32);

/*
 * Asks for the clan's messages and shows the newest. Refreshes the CLAN MESSAGE screen's text:
 * shows the clan's message (text 0x101E, or 0xFD5 and 0xFD6 for the two states) in the footer
 * (`mp_menu_footer_centre_set`) and clears the clan data's change flag
 * (`mp_clan_request_messages`).
 */
void mp_clan_message_screen_update(struct MpClanMessageMenu *menu)
{
    struct MpClanRecord *clan;
    MpClanTextMessageList *message_list;
    s32 change_count;
    s32 message_count;
    MpClanTextWidgetVtbl *methods;
    MpClanTextMessage *message;
    MpClanTextWidget *widget;

    message_list = 0;
    clan = (struct MpClanRecord *)mp_lobby_context[0x38 / 4];
    if (clan->unk_3EC != 0) {
        s32 idx = clan->list_index;
        if (idx >= 0) {
            message_list = (MpClanTextMessageList *)((u8 *)clan + 0x404 + idx * 12);
        }
    }
    if (menu->unk_2AC != 0) {
        if (clan->unk_3F4 == 0) {
            menu->change_count = clan->change_count;
            mp_clan_request_messages(clan);
            menu->unk_2AC = 0;
        }
        if (menu->unk_2AC != 0) {
            return;
        }
    }
    change_count = clan->change_count;
    if (menu->change_count == change_count) {
        return;
    }
    menu->change_count = change_count;
    message_count = message_list->message_count;
    menu->message_count = message_count;
    if (message_count == 0) {
        methods = ((struct MpClanTextWidget *)menu->widget)->vt;
        methods->fnB8(menu->widget, text_get(0x101E));
        widget = menu->widget;
        widget->vt->fn1C(widget, 2, 0);
        if (clan->unk_34 != 0) {
            mp_menu_footer_centre_set(menu, text_get(0xFD5), 0x706EC8FF, 1.0f, 1.0f);
        }
    } else {
        message = *(MpClanTextMessage **)message_list->unk_08;
        if (message->unk_C8 != 0) {
            menu->unk_2B4 = message->unk_CC;
            menu->unk_2B8 = message->unk_D0;
        } else {
            menu->unk_2B4 = -1;
        }
        widget = menu->widget;
        widget->vt->fnB8(widget, (s32)message);
        widget = menu->widget;
        widget->vt->fn1C(widget, 1, 0);
        if (clan->unk_34 != 0) {
            mp_menu_footer_centre_set(menu, text_get(0xFD6), 0x706EC8FF, 1.0f, 1.0f);
        }
    }
}
/* localdecomp:end func_L39_00695368 */

LINKER_REMNANT("asm/levels", func_L39_00695520);
