#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0068EFE0 */
/*
 * mp_ignore_list_screen_input: Handles one menu event for %s and returns 1 when it used it.
 * Each frame it refreshes the ignored names (`mp_ignore_list_refresh`) and the details of the
 * highlighted player (`mp_player_panel_update`). The list (widget 0) is selectable only when it is not
 * empty. The footer text 0xF91 shows with widget 0 highlighted. Cross (7) acts on the
 * highlighted widget: widget 0 opens the player details (screen 27, through `mp_player_details_select`)
 * for the ignored player; widget 1 asks for a name with the keyboard (15 characters), finds
 * that player (`mp_player_lookup_account_by_name`), refuses when the list is full (26 names, text 0x18D3),
 * already holds the player, or no such player exists (text 0x1175 or 0x128F), and otherwise
 * adds the player to the ignore list (`mp_ignore_add`), removing him from the buddies if
 * needed (`mp_buddies_remove`), and shows text 0xF9E or 0xF9F; widget 2 opens screen 30 (RECENT
 * PLAYERS); widget 3 goes back (0x2C). Left, Right, Up and Down move between the list and the
 * three buttons.
 */
typedef struct MpIgnoreInputWidget MpIgnoreInputWidget;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(MpIgnoreInputWidget *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*f30)(MpIgnoreInputWidget *, f32 *, f32 *);
    u8 pad34[0x78 - 0x34];
    s32 (*f78)(MpIgnoreInputWidget *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*f8C)(MpIgnoreInputWidget *);
    u8 pad90[0x98 - 0x90];
    s32 (*f98)(MpIgnoreInputWidget *);
    s32 (*f9C)(MpIgnoreInputWidget *, f32 *, f32 *);
} MpIgnoreInputWidgetVtable;
struct MpIgnoreInputWidget {
    u8 pad0[0x60];
    MpIgnoreInputWidgetVtable *vt;
};
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} MpIgnoreInputPlayer;
typedef struct {
    u8 pad0[4];
    s32 n;
    MpIgnoreInputPlayer **items;
} MpIgnoreInputPlayerArray;
typedef struct {
    u8 valid;
    u8 pad1[3];
    s32 cur;
    u8 pad8[0x28 - 8];
    MpIgnoreInputPlayerArray e[1];
} MpIgnoreInputPlayerList;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} MpIgnoreInputAccount;
typedef struct {
    u8 pad0[0x34];
    MpIgnoreInputPlayerList *f34;
    u8 pad38[0x40 - 0x38];
    MpIgnoreInputPlayerList *ignore_list;
    u8 pad44[0x48 - 0x44];
    void *player_lookup;
} MpIgnoreInputLobbyContext;
typedef struct {
    u8 pad0[0x110];
    MpIgnoreInputWidget *widgets[(0x290 - 0x110) / 4];
    s32 highlighted_widget;
    u8 pad294[0x2A8 - 0x294];
    u8 list_dirty;
    u8 pad2A9[0x2B4 - 0x2A9];
    s32 player_ids[1];
} MpIgnoreInputScreen;
typedef struct {
    u8 pad0[0xD0];
    void *fD0;
    u8 padD4[0x284 - 0xD4];
    s32 requested_screen;
} MpIgnoreInputMenuManager;

extern MpIgnoreInputLobbyContext *mp_lobby_context;
extern MpIgnoreInputMenuManager *mp_menu_manager;
extern u8 mp_ignore_list_empty_string[];
__asm__(".extern D_L39_00247CA0, 4");
extern u8 mp_ignore_list_hint_format[];
extern u8 mp_ignore_list_message_format[];

