#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_lobby_screen_input.h"

/* localdecomp:start func_L39_00697130 */
/*
 * mp_clan_lobby_screen_input: Handles one menu event for %s (msg is the event code) and returns
 * 1 when used. It is the largest of the clan pages: Cross (7) acts on the highlighted widget,
 * opening the member's details (screen 27), the clan's chat and invitation operations
 * (`mp_clan_disband`, `mp_clan_transfer_leadership`, `mp_clan_remove_member`), or, for the leader, the question
 * boxes (mp_menu_message_box, the titled list `mp_menu_titled_list` to pick a new leader and the
 * two-choice popup `mp_menu_two_choice_popup`) before kick, leave and disband calls. The helpers
 * `mp_clan_lobby_screen_move_highlight`, `mp_clan_lobby_screen_check_state`, `mp_clan_lobby_screen_update_member_list`, `mp_clan_lobby_screen_refresh`, `mp_clan_lobby_screen_update_member_details`
 * and `mp_clan_lobby_screen_challenge` handle the highlight moves, the clan checks and the list refreshes.
 */
typedef struct MpClanInputWidget MpClanInputWidget;
typedef struct MpClanInputWidgetVtbl {
    char pad0[0x1C];
    void (*f1C)(MpClanInputWidget *, s32, s32);
    char pad20[0x10];
    void (*f30)(MpClanInputWidget *, f32 *, f32 *);
    char pad34[0x58];
    s32 (*f8C)(MpClanInputWidget *);
    char pad90[0x8];
    s32 (*f98)(MpClanInputWidget *);
    s32 (*f9C)(MpClanInputWidget *, f32 *, f32 *);
    char padA0[0x18];
    void (*fB8)(MpClanInputWidget *, void *);
} MpClanInputWidgetVtbl;
struct MpClanInputWidget {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    MpClanInputWidgetVtbl *f60;
};
typedef struct MpClanInputScreen {
    char pad0[0x110];
    MpClanInputWidget *f110[17];
    char pad154[0x290 - 0x154];
    s32 focus;
    char pad294[0x2A8 - 0x294];
    u8 f2A8;
    char pad2A9[0x2B0 - 0x2A9];
    s32 member_count;
    s32 member_ids[66];
    s32 member_names[65];
    s32 member_id;
} MpClanInputScreen;
typedef struct MpClanInputClan {
    s32 clan_id;
} MpClanInputClan;
typedef struct MpClanInputServices {
    char pad0[0x30];
    s32 *f30;
    char pad34[4];
    MpClanInputClan *f38;
    char pad3C[0xC];
    void *f48;
    void *f4C;
    char pad50[4];
    void *f54;
} MpClanInputServices;
typedef struct MpClanInputMenuManager {
    char pad0[0x284];
    s32 f284;
    s32 f288;
} MpClanInputMenuManager;
typedef struct MpClanInputPagePointers {
    char pad0[0xD0];
    void *fD0;
    char padD4[0xC];
    void *fE0;
    void *fE4;
} MpClanInputPagePointers;
typedef struct MpClanInputLocalState {
    char pad0[0x34];
    s32 f34;
    char pad38[0x80 - 0x38];
    u8 f80;
} MpClanInputLocalState;

extern MpClanInputServices *mp_lobby_context;
__asm__(".extern D_L39_0024D760, 16");
extern MpClanInputMenuManager *mp_menu_manager;
__asm__(".extern D_L39_00247914, 16");
extern MpClanInputPagePointers *mp_menu_manager_sda;
extern MpClanInputServices *mp_lobby_context_sda;
extern MpClanInputLocalState mp_network_state;
extern u8 mp_local_clan_tag[];
extern char mp_clan_tag_format[];
extern char mp_clan_player_message_format[];

