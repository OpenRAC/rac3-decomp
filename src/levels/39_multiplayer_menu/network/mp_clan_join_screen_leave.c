#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_join_screen_leave.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00695B28 */
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern struct MpLobbyContext *mp_lobby_context_sda;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ s32 unk_30;
} MpClanJoinScreenLeaveStats;

s32 mp_ladder_read_stats(void *, s32, s32, void *);
void mp_ladder_write_stats(void *, s32, void *);
void mp_menu_slot_pop(void);
void mp_menu_close(void *);
/* Leaves the clan invitations: saves the lists in the player's statistics and closes the menu. */
void mp_clan_join_screen_leave(void *menu)
{
    u8 stats[0x190];
    struct MpLobbyContext *lobby;
    struct MpLobbyContext *network;

    lobby = mp_lobby_context;
    if (mp_ladder_read_stats(lobby->ladder, *(s32 *)lobby->account, 0, stats)) {
        network = mp_lobby_context_sda;
        ((MpClanJoinScreenLeaveStats *)stats)->unk_30 = *(s32 *)network->clan;
        mp_ladder_write_stats(network->ladder, 0, stats);
    }
    mp_menu_slot_pop();
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00695B28 */

/* localdecomp:start func_L39_00695BA0 */
typedef struct MpClanJoinInputWidget MpClanJoinInputWidget;
typedef struct MpClanJoinInputWidgetVtbl {
    char pad0[0x8C];
    s32 (*unk_8C)(MpClanJoinInputWidget *);
    char pad90[0x8];
    s32 (*unk_98)(MpClanJoinInputWidget *);
    s32 (*unk_9C)(MpClanJoinInputWidget *, f32 *, f32 *);
} MpClanJoinInputWidgetVtbl;
struct MpClanJoinInputWidget {
    char pad0[0x60];
    MpClanJoinInputWidgetVtbl *unk_60;
};
typedef struct MpClanJoinInputScreen {
    char pad0[0x110];
    MpClanJoinInputWidget *widget_slot[4];
    char pad120[0x290 - 0x120];
    s32 focus;
    char pad294[0x2AC - 0x294];
    u8 refresh_pending;
    char pad2AD[0x2B4 - 0x2AD];
    u8 new_clan_name[0x50];
    s32 invitation_count;
    s32 invitation_ids[16];
} MpClanJoinInputScreen;

__asm__(".extern D_L39_00247914, 16");
extern void *mp_menu_manager;
extern char mp_clan_join_empty_text[];


/* Handles one menu event for the CLAN screen (screen 8, vtable `mp_clan_join_screen_vtable`), where a player
   without a clan sees invitations. Event 6 opens the keyboard to create a clan with the typed
   name; Cross (7) on an invitation asks whether to answer it (text 0x149E) and sends the reply 1
   or 2; event 8 asks (text 0x1039) before sending reply 2, probably a decline. Returns 1 when
   used. */
s32 mp_clan_join_screen_input(MpClanJoinInputScreen *menu, s32 event)
{
    char question[0x50];
    f32 list_x, list_y;
    s32 news_service;
    void *clan;
    s32 focus;
    s32 row;
    s32 invitation_id;
    char *format;
    struct MpMenuManager *manager;
    extern void mp_clan_join_screen_tick_refresh(void *);
    extern s32 mp_clan_join_screen_check_state(void *);
    extern void mp_clan_join_screen_update_invitations(void *);
    extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
    extern s32 mp_menu_input(void *, s32);
    extern s32 mp_menu_text_input(void *, char *, u8 *, s32, s32, s32, s32);
    extern s32 mp_strcmp(char *, char *);
    extern s32 mp_news_check_text(s32, void *, s32);
    extern s32 mp_clan_create(void *, void *);
    extern s32 mp_clan_refresh(void *, s32);
    extern char *text_get(s32);
    extern s32 mp_sprintf(char *, char *, ...);
    extern s32 mp_menu_message_box(void *, char *, char *, s32, f32, s32);
    extern s32 mp_clan_answer_invite(void *, s32, s32, void *);
    extern void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

    mp_clan_join_screen_tick_refresh(menu);
    clan = ((struct MpLobbyContext *)mp_lobby_context)->clan;
    news_service = *(s32 *)&((struct MpLobbyContext *)mp_lobby_context)->news;
    mp_menu_highlight_set(menu, 0, 3, 3, 1.5f, 1.5f, 0.32500002f, 0.035f, 0.045f, 0.1f);
    if (mp_clan_join_screen_check_state(menu) != 0) {
        return 1;
    }
    mp_clan_join_screen_update_invitations(menu);
    if (mp_menu_input(menu, event) != 0) {
        return 1;
    }
    if (event == 6) {
        mp_menu_text_input(mp_menu_manager, mp_clan_join_empty_text, menu->new_clan_name, 0, 0x10, 0, 0);
        if (mp_strcmp(menu->new_clan_name, mp_clan_join_empty_text) != 0) {
            if (mp_news_check_text(news_service, menu->new_clan_name, 0) != 0) {
                mp_clan_create(clan, menu->new_clan_name);
                mp_clan_refresh(clan, 0);
            }
        }
    } else if (event == 7) {
        s32 response;
        struct MpLobbyContext *lobby;

        focus = menu->focus;
        if (focus != 2) {
            goto idle;
        }
        row = menu->widget_slot[2]->unk_60->unk_8C(menu->widget_slot[2]);
        if (row < 0) {
            goto handled;
        }
        invitation_id = menu->invitation_ids[row];
        if (invitation_id < 0) {
            goto handled;
        }
        format = text_get(0x149E);
        mp_sprintf(question, format, menu->widget_slot[2]->unk_60->unk_98(menu->widget_slot[2]));
        manager = mp_menu_manager;
        response = mp_menu_message_box(manager, question, text_get(0x1031), 3, 0.6f, 0);
        if (response == 1) {
            mp_clan_answer_invite(clan, invitation_id, 1, mp_clan_join_empty_text);
        } else if (response == 2) {
            mp_clan_answer_invite(clan, invitation_id, 2, mp_clan_join_empty_text);
        }
        lobby = (struct MpLobbyContext *)mp_lobby_context;
        mp_clan_refresh(lobby->clan, 0);
        menu->refresh_pending = 1;
    } else if (event == 8) {
        s32 r;

        if (menu->focus != 2) {
            goto idle;
        }
        row = menu->widget_slot[2]->unk_60->unk_8C(menu->widget_slot[2]);
        if (row < 0) {
            goto handled;
        }
        invitation_id = menu->invitation_ids[row];
        if (invitation_id < 0) {
            goto handled;
        }
        format = text_get(0x1039);
        mp_sprintf(question, format, menu->widget_slot[2]->unk_60->unk_98(menu->widget_slot[2]));
        manager = mp_menu_manager;
        r = mp_menu_message_box(manager, question, text_get(0x1031), 3, 0.6f, 0);
        if (r == 1) {
            mp_clan_answer_invite(((struct MpLobbyContext *)mp_lobby_context)->clan, invitation_id, 2, mp_clan_join_empty_text);
            menu->refresh_pending = r;
        }
    } else {
        goto other;
    }
handled:
    return 1;
other:
    if (menu->focus == 2) {
        s32 r;
        s32 last_row;
        s32 arrow_flags;
        MpClanJoinInputWidget **widget_slot;

        widget_slot = menu->widget_slot;
        menu->widget_slot[2]->unk_60->unk_9C(menu->widget_slot[2], &list_x, &list_y);
        widget_slot += menu->focus;
        r = (*widget_slot)->unk_60->unk_8C(*widget_slot);
        last_row = menu->invitation_count - 1;
        arrow_flags = 0 < r;
        if (r < last_row) {
            arrow_flags |= 2;
        }
        mp_menu_highlight_move(menu, arrow_flags, 3, 3, 0.274f, list_y + -0.0015f);
        goto done;
    }
idle:
    mp_menu_highlight_move(menu, 0, 3, 3, 2.0f, 2.0f);
done:
    return 0;
}
/* localdecomp:end func_L39_00695BA0 */
