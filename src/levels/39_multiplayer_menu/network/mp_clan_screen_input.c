#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_screen_input.h"

/* declared by functions of L39_006928D0.c, which this file was cut from */
typedef struct {
    s32 f0;
    char pad[0x30];
    u8 f34;
} S_006928D0_inner;
typedef struct {
    char pad[0x38];
    S_006928D0_inner *f38;
} S_006928D0_outer;
typedef struct {
    char pad[0x284];
    s32 f284;
} S_006928D0_slot;
extern S_006928D0_outer *mp_lobby_context;
extern S_006928D0_slot *mp_menu_manager_sda;

/* localdecomp:start func_L39_00693F70 */
/*
 * mp_clan_screen_input: Handles one menu event for the CLAN MEMBERS and CLAN STATS screen
 * (screen 6, vtable `mp_clan_screen_vtable`) (msg is the event code) and returns 1 when used. Cross (7)
 * on a member opens the player details (screen 27), the clan buttons open the city lobby (0x1F,
 * 0x20) or the leave and kick questions (text 0x1395 with a Yes and No box) and call the clan
 * operations (`mp_clan_remove_member`, `mp_channel_join_challenge`, `mp_channel_join_clan`, `mp_clan_get_opponent`). The
 * lists are refreshed through `mp_clan_screen_check_state`, `mp_clan_screen_update_member_details`, `mp_clan_screen_move_highlight`,
 * `mp_clan_screen_update_message` and `mp_clan_screen_update_member_list`.
 */
__asm__(".extern D_L39_0024D760, 16");
typedef struct S_00693F70_obj S_00693F70_obj;

typedef struct S_00693F70_vt {
    char pad0[0x1C];
    void (*f1C)(S_00693F70_obj *, s32, s32);
    char pad20[0x10];
    void (*f30)(S_00693F70_obj *, f32 *, f32 *);
    char pad34[0x58];
    s32 (*f8C)(S_00693F70_obj *);
    char pad90[0xC];
    s32 (*f9C)(S_00693F70_obj *, f32 *, f32 *);
} S_00693F70_vt;

struct S_00693F70_obj {
    s32 f0;
    s32 f4;
    char pad8[0x58];
    S_00693F70_vt *f60;
};

typedef struct S_00693F70_self {
    char pad0[0x110];
    S_00693F70_obj *f110[9];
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
    s32 *f30;
    char pad34[4];
    S_00693F70_mgr *f38;
} S_00693F70_glob;

typedef struct S_00693F70_state {
    char pad0[0x284];
    s32 f284;
    s32 f288;
} S_00693F70_state;

typedef struct S_00693F70_sda204 {
    char pad0[0xD0];
    void *fD0;
    char padD4[0xC];
    void *fE0;
    void *fE4;
} S_00693F70_sda204;

typedef struct MpClanInputNetworkServices {
    char pad0[0x4C];
    void *f4C;
} MpClanInputNetworkServices;

extern S_00693F70_state *mp_menu_manager;
extern MpClanInputNetworkServices *mp_lobby_context_sda;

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
extern s32 mp_menu_message_box(S_00693F70_state *, s32, s32, s32, s32, f32);
extern s32 mp_clan_remove_member(S_00693F70_mgr *, s32);
extern s32 mp_clan_refresh(S_00693F70_mgr *, s32);
extern void mp_menu_highlight_set(S_00693F70_self *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

s32 mp_clan_screen_input(S_00693F70_self *menu, s32 event)
{
    s32 clan_world_id;
    s32 opponent_clan_id, opponent_leader_id, challenge_world_id, d;
    f32 list_x, list_y, button_x, button_y;
    S_00693F70_mgr *clan = ((S_00693F70_glob *)mp_lobby_context)->f38;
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
    if (event == 7) {
        switch (selected) {
        case 1:
            if (menu->member_id >= 0) {
                mp_player_details_select(((S_00693F70_sda204 *)mp_menu_manager_sda)->fD0, menu->member_id, 1);
                mp_menu_manager->f284 = 0x1B;
            }
            return 1;
        case 8:
            if (clan->clan_id != -1) {
                if (mp_channel_join_clan(mp_lobby_context_sda->f4C, clan->clan_id, &clan_world_id)) {
                    mp_city_set_channel(((S_00693F70_sda204 *)mp_menu_manager_sda)->fE4, clan_world_id);
                    mp_menu_manager->f284 = 0x20;
                }
            }
            return 1;
        case 9:
            if (mp_clan_get_opponent(clan, &opponent_clan_id, &opponent_leader_id)) {
                if (mp_channel_join_challenge(mp_lobby_context_sda->f4C, opponent_clan_id, clan->clan_id, &challenge_world_id)) {
                    mp_city_set_channel(((S_00693F70_sda204 *)mp_menu_manager_sda)->fE0, challenge_world_id);
                    mp_menu_manager->f284 = 0x1F;
                }
            } else {
                menu->f110[9]->f60->f1C(menu->f110[9], 2, 0);
                mp_menu_select_item(menu, 8, 0);
            }
            return 1;
        case 10: {
            S_00693F70_state *g = mp_menu_manager;
            s32 t0 = text_get(0x1395);
            s32 t1 = text_get(0x1031);

            if (mp_menu_message_box(g, t0, t1, 3, 0, 0.6f) == 1) {
                mp_clan_remove_member(((S_00693F70_glob *)mp_lobby_context)->f38,
                                  *((S_00693F70_glob *)mp_lobby_context)->f30);
                mp_clan_refresh(((S_00693F70_glob *)mp_lobby_context)->f38, 0);
                mp_menu_manager->f288 = 8;
            }
            return 1;
        }
        }
    }
    if (selected == 1) {
        S_00693F70_obj **p = menu->f110;

        menu->f110[1]->f60->f9C(menu->f110[1], &list_x, &list_y);
        p += menu->focus;
        row = (*p)->f60->f8C(*p);
        arrow_flags = 0;
        if (row > 0) {
            arrow_flags = selected;
        }
        if (row < menu->member_count - 1) {
            arrow_flags |= 2;
        }
        mp_menu_highlight_set(menu, arrow_flags, 3, 3, 0.274f, list_y + -0.001f, 0.325000018f, 0.032f, 0.04f, 1.0f);
    } else {
        menu->f110[selected]->f60->f30(menu->f110[selected], &button_x, &button_y);
    first_enabled = -1;
    last_enabled = -1;
    for (i = 8; i < 11; i++) {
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
/* localdecomp:end func_L39_00693F70 */
