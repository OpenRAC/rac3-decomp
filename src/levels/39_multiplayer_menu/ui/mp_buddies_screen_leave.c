#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00690DB8 */
/*
 * mp_buddies_screen_leave: Closes the BUDDIES screen (screen 4, vtable `mp_buddies_screen_vtable`) (vtable
 * +0xF0): pops the menu slot (`mp_menu_slot_pop`) and closes the menu (`mp_menu_close`).
 */
extern void mp_menu_close(void *);
extern void mp_buddies_screen_leave(void *);

extern s32 mp_menu_slot_pop();
void mp_buddies_screen_leave(void *menu) {
    mp_menu_slot_pop(menu);
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00690DB8 */

/* localdecomp:start func_L39_00690DE8 */
/*
 * mp_buddies_screen_input: Handles one menu event for the BUDDIES screen (screen 4, vtable
 * `mp_buddies_screen_vtable`) and returns 1 when used. It refreshes the buddy names (`mp_buddies_refresh`) and
 * the details of the highlighted buddy (`mp_buddies_panel_update`) each frame, with the same widgets as
 * the IGNORE LIST screen: the list, an add-by-name button, a recent-players button and a back
 * button. Cross (7) on the list opens the player details (screen 27), on the add button asks
 * for a name with the keyboard and adds the player as a buddy (texts 0xF98 and 0xF99, errors
 * 0x1175 and 0x128F), the recent players button opens screen 30 and the back button goes back.
 */
typedef struct MpBuddiesInputWidget MpBuddiesInputWidget;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(MpBuddiesInputWidget *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*f30)(MpBuddiesInputWidget *, f32 *, f32 *);
    u8 pad34[0x78 - 0x34];
    s32 (*f78)(MpBuddiesInputWidget *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*f8C)(MpBuddiesInputWidget *);
    u8 pad90[0x98 - 0x90];
    s32 (*f98)(MpBuddiesInputWidget *);
    s32 (*f9C)(MpBuddiesInputWidget *, f32 *, f32 *);
} MpBuddiesInputWidgetVtable;
struct MpBuddiesInputWidget {
    u8 pad0[0x60];
    MpBuddiesInputWidgetVtable *vt;
};
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} MpBuddiesInputPlayer;
typedef struct {
    u8 pad0[4];
    s32 n;
    MpBuddiesInputPlayer **items;
} MpBuddiesInputPlayerArray;
typedef struct {
    u8 valid;
    u8 pad1[3];
    s32 cur;
    u8 pad8[0x28 - 8];
    MpBuddiesInputPlayerArray e[1];
} MpBuddiesInputPlayerList;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} MpBuddiesInputAccount;
typedef struct {
    u8 pad0[0x34];
    MpBuddiesInputPlayerList *f34;
    u8 pad38[0x40 - 0x38];
    MpBuddiesInputPlayerList *f40;
    u8 pad44[0x48 - 0x44];
    void *player_lookup;
} MpBuddiesInputLobbyContext;
typedef struct {
    u8 pad0[0x110];
    MpBuddiesInputWidget *widgets[(0x290 - 0x110) / 4];
    s32 highlighted_widget;
    u8 pad294[0x2A8 - 0x294];
    u8 list_dirty;
    u8 pad2A9[0x2B4 - 0x2A9];
    s32 player_ids[1];
} MpBuddiesInputScreen;
typedef struct {
    u8 pad0[0xD0];
    void *fD0;
    u8 padD4[0x284 - 0xD4];
    s32 requested_screen;
} MpBuddiesInputMenuManager;

extern MpBuddiesInputLobbyContext *mp_lobby_context;
extern MpBuddiesInputMenuManager *mp_menu_manager;
extern u8 mp_buddies_empty_string[];
__asm__(".extern D_L39_00247D38, 4");
extern u8 mp_buddies_hint_format[];
extern u8 mp_buddies_message_format[];

