#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"


/* localdecomp:start func_L39_006A1FF8 */
__asm__(".extern D_L39_0024D760, 16");
extern void mp_menu_slot_pop();
extern void mp_menu_close(void *p);
extern struct MpLobbyContext *mp_lobby_context;

/* Clear the game list flag before popping the GUI slot and closing the screen. */
void mp_find_game_close(void *screen) {
    ((s8 *)mp_lobby_context->browser)[0x10] = 0;
    mp_menu_slot_pop();
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006A1FF8 */

/* localdecomp:start func_L39_006A2038 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(FindGameWidget *, s32, s32);
    u8 pad20[0xB4 - 0x20];
    void (*clearText)(FindGameWidget *);
    void (*setEditText)(FindGameWidget *, s32);
} FindGameWidgetMethods;
struct FindGameWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ FindGameWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    FindGameWidget *items[13];
    u8 pad144[0x2B4 - 0x144];
    s32 skill;
} FindGameScreen;
extern s32 text_get(s32);

/* Light the first zero to four markers according to the selected skill threshold. */
void mp_find_game_show_skill(FindGameScreen *screen) {
    s32 i;
    if (screen->skill > 0) {
        screen->items[3]->methods->clearText(screen->items[3]);
    } else {
        screen->items[3]->methods->setEditText(screen->items[3], text_get(0xFBF));
    }
    for (i = 0; i < 4; i++) {
        if (screen->skill < i + 1) {
            FindGameWidget *widget = screen->items[i + 9];
            widget->methods->setState(widget, 0, 0);
        } else {
            FindGameWidget *widget = screen->items[i + 9];
            widget->methods->setState(widget, 1, 0);
        }
    }
}
/* localdecomp:end func_L39_006A2038 */

/* localdecomp:start func_L39_006A2138 */
void mp_game_settings_set_filter(void *, s32, s32, s32);
/* Switch between the three saved filters and seed field 13 with the city or clan id. */
void mp_find_game_select_filters(struct MpFindGameSelectFiltersScreen *screen, long preset, s32 location) {
    void *filters;
    if (preset == 0) {
        filters = screen->unk_10C4;
        screen->unk_1640 = filters;
        screen->unk_2AC = location;
        mp_game_settings_set_filter(filters, 0xD, 2, location);
    } else if (preset == 1) {
        filters = screen->unk_1298;
        screen->unk_1640 = filters;
        screen->unk_2AC = location;
        mp_game_settings_set_filter(filters, 0xD, 2, location);
    } else if (preset == 2) {
        filters = screen->unk_146C;
        screen->unk_1640 = filters;
        screen->unk_2AC = location;
        mp_game_settings_set_filter(filters, 0xD, 2, location);
    }
}
/* localdecomp:end func_L39_006A2138 */
