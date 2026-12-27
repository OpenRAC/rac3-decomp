#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_private_message_box.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xF4];
    /* 0xF4 */ u8 *city_select_screen;
} O_A;

/* localdecomp:start func_L39_006876A0 */
extern void mp_private_message_set_title(void *, s32);
extern void mp_private_message_set_text(void *, s32);
extern void mp_private_message_set_buttons(void *, s32);
extern void mp_menu_run_overlay(void *, s32);
extern s32 mp_private_message_buffer(s32);
extern s32 mp_private_message_result(void *);
extern void mp_strcpy(void *, s32);

/*
 * Opens a private message and returns the button that closed it. Opens screen 28 (PRIVATE MESSAGE,
 * object) as a question or message box: a1 is the title text, a2 the message and a3 the button
 * mask (for example 0x18 for two buttons, 5 for OK). After it closes it copies the screen's reply
 * text into a4 when a4 is not 0 and returns the button the player pressed (8 and 4 are the
 * confirming ones in the callers).
 */
s32 mp_menu_private_message_box(struct MpMenuManager *manager, s32 title, void *message, void *buttons, void *reply) {
    void *screen;

    screen = manager->screens[28];
    if (screen != 0) {
        mp_private_message_set_title(screen, title);
        mp_private_message_set_text(screen, (s32)message);
        mp_private_message_set_buttons(screen, (s32)buttons);
        mp_menu_run_overlay(manager, 0x1C);
        if (reply != 0) {
            mp_strcpy(reply, mp_private_message_buffer((s32)screen));
        }
        return mp_private_message_result(screen);
    }
    return 0;
}
/* localdecomp:end func_L39_006876A0 */

/* localdecomp:start func_L39_00687750 */
void mp_menu_run_overlay(void *, s32);
void mp_weapons_load(s32);
void mp_weapons_store(s32, s32);

/*
 * Opens the choice of weapons and writes the chosen ones to `enabled_weapons`. Opens screen 40 (a
 * popup with no title of its own, object), sets it up and runs it with the value arg1
 * (`mp_weapons_store`).
 */
void mp_menu_run_popup_40(struct MpMenuManager *manager, s32 enabled_weapons) {
    s32 screen;

    screen = *(s32 *)&manager->screens[40];
    if (screen != 0) {
        /* Screen 40 is the weapon picker. enabled_weapons reaches this call in the second
           argument register. */
        mp_weapons_load(screen);
        mp_menu_run_overlay(manager, 0x28);
        mp_weapons_store(screen, enabled_weapons);
    }
}
/* localdecomp:end func_L39_00687750 */

/* localdecomp:start func_L39_006877B0 */
extern void mp_city_select_set_mode(void *a);
extern void mp_menu_run_overlay(void *a, s32 b);
/*
 * Opens the choice of the city and returns the chosen one, or 0. Opens screen 36 (City Select, the
 * object the manager keeps in its first field), runs it and returns the city the player picked.
 */
s32 mp_menu_run_city_select(O_A *manager) {
    struct MpCitySelectSetModeScreen *screen = manager->city_select_screen;
    s32 city = 0;
    if (screen != 0) {
        mp_city_select_set_mode(screen);
        mp_menu_run_overlay(manager, 0x24);
        city = screen->city;
    }
    return city;
}
/* localdecomp:end func_L39_006877B0 */

/* localdecomp:start func_L39_00687800 */
void mp_menu_run_overlay(void *, s32);
void mp_titled_list_set_title(void *);
void mp_titled_list_set_items(void *, s32, s32);

/*
 * Opens a list with a title and returns the chosen entry. Opens screen 37, the titled list
 * (object): arg2 is the table of texts and arg3 how many (at most 256; a count of 0 or less
 * returns -1 at once) and arg4 the starting cursor.
 */
s32 mp_menu_titled_list(struct MpMenuManager *manager, s32 title, s32 texts, s32 count, s32 cursor) {
    struct MpMenuTitledListScreen *screen = manager->screens[37];
    if (count > 0) {
        if (screen != 0) {
            do {
                /* The title reaches this call in the second argument register. */
                mp_titled_list_set_title(screen);
                mp_titled_list_set_items(screen, texts, count);
            } while (0);
            do {
                screen->unk_6B0 = cursor;
            } while (0);
            mp_menu_run_overlay(manager, 0x25);
            if (screen->unk_6B4 == 0) {
                return screen->unk_6B0;
            }
        }
    }
    return -1;
}
/* localdecomp:end func_L39_00687800 */

/* localdecomp:start func_L39_006878A0 */
void mp_menu_run_overlay(void *, s32);
void mp_two_choice_configure(void *);

/*
 * Opens a question with two answers and returns the chosen one, or -1. Opens screen 41, a popup of
 * two choices (object, whose texts are set before by `mp_two_choice_configure`), runs it and
 * returns the choice, or -1 when the screen does not exist. The host's player menu in the staging
 * room uses it.
 */
s32 mp_menu_two_choice_popup(struct MpMenuManager *manager) {
    s32 choice;
    struct MpScreen2 *screen;

    screen = manager->screens[41];
    choice = -1;
    if (screen != 0) {
        mp_two_choice_configure(screen);
        mp_menu_run_overlay(manager, 0x29);
        choice = screen->choice;
    }
    return choice;
}
/* localdecomp:end func_L39_006878A0 */

/* localdecomp:start func_L39_006878F0 */
extern void mp_team_skin_configure(void *);
extern void mp_team_skin_set_position(void *, f32, f32);

/*
 * Opens the choice of team and skin at a place on the screen. Returns 1 if it was opened. Returns
 * 1, or 0 when the screen does not exist.
 */
s32 mp_menu_run_team_skin_picker(struct MpMenuManager *manager, f32 x, f32 y) {
    struct MpTeamSkinScreen *screen = manager->screens[34];
    if (screen != 0) {
        mp_team_skin_configure(screen);
        mp_team_skin_set_position(screen, x, y);
        mp_menu_run_overlay(manager, 0x22);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006878F0 */

/* localdecomp:start func_L39_00687968 */
extern u8 mp_menu_manager_vtable[];
void mp_widget_default_init(void *);

/* Initializes the menu manager without a screen or a request. */
struct MpMenuManagerRecord *mp_menu_manager_init(void *self) {
    struct MpMenuManagerRecord *manager;
    u8 *id_slot;
    s32 i;
    s32 no_screen;
    s32 no_request;

    manager = self;
    mp_widget_default_init(self);
    manager->unk_60 = mp_menu_manager_vtable;
    no_screen = -1;
    no_request = 0x2D;
    manager->no_screen_270 = no_screen;
    manager->no_request_284 = no_request;
    manager->no_request_288 = no_request;
    manager->no_screen_274 = no_screen;
    manager->no_request_28C = no_request;
    id_slot = &manager->unk_64[348];
    i = 0x2A;
    do {
        *(s32 *)(id_slot - 0x15C) = 0;
        i--;
        *(s32 *)(id_slot - 0xB0) = 0;
        *(s32 *)id_slot = 0x2D;
        id_slot += 4;
    } while (i >= 0);
    return manager;
}
/* localdecomp:end func_L39_00687968 */
