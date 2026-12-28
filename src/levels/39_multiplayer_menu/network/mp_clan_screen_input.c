#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_input.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager_sda;

/* localdecomp:start func_L39_00693F70 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct S_00693F70_obj S_00693F70_obj;

typedef struct S_00693F70_vt {
    char pad0[0x1C];
    void (*unk_1C)(S_00693F70_obj *, s32, s32);
    char pad20[0x10];
    void (*unk_30)(S_00693F70_obj *, f32 *, f32 *);
    char pad34[0x58];
    s32 (*unk_8C)(S_00693F70_obj *);
    char pad90[0xC];
    s32 (*unk_9C)(S_00693F70_obj *, f32 *, f32 *);
} S_00693F70_vt;

struct S_00693F70_obj {
    s32 unk_00;
    s32 widget_state;
    char pad8[0x58];
    S_00693F70_vt *unk_60;
};

typedef struct S_00693F70_self {
    char pad0[0x110];
    S_00693F70_obj *unk_110[9];
    char pad134[0x15C];
    s32 focus;
    char pad294[0x30];
    s32 member_count;
    char pad2C8[0x10C];
    s32 member_id;
} S_00693F70_self;

typedef struct S_00693F70_mgr {
    s32 clan_id;
} S_00693F70_mgr;

typedef struct S_00693F70_glob {
    char pad0[0x30];
    s32 *unk_30;
    char pad34[4];
    S_00693F70_mgr *clan;
} S_00693F70_glob;




extern struct MpMenuManager *mp_menu_manager;
extern struct MpLobbyContext *mp_lobby_context_sda;

extern s32 mp_clan_screen_check_state(S_00693F70_self *, s32);
extern void mp_clan_screen_update_header(S_00693F70_self *);
extern void mp_clan_screen_update_member_list(S_00693F70_self *);
extern void mp_clan_screen_update_member_details(S_00693F70_self *);
extern void mp_clan_screen_update_message(S_00693F70_self *);
extern void mp_menu_row_bars_set(S_00693F70_self *, s32, s32, f32, f32, f32, f32, s32);
extern s32 mp_clan_screen_move_highlight(S_00693F70_self *, s32);
extern s32 mp_menu_input(S_00693F70_self *, s32);
extern void mp_player_details_select(void *, s32, s32);
extern s32 mp_channel_join_clan(void *, s32, s32 *);
extern void mp_city_set_channel(void *, s32);
extern s32 mp_clan_get_opponent(S_00693F70_mgr *, s32 *, s32 *);
extern s32 mp_channel_join_challenge(void *, s32, s32, s32 *);
extern void mp_menu_select_item(S_00693F70_self *, s32, s32);
extern s32 text_get(s32);
extern s32 mp_menu_message_box(struct MpMenuManager *, s32, s32, s32, s32, f32);
extern s32 mp_clan_remove_member(S_00693F70_mgr *, s32);
extern s32 mp_clan_refresh(S_00693F70_mgr *, s32);
extern void mp_menu_highlight_set(S_00693F70_self *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/*
 * Input of the clan screen: refreshes its parts, moves the highlight and runs the chosen action.
 * Cross (7) on a member opens the player details (screen 27), the clan buttons open the city lobby
 * (0x1F, 0x20) or the leave and kick questions (text 0x1395 with a Yes and No box) and call the
 * clan operations (`mp_clan_remove_member`, `mp_channel_join_challenge`, `mp_channel_join_clan`,
 * `mp_clan_get_opponent`). The lists are refreshed through `mp_clan_screen_check_state`,
 * `mp_clan_screen_update_member_details`, `mp_clan_screen_move_highlight`,
 * `mp_clan_screen_update_message` and `mp_clan_screen_update_member_list`.
 */
