#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { char pad[0x70]; char *f70; } T;

/* localdecomp:start func_L39_006A1798 */
typedef struct FindGameWidget FindGameWidget;
typedef struct {
    u8 pad0[0x1C];
    s32 (*setState)(FindGameWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    s32 (*setFont)(FindGameWidget *, s32);
    s32 (*setTextOffset)(FindGameWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    s32 (*setFlags)(FindGameWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    s32 (*setFit)(FindGameWidget *, s32);
    u8 pad58[0x5C - 0x58];
    s32 (*setWidth)(FindGameWidget *, f32);
    u8 pad60[0x6C - 0x60];
    s32 (*setChoices)(FindGameWidget *, s32, void *);
    u8 pad70[0x84 - 0x70];
    s32 (*setListMode)(FindGameWidget *, s32);
    s32 (*setSelection)(FindGameWidget *, s32);
    u8 pad8C[0x90 - 0x8C];
    s32 (*setRowHeight)(FindGameWidget *, f32);
    s32 (*setScale)(FindGameWidget *, f32);
    u8 pad98[0xE4 - 0x98];
    s32 (*setListWidth)(FindGameWidget *, f32);
} FindGameWidgetMethods;
struct FindGameWidget {
    u8 pad[0x60];
    FindGameWidgetMethods *methods;
    u8 pad64[0xB4 - 0x64];
    s32 textId;
};
typedef struct {
    u8 pad0[0x80];
    u8 hasCapacity;
    u8 pad81[0x88 - 0x81];
    s32 capacity;
    u8 pad8C[0x104 - 0x8C];
    u8 hasRules;
    u8 pad105[0x10C - 0x105];
    s32 ruleSet;
    u8 pad110[0x134 - 0x110];
    u8 hasMap;
    u8 pad135[0x13C - 0x135];
    s32 map;
    u8 hasMode;
    u8 pad141[0x148 - 0x141];
    s32 mode;
} FindGameHasCapacityData;
typedef struct {
    u8 pad0[0x110];
    FindGameWidget *items[13];
    u8 pad144[0x2A8 - 0x144];
    u8 initialized;
    u8 pad2A9[3];
    s32 location;
    s32 cityId;
    u8 pad2B4[4];
    u8 refresh;
    u8 firstPass;
    u8 secondPass;
    u8 pad2BB[0x10C4 - 0x2BB];
    u8 defaultFilters[0x1298 - 0x10C4];
    u8 cityFilters[0x146C - 0x1298];
    u8 clanFilters[0x1640 - 0x146C];
    FindGameHasCapacityData *filters;
} FindGameScreen;

extern void mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_status_line_hide(void *);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern void mp_menu_row_text_set(void *, s32, u32, f32, f32, f32, f32);
extern void mp_find_game_show_skill(void *);
extern void mp_menu_enter(void *);
extern void mp_menu_select_item(void *, s32, s32);
extern void mp_game_settings_set_filter(void *, s32, s32, s32);
extern void text_to_utf8_n(void *, void *, s32);
extern s32 mp_strlen(char *);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void *mp_find_game_city_name(s32, s32);
extern s32 mp_game_settings_apply_filters(void *);
extern void mp_game_settings_clear_filter(void *, s32);
__asm__(".extern D_001E1A68_sda, 8");
extern u8 D_001E1A68_sda[] __attribute__((section(".sdata")));
typedef struct { u8 pad[0xB7]; u8 language; } FindGameLanguageData;
extern FindGameLanguageData mp_player_settings;
__asm__(".extern D_L39_0024D760, 16");
extern T *mp_lobby_context;

/* mp_find_game_open: (screen) Screen 15 (Find Game). Restore the active filters, disable the
 * waiting row and schedule the first list request. */
void mp_find_game_open(FindGameScreen *screen) {
    void *labels[2];
    void *waitingText;
    FindGameWidget *skillItem;
    FindGameHasCapacityData *filters;
    s32 ruleIndex;
    s32 mapIndex;
    s32 capacityIndex;
    s32 modeIndex;
    s32 i;

    mp_menu_slot_push(0x300000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xF65));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_status_line_hide(screen);
    mp_menu_scroll_arrow_set(screen, 0, 0.3f, 0.458f, 0.42f, 0.63f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 5, 0x332299DE, 0.3f, 0.2546667f, 0.10166669f, 0.39f);
    mp_menu_scroll_arrow_set(screen, 1, 0.3f, 0.82f, 0.42f, 0.075f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.715f, 0.5f, 0.39f, 0.712f, 0x332299DE);
    mp_menu_row_bars_set(screen, 3, 0xB, 0x332299DE, 0.715f, 0.26f, 0.05f, 0.36f);
    mp_menu_row_text_set(screen, 0, 0x331465B7, 0.715f, 0.21f, 0.63f, 0.36f);
    screen->items[7]->methods->setState(screen->items[7], 1, 0);
    screen->items[9]->methods->setState(screen->items[9], 1, 0);
    screen->items[10]->methods->setState(screen->items[10], 1, 0);
    screen->items[11]->methods->setState(screen->items[11], 1, 0);
    screen->items[12]->methods->setState(screen->items[12], 1, 0);
    mp_find_game_show_skill(screen);
    mp_menu_enter(screen);
    mp_menu_select_item(screen, 6, 0);
    screen->initialized = 0;
    mp_game_settings_set_filter(screen->defaultFilters, 0xC, 2, 0);
    mp_game_settings_set_filter(screen->defaultFilters, 0xD, 2, screen->location);
    mp_game_settings_set_filter(screen->defaultFilters, 3, 0, 8);
    mp_game_settings_set_filter(screen->cityFilters, 0xC, 2, 0);
    mp_game_settings_set_filter(screen->cityFilters, 0xD, 2, screen->location);
    mp_game_settings_set_filter(screen->cityFilters, 3, 0, 8);
    mp_game_settings_set_filter(screen->clanFilters, 0xC, 2, 1);
    mp_game_settings_set_filter(screen->clanFilters, 0xD, 2, screen->location);
    mp_game_settings_set_filter(screen->clanFilters, 3, 0, 8);
    screen->initialized = 1;
    labels[0] = (void *)text_get(0x1008);
    waitingText = (void *)text_get(0x1008);
    text_to_utf8_n(D_001E1A68_sda, waitingText, mp_strlen((char *)text_get(0x1008)));
    labels[0] = D_001E1A68_sda;
    screen->items[8]->methods->setChoices(screen->items[8], 1, labels);
    screen->items[8]->methods->setListWidth(screen->items[8], 0.35f);
    screen->items[8]->methods->setScale(screen->items[8], 0.8f);
    screen->items[8]->methods->setRowHeight(screen->items[8], 0.05f);
    screen->items[8]->methods->setState(screen->items[8], 2, 0);
    screen->items[3]->methods->setFit(screen->items[3], 1);
    screen->items[3]->methods->setWidth(screen->items[3], 0.39f);
    skillItem = screen->items[3];
    gui_text_set_shrink_to_fit(skillItem->textId, 1);
    gui_text_set_fit(skillItem->textId, 0.24f, 0.0f);
    for (i = 0; i < 9; i++) {
        screen->items[i]->methods->setFlags(screen->items[i], 0x40, 1);
    }
    mp_lobby_context->f70[0x10] = 0;
    filters = screen->filters;
    ruleIndex = 0;
    if (filters == (FindGameHasCapacityData *)screen->defaultFilters || filters == (FindGameHasCapacityData *)screen->cityFilters) {
        mp_game_settings_set_filter(filters, 0xC, 2, 0);
        filters = screen->filters;
    }
    if (filters->hasRules) {
        ruleIndex = filters->ruleSet;
    }
    screen->items[0]->methods->setSelection(screen->items[0], ruleIndex);
    screen->cityId = 0;
    labels[1] = mp_find_game_city_name((s32)screen, 0);
    screen->items[5]->methods->setChoices(screen->items[5], 1, &labels[1]);
    filters = screen->filters;
    capacityIndex = 0;
    if (filters->hasCapacity) {
        capacityIndex = filters->capacity - 1;
    }
    screen->items[4]->methods->setSelection(screen->items[4], capacityIndex);
    filters = screen->filters;
    modeIndex = 0;
    if (filters->hasMode) {
        modeIndex = filters->mode + 1;
    }
    screen->items[2]->methods->setSelection(screen->items[2], modeIndex);
    mapIndex = 0;
    filters = screen->filters;
    if (filters->hasMap) {
        mapIndex = filters->map;
    }
    screen->items[0]->methods->setFont(screen->items[0], 1);
    screen->items[5]->methods->setFont(screen->items[5], 1);
    screen->items[4]->methods->setFont(screen->items[4], 1);
    screen->items[1]->methods->setFont(screen->items[1], 1);
    screen->items[2]->methods->setFont(screen->items[2], 1);
    screen->items[3]->methods->setFont(screen->items[3], 1);
    /* This language byte is also read directly as `mp_menu_language_index`. */
    switch (mp_player_settings.language) {
    case 2:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.24f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.26f, 0.0f);
        break;
    case 4:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.24f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.31f, 0.0f);
        break;
    case 3:
    case 5:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.23f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.29f, 0.0f);
        break;
    default:
        screen->items[0]->methods->setTextOffset(screen->items[0], 1, 0.25f, 0.0f);
        screen->items[1]->methods->setTextOffset(screen->items[1], 1, 0.34f, 0.0f);
        break;
    }
    screen->items[1]->methods->setSelection(screen->items[1], mapIndex);
    mp_game_settings_apply_filters(screen->filters);
    screen->items[8]->methods->setListMode(screen->items[8], 1);
    screen->items[8]->methods->setChoices(screen->items[8], 1, labels);
    screen->items[8]->methods->setState(screen->items[8], 2, 0);
    mp_game_settings_clear_filter(screen->filters, 0xD);
    mp_game_settings_clear_filter(screen->filters, 0xE);
    mp_game_settings_apply_filters(screen->filters);
    screen->firstPass = 0;
    screen->refresh = 1;
    screen->secondPass = 0;
}
/* localdecomp:end func_L39_006A1798 */
