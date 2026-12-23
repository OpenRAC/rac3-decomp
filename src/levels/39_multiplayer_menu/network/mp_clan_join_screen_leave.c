#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_join_screen_leave.h"

/* localdecomp:start func_L39_00695B28 */
/*
 * mp_clan_join_screen_leave: Closes the CLAN screen (screen 8, vtable `mp_clan_join_screen_vtable`) (vtable
 * +0xF0): pops the menu slot, closes the menu and releases the clan lookup (`mp_ladder_write_stats`,
 * `mp_ladder_read_stats`).
 */
__asm__(".extern D_L39_0024D760, 16");
extern void *mp_lobby_context;
extern void *mp_lobby_context_sda;
s32 mp_ladder_read_stats(void *, s32, s32, void *);
void mp_ladder_write_stats(void *, s32, void *);
void mp_menu_slot_pop(void);
void mp_menu_close(void *);
void mp_clan_join_screen_leave(void *menu)
{
    u8 stats[0x190];
    u8 *lobby;
    u8 *network;

    lobby = (u8 *)mp_lobby_context;
    if (mp_ladder_read_stats(*(void **)(lobby + 0x44), *(s32 *)*(void **)(lobby + 0x30), 0, stats)) {
        network = (u8 *)mp_lobby_context_sda;
        *(s32 *)(stats + 0x30) = *(s32 *)*(void **)(network + 0x38);
        mp_ladder_write_stats(*(void **)(network + 0x44), 0, stats);
    }
    mp_menu_slot_pop();
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00695B28 */

/* localdecomp:start func_L39_00695BA0 */
/*
 * mp_clan_join_screen_input: Handles one menu event for the CLAN screen (screen 8, vtable
 * `mp_clan_join_screen_vtable`) (msg) and returns 1 when used. The page lists the clans to join. Cross (7)
 * asks (text 0x149E, Yes and No, 0x1031 and 0x1039 for the answers) whether to join the
 * highlighted clan or opens the keyboard to search for one (mp_menu_text_input), and calls the
 * clan join operations (`mp_clan_create`, `mp_clan_answer_invite`, `mp_news_check_text`). Other events
 * go to mp_menu_input and the highlight helpers.
 */
typedef struct MpClanJoinInputWidget MpClanJoinInputWidget;
typedef struct MpClanJoinInputWidgetVtbl {
    char pad0[0x8C];
    s32 (*f8C)(MpClanJoinInputWidget *);
    char pad90[0x8];
    s32 (*f98)(MpClanJoinInputWidget *);
    s32 (*f9C)(MpClanJoinInputWidget *, f32 *, f32 *);
} MpClanJoinInputWidgetVtbl;
struct MpClanJoinInputWidget {
    char pad0[0x60];
    MpClanJoinInputWidgetVtbl *f60;
};
typedef struct MpClanJoinInputScreen {
    char pad0[0x110];
    MpClanJoinInputWidget *f110[4];
    char pad120[0x290 - 0x120];
    s32 focus;
    char pad294[0x2AC - 0x294];
    u8 refresh_pending;
    char pad2AD[0x2B4 - 0x2AD];
    u8 new_clan_name[0x50];
    s32 invitation_count;
    s32 invitation_ids[16];
} MpClanJoinInputScreen;
typedef struct MpClanJoinInputLobby {
    char pad0[0x38];
    void *f38;
    char pad3C[0x54 - 0x3C];
    s32 f54;
} MpClanJoinInputLobby;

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
    void *manager;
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
    clan = ((MpClanJoinInputLobby *)mp_lobby_context)->f38;
    news_service = ((MpClanJoinInputLobby *)mp_lobby_context)->f54;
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
        if (mp_strcmp((char *)menu->new_clan_name, mp_clan_join_empty_text) != 0) {
            if (mp_news_check_text(news_service, menu->new_clan_name, 0) != 0) {
                mp_clan_create(clan, menu->new_clan_name);
                mp_clan_refresh(clan, 0);
            }
        }
    } else if (event == 7) {
        s32 response;
        MpClanJoinInputLobby *lobby;

        focus = menu->focus;
        if (focus != 2) {
            goto idle;
        }
        row = menu->f110[2]->f60->f8C(menu->f110[2]);
        if (row < 0) {
            goto handled;
        }
        invitation_id = menu->invitation_ids[row];
        if (invitation_id < 0) {
            goto handled;
        }
        format = text_get(0x149E);
        mp_sprintf(question, format, menu->f110[2]->f60->f98(menu->f110[2]));
        manager = mp_menu_manager;
        response = mp_menu_message_box(manager, question, text_get(0x1031), 3, 0.6f, 0);
        if (response == 1) {
            mp_clan_answer_invite(clan, invitation_id, 1, mp_clan_join_empty_text);
        } else if (response == 2) {
            mp_clan_answer_invite(clan, invitation_id, 2, mp_clan_join_empty_text);
        }
        lobby = (MpClanJoinInputLobby *)mp_lobby_context;
        mp_clan_refresh(lobby->f38, 0);
        menu->refresh_pending = 1;
    } else if (event == 8) {
        s32 r;

        if (menu->focus != 2) {
            goto idle;
        }
        row = menu->f110[2]->f60->f8C(menu->f110[2]);
        if (row < 0) {
            goto handled;
        }
        invitation_id = menu->invitation_ids[row];
        if (invitation_id < 0) {
            goto handled;
        }
        format = text_get(0x1039);
        mp_sprintf(question, format, menu->f110[2]->f60->f98(menu->f110[2]));
        manager = mp_menu_manager;
        r = mp_menu_message_box(manager, question, text_get(0x1031), 3, 0.6f, 0);
        if (r == 1) {
            mp_clan_answer_invite(((MpClanJoinInputLobby *)mp_lobby_context)->f38, invitation_id, 2, mp_clan_join_empty_text);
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

        widget_slot = menu->f110;
        menu->f110[2]->f60->f9C(menu->f110[2], &list_x, &list_y);
        widget_slot += menu->focus;
        r = (*widget_slot)->f60->f8C(*widget_slot);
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