void mp_ignore_list_refresh(void *);
void mp_player_panel_update(void *);
s32 mp_menu_input(void *, s32);
extern u8 *text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 mp_strcmp(u8 *, u8 *);
void mp_menu_footer_centre_set(void *, u8 *, f32, f32, u32);
s32 level_sound_play_now(s32, s32, s32);
void mp_menu_select_item(void *, s32, s32);
s32 mp_menu_message_box(void *, u8 *, u8 *, s32, s32, f32);
s32 mp_menu_text_input(void *, u8 *, u8 *, s32, s32, s32, s32);
MpIgnoreInputAccount *mp_player_lookup_account_by_name(void *, u8 *);
s32 mp_buddies_remove(void *, s32);
s32 mp_ignore_add(void *, s32);
void mp_player_details_select(void *, s32, s8);
s32 mp_ignore_remove(void *, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Returns the current entry of a player list, or 0 when the list is not valid or has no current
   entry. */
static __inline__ MpIgnoreInputPlayerArray *cur_0068EFE0(MpIgnoreInputPlayerList *list) {
    MpIgnoreInputPlayerArray *entry = 0;
    if (list->valid && list->cur >= 0) {
        entry = &list->e[list->cur];
    }
    return entry;
}

/* Returns 1 if the list's current entry holds the player with the given account id, else 0. */
static __inline__ s8 contains_0068EFE0(MpIgnoreInputPlayerList *list, s32 account_id) {
    s32 found = 0;
    MpIgnoreInputPlayerArray *entry = cur_0068EFE0(list);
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

s32 mp_ignore_list_screen_input(MpIgnoreInputScreen *menu, s32 event) {
    u8 name[0x20];
    u8 message[0x70];
    f32 cursor_x, cursor_y;
    MpIgnoreInputLobbyContext *state = mp_lobby_context;
    void *players = state->player_lookup;
    MpIgnoreInputPlayerList *ignored = state->ignore_list;

    mp_ignore_list_refresh(menu);
    if (menu->widgets[0]->vt->f78(menu->widgets[0]) > 0) {
        menu->widgets[0]->vt->f20(menu->widgets[0], 3, 0);
        mp_player_panel_update(menu);
    } else {
        menu->widgets[0]->vt->f20(menu->widgets[0], 2, 0);
    }
    if (mp_menu_input(menu, event) == 1) {
        return 1;
    }
    if (menu->highlighted_widget == 0) {
        mp_sprintf(name, mp_ignore_list_hint_format, text_get(0xF91));
        mp_menu_footer_centre_set(menu, name, 1.0f, 1.0f, 0x706EC8FF);
    } else {
        mp_menu_footer_centre_set(menu, mp_ignore_list_empty_string, 1.0f, 1.0f, 0x706EC8FF);
    }
    if (menu->highlighted_widget != 0 && menu->widgets[0]->vt->f78(menu->widgets[0]) > 0 && (u32)(event - 3) < 2) {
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
            MpIgnoreInputPlayerArray *entry;
            MpIgnoreInputAccount *result;

            if (menu->list_dirty) {
                return 0;
            }
            entry = cur_0068EFE0(ignored);
            if (entry->n >= 26) {
                MpIgnoreInputMenuManager *menu_stack = mp_menu_manager;
                mp_menu_message_box(menu_stack, text_get(0x18D3), mp_ignore_list_empty_string, 4, 0, 0.6f);
                return 1;
            }
            name[0] = 0;
            mp_menu_text_input(mp_menu_manager, mp_ignore_list_empty_string, name, 0, 0xF, 1, 0);
            if (mp_strcmp(name, mp_ignore_list_empty_string) == 0) {
                break;
            }
            result = mp_player_lookup_account_by_name(players, name);
            if (result != 0) {
                if (result->f18 >= 0) {
                    if (contains_0068EFE0(ignored, result->f18)) {
                        return 1;
                    }
                    {
                        MpIgnoreInputPlayerList *buddy_list = mp_lobby_context->f34;
                        s32 account_id = result->f18;
                        if (contains_0068EFE0(buddy_list, account_id)) {
                            mp_buddies_remove(buddy_list, account_id);
                        }
                    }
                    if (mp_ignore_add(ignored, result->f18)) {
                        menu->list_dirty = 1;
                        mp_sprintf(message, mp_ignore_list_message_format, text_get(0xF9E));
                    } else {
                        mp_sprintf(message, mp_ignore_list_message_format, text_get(0xF9F));
                    }
                    mp_menu_message_box(mp_menu_manager, message, mp_ignore_list_empty_string, 4, 0, 0.6f);
                } else {
                    MpIgnoreInputMenuManager *menu_stack = mp_menu_manager;
                    mp_menu_message_box(menu_stack, text_get(0x128F), mp_ignore_list_empty_string, 4, 0, 0.6f);
                }
            } else {
                mp_sprintf(message, text_get(0x1175), name);
                mp_menu_message_box(mp_menu_manager, message, mp_ignore_list_empty_string, 4, 0, 0.6f);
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
            mp_menu_manager->requested_screen = 0x2C;
            return 1;
        }
    }
    /* Square on the list removes the highlighted player from the ignore list after a
       confirmation box. */
    if (event == 8 && menu->highlighted_widget == 0) {
        s32 selected_row = menu->widgets[0]->vt->f8C(menu->widgets[0]);
        s32 highlighted_id;
        u8 *format;
        s32 result;

        if (selected_row == -1) {
            return 1;
        }
        highlighted_id = menu->player_ids[selected_row];
        if (highlighted_id < 0) {
            return 1;
        }
        format = text_get(0x1035);
        mp_sprintf(name, format, menu->widgets[0]->vt->f98(menu->widgets[0]));
        {
            MpIgnoreInputMenuManager *menu_stack = mp_menu_manager;
            result = mp_menu_message_box(menu_stack, name, text_get(0x1031), 3, 0, 0.6f);
        }
        if (result == 1) {
            mp_ignore_remove(mp_lobby_context->ignore_list, highlighted_id);
            menu->list_dirty = result;
        }
        return 1;
    }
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
/* localdecomp:end func_L39_0068EFE0 */