s32 mp_clan_screen_input(S_00693F70_self *menu, s32 event)
{
    s32 clan_world_id;
    s32 opponent_clan_id, opponent_leader_id, challenge_world_id, d;
    f32 list_x, list_y, button_x, button_y;
    S_00693F70_mgr *clan = ((S_00693F70_glob *)mp_lobby_context)->clan;
    s32 selected;
    s32 row;
    s32 row_count;
    s32 arrow_flags;
    s32 button_arrow_flags;
    s32 i;
    s32 first_enabled;
    s32 last_enabled;
    s32 widget_state;

    selected = mp_clan_screen_check_state(menu, event);
    if (selected != 0) {
        return 1;
    }
    mp_clan_screen_update_header(menu);
    mp_clan_screen_update_member_list(menu);
    mp_clan_screen_update_member_details(menu);
    mp_clan_screen_update_message(menu);
    row_count = menu->member_count;
    if (row_count > 12) {
        row_count = 12;
    }
    if (selected >= row_count) {
        row_count = 1;
    }
    mp_menu_row_bars_set(menu, 0, row_count, 0.274f, 0.244999975f, 0.048f, 0.325000018f, 0x331465B7);
    if (mp_clan_screen_move_highlight(menu, event)) {
        return 1;
    }
    if (mp_menu_input(menu, event)) {
        return 1;
    }
    selected = menu->focus;
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        switch (selected) {
        case 1:
            if (menu->member_id >= 0) {
                mp_player_details_select(((struct MpMenuManager *)mp_menu_manager_sda)->screens[27], menu->member_id, 1);
                mp_menu_manager->goto_id = 0x1B;
            }
            return 1;
        case 8:
            if (clan->clan_id != -1) {
                if (mp_channel_join_clan(mp_lobby_context_sda->channels, clan->clan_id, &clan_world_id)) {
                    mp_city_set_channel(((struct MpMenuManager *)mp_menu_manager_sda)->screens[32], clan_world_id);
                    mp_menu_manager->goto_id = 0x20;
                }
            }
            return 1;
        case 9:
            if (mp_clan_get_opponent(clan, &opponent_clan_id, &opponent_leader_id)) {
                if (mp_channel_join_challenge(mp_lobby_context_sda->channels, opponent_clan_id, clan->clan_id, &challenge_world_id)) {
                    mp_city_set_channel(((struct MpMenuManager *)mp_menu_manager_sda)->screens[31], challenge_world_id);
                    mp_menu_manager->goto_id = 0x1F;
                }
            } else {
                menu->unk_110[9]->unk_60->unk_1C(menu->unk_110[9], 2, 0);
                mp_menu_select_item(menu, 8, 0);
            }
            return 1;
        case 10: {
            struct MpMenuManager *g = mp_menu_manager;
            s32 t0 = text_get(0x1395);
            s32 t1 = text_get(0x1031);

            if (mp_menu_message_box(g, t0, t1, 3, 0, 0.6f) == 1) {
                mp_clan_remove_member(((S_00693F70_glob *)mp_lobby_context)->clan,
                                  *((S_00693F70_glob *)mp_lobby_context)->unk_30);
                mp_clan_refresh(((S_00693F70_glob *)mp_lobby_context)->clan, 0);
                mp_menu_manager->replace_id = 8;
            }
            return 1;
        }
        }
    }
    if (selected == 1) {
        S_00693F70_obj **p = menu->unk_110;

        menu->unk_110[1]->unk_60->unk_9C(menu->unk_110[1], &list_x, &list_y);
        p += menu->focus;
        row = (*p)->unk_60->unk_8C(*p);
        arrow_flags = 0;
        if (row > 0) {
            arrow_flags = selected;
        }
        if (row < menu->member_count - 1) {
            arrow_flags |= 2;
        }
        mp_menu_highlight_set(menu, arrow_flags, 3, 3, 0.274f, list_y + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        menu->unk_110[selected]->unk_60->unk_30(menu->unk_110[selected], &button_x, &button_y);
    first_enabled = -1;
    last_enabled = -1;
    for (i = 8; i < 11; i++) {
        if ((widget_state = menu->unk_110[i]->widget_state) == 3 || widget_state == 4 || widget_state == 5) {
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
/* localdecomp:end func_L39_00693F70 */
