#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

typedef void (*FnVt_006C7F08)(void *, s32, s32);

/* localdecomp:start func_L39_006C84E8 */
typedef struct CitySelectWidget CitySelectWidget;
typedef struct {
    u8 pad[0x78];
    s32 (*choiceCount)(CitySelectWidget *);
    u8 pad7C[0x8C - 0x7C];
    s32 (*getSelection)(CitySelectWidget *);
    u8 pad90[0x9C - 0x90];
    s32 (*getRowPosition)(CitySelectWidget *, f32 *, f32 *);
    s32 (*getRowSize)(CitySelectWidget *, f32 *, f32 *);
} CitySelectWidgetMethods;
struct CitySelectWidget {
    /* 0x00 */ u8 pad[0x60];
    /* 0x60 */ CitySelectWidgetMethods *methods;
};
typedef struct {
    u8 pad[0x110];
    CitySelectWidget *items[0x60];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 result;
    u8 pad2AC[0x2B8 - 0x2AC];
    s32 cityIds[0x3C];
    s32 mode;
} CitySelectScreen;
__asm__(".extern D_L39_00247914, 16");
extern struct MpMenuManager *mp_menu_manager;
__asm__(".extern D_L39_00249874, 16");
extern f32 mp_city_select_row_width;
void mp_city_select_filter(CitySelectScreen *);
void mp_city_select_refresh(CitySelectScreen *);
s32 mp_menu_input(CitySelectScreen *, s32);
void level_sound_play_now(s32, s32, s32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

/*
 * Refresh the list, draw scroll arrows and return the chosen city id through the screen. Back
 * dismisses without a selection. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_city_select_input(CitySelectScreen *screen, s32 event) {
    f32 x, y, width, height;
    s32 current;
    s32 row;
    s32 choice;
    s32 arrows;
    s32 last;
    s32 cityId;
    CitySelectWidget *list;

    if ((u32)(screen->mode - 2) < 2) {
        mp_city_select_filter(screen);
    } else {
        mp_city_select_refresh(screen);
    }
    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }
    if (event == 7) {
        if (screen->focus == 1) {
            list = screen->items[1];
            choice = list->methods->getSelection(list);
            if (choice >= 0) {
                cityId = screen->cityIds[choice];
                if (screen->mode == 0 || screen->mode == 3 || screen->mode == 2) mp_menu_manager->goto_id = 0x2C;
                else mp_menu_manager->goto_id = 0x2C;
                screen->result = cityId;
                level_sound_play_now(4, 0, 0);
            }
            return 1;
        }
    } else if (event == 5) {
        level_sound_play_now(0x17, 0, 0);
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    } else {
        current = screen->focus;
        if (current == 1) {
            list = screen->items[1];
            list->methods->getRowPosition(list, &x, &y);
            list = screen->items[screen->focus];
            list->methods->getRowSize(list, &width, &height);
            if (x == 0.0f || y == 0.0f) {
                return 0;
            }
            y = y + 0.003f;
            mp_menu_highlight_set(screen, 0, 3, 3, x + 0.0f, y, mp_city_select_row_width, height * 0.65f, 0.04f, 1.0f);
            arrows = 3;
            row = screen->items[screen->focus]->methods->getSelection(screen->items[screen->focus]);
            last = screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1;
            if (row == 0) {
                arrows = 2;
                if (last == 0) {
                    arrows = 0;
                }
            } else if (row == screen->items[screen->focus]->methods->choiceCount(screen->items[screen->focus]) - 1) {
                arrows = 1;
            }
            mp_menu_highlight_move(screen, arrows, 3, 3, x, y);
            goto end;
        }
    }
    mp_menu_highlight_move(screen, 0, 3, 3, 2.0f, 2.0f);
end:
    return 0;
}
/* localdecomp:end func_L39_006C84E8 */