void mp_buddies_refresh(void *);
void mp_buddies_panel_update(void *);
s32 mp_menu_input(void *, s32);
extern u8 *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_strcmp(u8 *, u8 *);
void mp_menu_footer_centre_set(void *, u8 *, f32, f32, u32);
s32 level_sound_play_now(s32, s32, s32);
void mp_menu_select_item(void *, s32, s32);
s32 mp_menu_message_box(void *, u8 *, u8 *, s32, s32, f32);
s32 mp_menu_text_input(void *, u8 *, u8 *, s32, s32, s32, s32);
MpBuddiesInputAccount *mp_player_lookup_account_by_name(void *, u8 *);
s32 mp_buddies_remove(void *, s32);
s32 mp_buddies_add(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);
void mp_player_details_select(void *, s32, s8);
s32 mp_ignore_remove(void *, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Returns the current entry of a player list, or 0 when the list is not valid or has no current
   entry. */
static __inline__ MpBuddiesInputPlayerArray *cur_00690DE8(MpBuddiesInputPlayerList *list) {
    MpBuddiesInputPlayerArray *entry = 0;
    if (list->valid && list->cur >= 0) {
        entry = &list->e[list->cur];
    }
    return entry;
}

/* Returns 1 if the list's current entry holds the player with the given account id, else 0. */
static __inline__ s8 contains_00690DE8(MpBuddiesInputPlayerList *list, s32 account_id) {
    s32 found = 0;
    MpBuddiesInputPlayerArray *entry = cur_00690DE8(list);
    s32 i;
    if (entry != 0) {
        for (i = 0; i < entry->n; i++) {
            if (entry->items[i]->f1C == account_id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

s32 mp_buddies_screen_input(MpBuddiesInputScreen *menu, s32 event) {
    u8 name[0x20];
    u8 message[0x70];
    f32 cursor_x, cursor_y;

    mp_buddies_refresh(menu);
    if (menu->widgets[0]->vt->f78(menu->widgets[0]) > 0) {
        menu->widgets[0]->vt->f20(menu->widgets[0], 3, 0);
        mp_buddies_panel_update(menu);
    } else {
        menu->widgets[0]->vt->f20(menu->widgets[0], 2, 0);
    }
    if (mp_menu_input(menu, event) == 1) {
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        mp_sprintf(name, mp_buddies_hint_format, text_get(0xF8F));
        mp_menu_footer_centre_set(menu, name, 1.0f, 1.0f, 0x706EC8FF);
    } else {
        mp_menu_footer_centre_set(menu, mp_buddies_empty_string, 1.0f, 1.0f, 0x706EC8FF);
    }
    if (menu->highlighted_widget != 0 && menu->widgets[0]->vt->f78(menu->widgets[0]) > 0 && (u32)(event - 3) < 2) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(menu, 0, 0);
        return 1;
    }
    if (event == 1 && menu->highlighted_widget == 1) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(menu, 3, 0);
        return 1;
    }
    if ((event == 2 && menu->highlighted_widget == 3) || (menu->highlighted_widget == 0 && (u32)(event - 3) < 2)) {
        level_sound_play_now(3, 0, 0);
        mp_menu_select_item(menu, 1, 0);
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        if (event == 1) {
            if (menu->widgets[0]->vt->f8C(menu->widgets[0]) == 0) {
                return 1;
            }
        }
        if (event == 2) {
            s32 selected_row = menu->widgets[menu->highlighted_widget]->vt->f8C(menu->widgets[menu->highlighted_widget]);
            if (selected_row == menu->widgets[menu->highlighted_widget]->vt->f78(menu->widgets[menu->highlighted_widget]) - 1) {
                return 1;
            }
        }
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        switch (menu->highlighted_widget) {
        case 2:
            mp_menu_manager->requested_screen = 0x1E;
            return 1;
        case 1: {
            MpBuddiesInputLobbyContext *mp_state;
            MpBuddiesInputPlayerList *buddy_list;
            MpBuddiesInputAccount *account;

            name[0] = 0;
            mp_menu_text_input(mp_menu_manager, mp_buddies_empty_string, name, 0, 0xF, 1, 0);
            if (mp_strcmp(name, mp_buddies_empty_string) == 0) {
                break;
            }
            mp_state = mp_lobby_context;
            buddy_list = mp_state->f34;
            account = mp_player_lookup_account_by_name(mp_state->player_lookup, name);
            if (account != 0) {
                if (account->f18 >= 0) {
                    if (contains_00690DE8(buddy_list, account->f18)) {
                        return 1;
                    }
                    {
                        MpBuddiesInputPlayerList *ignore_list = mp_lobby_context->f40;
                        s32 account_id = account->f18;
                        if (contains_00690DE8(ignore_list, account_id)) {
                            mp_ignore_remove(ignore_list, account_id);
                        }
                    }
                    if (mp_buddies_add(buddy_list, account->f18)) {
                        menu->list_dirty = 1;
                        mp_sprintf(message, mp_buddies_message_format, text_get(0xF98));
                    } else {
                        mp_sprintf(message, mp_buddies_message_format, text_get(0xF99));
                    }
                    mp_menu_message_box(mp_menu_manager, message, mp_buddies_empty_string, 4, 0, 0.6f);
                } else {
                    MpBuddiesInputMenuManager *menu_stack = mp_menu_manager;
                    mp_menu_message_box(menu_stack, text_get(0x128F), mp_buddies_empty_string, 4, 0, 0.6f);
                }
            } else {
                mp_sprintf(message, text_get(0x1175), name);
                mp_menu_message_box(mp_menu_manager, message, mp_buddies_empty_string, 4, 0, 0.6f);
            }
            return 1;
        }
        case 0: {
            s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
            if (selected_row != -1) {
                mp_player_details_select(mp_menu_manager->fD0, menu->player_ids[selected_row], 1);
                mp_menu_manager->requested_screen = 0x1B;
                return 1;
            }
            break;
        }
        case 3:
            /* The fourth button opens screen 3, the IGNORE LIST. */
            mp_menu_manager->requested_screen = 3;
            return 1;
        }
    }
    /* Square on the list removes the highlighted buddy after a confirmation box. */
    if (event == 8 && menu->highlighted_widget == 0) {
        s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
        s32 highlighted_id;
        u8 *format;
        s32 account;

        if (selected_row == -1) {
            return 1;
        }
        highlighted_id = menu->player_ids[selected_row];
        if (highlighted_id < 0) {
            return 1;
        }
        format = text_get(0x1034);
        mp_sprintf(name, format, menu->widgets[0]->vt->f98(menu->widgets[0]));
        {
            MpBuddiesInputMenuManager *menu_stack = mp_menu_manager;
            account = mp_menu_message_box(menu_stack, name, text_get(0x1031), 3, 0, 0.6f);
        }
        if (account == 1) {
            mp_buddies_remove(mp_lobby_context->f34, highlighted_id);
            menu->list_dirty = account;
        }
        return 1;
    }
    mp_menu_highlight_move(menu, 0, 3, 3, 2.0f, 2.0f);
    if (menu->highlighted_widget == 0) {
        if (menu->widgets[0]->vt->f9C(menu->widgets[0], &cursor_x, &cursor_y)) {
            mp_menu_highlight_set(menu, 0, 3, 3, cursor_x + 0.175f, cursor_y, 0.35f, 0.035f, 0.027f, 0.25f);
        }
        return 0;
    }
    menu->widgets[menu->highlighted_widget]->vt->f30(menu->widgets[menu->highlighted_widget], &cursor_x, &cursor_y);
    mp_menu_highlight_set(menu, 0, 3, 3, cursor_x, cursor_y, 0.43f, 0.032f, 0.027f, 0.25f);
    return 0;
}
/* localdecomp:end func_L39_00690DE8 */