extern void mp_clan_lobby_screen_refresh(MpClanInputScreen *);
extern void mp_clan_lobby_screen_update_member_list(MpClanInputScreen *);
extern void mp_clan_lobby_screen_update_member_details(MpClanInputScreen *);
extern s32 mp_clan_lobby_screen_check_state(MpClanInputScreen *);
extern void mp_menu_row_bars_set(MpClanInputScreen *, s32, s32, f32, f32, f32, f32, s32);
extern s32 mp_clan_lobby_screen_move_highlight(MpClanInputScreen *, s32);
extern s32 mp_menu_input(MpClanInputScreen *, s32);
extern s32 level_sound_play_now(s32, s32, s32);
extern void mp_player_details_select(void *, s32, s32);
extern s32 mp_channel_join_clan(void *, s32, s32 *);
extern void mp_city_set_channel(void *, s32);
extern char *text_get(s32);
extern void *mp_strcpy(void *, void *);
extern void *mp_strncpy(void *, void *, s32);
extern s32 mp_sprintf(u8 *, char *, ...);
extern s32 mp_menu_text_input(MpClanInputMenuManager *, char *, u8 *, s32, s32, s32, s32);
extern s32 mp_news_check_text(void *, u8 *, s32);
extern void mp_clan_set_tag(MpClanInputClan *, u8 *);
extern void mp_clan_lobby_screen_challenge(MpClanInputScreen *);
extern s32 mp_clan_get_opponent(MpClanInputClan *, s32 *, s32 *);
extern void mp_player_lookup_send_private(void *, s32, u8 *, s32);
extern s32 mp_clan_set_opponent(MpClanInputClan *, s32, s32);
extern void mp_menu_select_item(MpClanInputScreen *, s32, s32);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern s32 mp_menu_two_choice_popup(MpClanInputMenuManager *, char *, char *, s32);
extern s32 mp_menu_message_box(MpClanInputMenuManager *, void *, char *, s32, s32, f32);
extern void mp_clan_disband(MpClanInputClan *);
extern void mp_clan_refresh(MpClanInputClan *, s32);
extern s32 mp_menu_titled_list(MpClanInputMenuManager *, char *, s32 *, s32, s32);
extern s32 mp_clan_transfer_leadership(MpClanInputClan *, s32, s32);
extern void mp_clan_remove_member(MpClanInputClan *, s32);
extern void mp_menu_highlight_set(MpClanInputScreen *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Handles one menu event for the clan lobby screen (screen 9), the leader's page, and returns 1
   when used. Cross (7) acts on the highlighted widget: member details, clan channel, edit the
   clan tag, open pages 10 and 7, issue or withdraw a challenge, join the challenge channel, or
   disband the clan or pass on leadership. Event 8 on a member other than the player asks before
   removing them. */
s32 mp_clan_lobby_screen_input(MpClanInputScreen *menu, s32 event)
{
    u8 name[16];
    u8 tag_label[16];
    u8 withdraw_message[128];
    u8 disband_message[256];
    s32 clan_world_id;
    s32 opponent_clan_id, opponent_leader_id;
    s32 join_opponent_clan_id, join_opponent_leader_id;
    s32 challenge_world_id;
    f32 list_x, list_y;
    f32 button_x, button_y;
    MpClanInputClan *clan = mp_lobby_context->f38;
    s32 row_count;
    s32 focus;
    s32 arrow_flags;
    s32 button_arrow_flags;
    s32 row;
    s32 i;
    s32 first_enabled;
    s32 last_enabled;
    s32 widget_state;

    mp_clan_lobby_screen_refresh(menu);
    mp_clan_lobby_screen_update_member_list(menu);
    mp_clan_lobby_screen_update_member_details(menu);
    if (mp_clan_lobby_screen_check_state(menu)) {
        return 1;
    }
    row_count = menu->member_count;
    if (row_count > 12) {
        row_count = 12;
    }
    if (row_count < 1) {
        row_count = 1;
    }
    mp_menu_row_bars_set(menu, 0, row_count, 0.274f, 0.244999975f, 0.048f, 0.325000018f, 0x331465B7);
    if (mp_clan_lobby_screen_move_highlight(menu, event)) {
        return 1;
    }
    if (mp_menu_input(menu, event)) {
        return 1;
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        switch (menu->focus) {
        case 1:
            if (menu->member_id >= 0) {
                mp_player_details_select(mp_menu_manager_sda->fD0, menu->member_id, 1);
                mp_menu_manager->f284 = 0x1B;
            }
            return 1;
        case 9:
            if (clan->clan_id != -1) {
                if (mp_channel_join_clan(mp_lobby_context_sda->f4C, clan->clan_id, &clan_world_id)) {
                    mp_city_set_channel(mp_menu_manager_sda->fE4, clan_world_id);
                    mp_menu_manager->f284 = 0x20;
                }
            }
            return 1;
        case 15: {
            u8 *stored_tag = mp_local_clan_tag;
            s32 tag_ok;

            MpClanInputMenuManager *g;

            mp_strcpy(name, stored_tag);
            g = mp_menu_manager;
            mp_menu_text_input(g, text_get(0x168F), name, 0, 5, 0, 0);
            tag_ok = 1;
            if (name[0] != 0) {
                tag_ok = mp_news_check_text(mp_lobby_context->f54, name, 0);
            }
            if (tag_ok) {
                mp_clan_set_tag(clan, name);
                mp_strncpy(stored_tag, name, 5);
                stored_tag[5] = 0;
                mp_sprintf(tag_label, mp_clan_tag_format, name);
                menu->f110[7]->f60->fB8(menu->f110[7], tag_label);
            }
            return 1;
        }
        case 10:
            mp_menu_manager->f284 = 10;
            return 1;
        case 11:
            mp_menu_manager->f284 = 7;
            return 1;
        case 12:
            mp_clan_lobby_screen_challenge(menu);
            return 1;
        case 13:
            opponent_leader_id = -1;
            opponent_clan_id = -1;
            if (mp_clan_get_opponent(clan, &opponent_clan_id, &opponent_leader_id)) {
                mp_sprintf(withdraw_message, mp_clan_player_message_format, 0x4D, text_get(0x1733));
                mp_player_lookup_send_private(mp_lobby_context->f48, opponent_leader_id, withdraw_message, 0);
            }
            mp_clan_set_opponent(clan, -1, -1);
            menu->f110[12]->f60->f1C(menu->f110[12], 3, 0);
            menu->f110[13]->f60->f1C(menu->f110[13], 0, 0);
            menu->f110[14]->f60->f1C(menu->f110[14], 2, 0);
            menu->f110[8]->f60->fB8(menu->f110[8], text_get(0x1328));
            mp_menu_select_item(menu, 12, 0);
            return 1;
        case 14:
            if (mp_clan_get_opponent(clan, &join_opponent_clan_id, &join_opponent_leader_id)) {
                if (mp_channel_join_challenge(mp_lobby_context_sda->f4C, join_opponent_clan_id, clan->clan_id, &challenge_world_id)) {
                    mp_city_set_channel(mp_menu_manager_sda->fE0, challenge_world_id);
                    mp_menu_manager->f284 = 0x1F;
                }
            }
            return 1;
        case 16: {
            s32 choice = 0;
            s32 j;

            if (menu->member_count >= 2) {
                MpClanInputMenuManager *g = mp_menu_manager;
                char *t0 = text_get(0xFD2);
                char *t1 = text_get(0x1706);
                choice = mp_menu_two_choice_popup(g, t0, t1, 0);
            }
            if (choice == 0) {
                MpClanInputMenuManager *g = mp_menu_manager;
                char *t0 = text_get(0x1037);
                char *t1 = text_get(0x1031);
                if (mp_menu_message_box(g, t0, t1, 3, 0, 0.6f) == 1) {
                    mp_sprintf(disband_message, mp_clan_player_message_format, 0x4D, text_get(0x1732));
                    for (j = 0; j < menu->member_count; j++) {
                        if (menu->member_ids[j] != mp_network_state.f34) {
                            mp_player_lookup_send_private(mp_lobby_context_sda->f48, menu->member_ids[j], disband_message, 1);
                        }
                    }
                    mp_clan_set_opponent(clan, -1, -1);
                    mp_clan_disband(clan);
                    mp_clan_refresh(clan, 0);
                    mp_menu_manager->f288 = 8;
                }
            } else if (choice == 1) {
                MpClanInputMenuManager *g = mp_menu_manager;
                s32 new_leader_row = mp_menu_titled_list(g, text_get(0x1707), menu->member_names, menu->member_count, 0);
                if (new_leader_row >= 0) {
                    mp_clan_set_opponent(clan, -1, -1);
                    mp_clan_transfer_leadership(clan, menu->member_ids[new_leader_row], menu->member_names[new_leader_row]);
                    mp_clan_refresh(clan, 0);
                    mp_menu_manager->f288 = 6;
                }
            }
            mp_network_state.f80 = 0;
            return 1;
        }
        }
    }
    focus = menu->focus;
    if (event == 8 && focus == 1 && menu->member_id >= 0 && menu->member_id != *mp_lobby_context_sda->f30) {
        char *fmt = text_get(0x1038);
        MpClanInputMenuManager *g;
        char *t1;

        mp_sprintf(name, fmt, menu->f110[1]->f60->f98(menu->f110[1]));
        g = mp_menu_manager;
        t1 = text_get(0x1031);
        if (mp_menu_message_box(g, name, t1, 3, 0, 0.6f) == 1) {
            mp_clan_remove_member(mp_lobby_context->f38, menu->member_id);
            menu->f2A8 = 1;
        }
        return 1;
    }
    if (focus == 1) {
        MpClanInputWidget **p = menu->f110;

        menu->f110[1]->f60->f9C(menu->f110[1], &list_x, &list_y);
        p += menu->focus;
        row = (*p)->f60->f8C(*p);
        arrow_flags = 0;
        if (row > 0) {
            arrow_flags = focus;
        }
        if (row < menu->member_count - 1) {
            arrow_flags |= 2;
        }
        mp_menu_highlight_set(menu, arrow_flags, 3, 3, 0.274f, list_y + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        menu->f110[menu->focus]->f60->f30(menu->f110[menu->focus], &button_x, &button_y);
        first_enabled = -1;
        last_enabled = -1;
        for (i = 9; i < 17; i++) {
            if ((widget_state = menu->f110[i]->f4) == 3 || widget_state == 4 || widget_state == 5) {
                if (first_enabled == -1) {
                    first_enabled = i;
                }
                last_enabled = i;
            }
        }
        button_arrow_flags = menu->focus != first_enabled;
        if (menu->focus != last_enabled) {
            button_arrow_flags |= 2;
        }
        mp_menu_highlight_set(menu, button_arrow_flags, 3, 3, button_x, button_y + 0.0005f, 0.405f, 0.032f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_00697130 */
