#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0069A170 */
typedef struct CreateWidgetMethods {
    u8 pad0[0x24];
    void (*setText)(void *, s32);
    u8 pad28[0x40 - 0x28];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*setFlags)(void *, s32, s32);
    u8 pad50[0x60 - 0x50];
    void (*setChecked)(void *, s32);
    u8 pad64[0xA8 - 0x64];
    void (*setNumber)(void *, s32);
    u8 padAC[0xB8 - 0xAC];
    void (*setEditText)(void *, void *);
} CreateWidgetMethods;
typedef struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *methods;
} CreateWidget;
typedef struct CreateEntriesRef {
    s32 entries[16];
} CreateEntriesRef;
typedef struct CreateScreen {
    u8 pad0[0x110];
    CreateWidget *items[14];
    u8 pad148[0x2A8 - 0x148];
    s32 source;
    u8 pad2AC[0x2DC - 0x2AC];
    s32 timeLimit;
    u8 pad2E0[0x304 - 0x2E0];
    u8 gameName[1];
} CreateScreen;
extern CreateEntriesRef mp_default_passwords;
extern u8 mp_default_game_name_format[];
extern u8 mp_account_name[];
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_footer_centre_set(void *, s32, f32, f32, u32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
extern void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, u32);
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void mp_menu_enter(void *);
extern s32 mp_menu_select_item(void *, s32, s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern s32 color_pulse_blend(s32, s32, s32, s32, s32, s32);
extern void mp_create_restore(void *);
extern void mp_create_update_map(void *);

/* mp_create_open: (screen) Screen 12 (Create Game). Set up the three panels, initial game name,
 * map preview and rules. */
void mp_create_open(CreateScreen *screen)
{
    CreateEntriesRef passwordTable;
    CreateWidget *item;
    s32 defaultPassword;
    s32 i;

    mp_menu_slot_push(0x2D0000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xFE5));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_footer_centre_set(screen, text_get(0x132B), 1.0f, 1.0f, 0x706EC8FF);
    mp_menu_set_footer_right(screen, text_get(0xCD5));
    mp_menu_scroll_arrow_set(screen, 0, 0.293000013f, 0.5f, 0.409999996f, 0.725000024f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.708000004f, 0.266000003f, 0.405000001f, 0.254999995f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.708000004f, 0.630999982f, 0.405000001f, 0.460999995f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 10, 0.293000013f, 0.19685711f, 0.050357163f, 0.389999986f, 0x332299DE);
    mp_menu_row_bars_set(screen, 1, 2, 0.293000013f, 0.700428605f, 0.050357163f, 0.389999986f, 0x332299DE);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, 0.389999986f, 0.0350000001f, 0.0410000011f, 0.100000001f);
    mp_menu_enter(screen);
    mp_menu_select_item(screen, 0, 0);
    item = screen->items[7];
    item->methods->setNumber(item, screen->timeLimit);
    item = screen->items[8];
    item->methods->setChecked(item, 0);
    text_get(0x1423);
    mp_sprintf(screen->gameName, mp_default_game_name_format, 14, mp_account_name);
    item = screen->items[0];
    item->methods->setEditText(item, screen->gameName);
    passwordTable = mp_default_passwords;
    defaultPassword = passwordTable.entries[color_pulse_blend(0, 15, 16, 1, 0, 0)];
    if (screen->source != 4) {
        item = screen->items[9];
        item->methods->setText(item, defaultPassword);
    }
    item = screen->items[9];
    item->methods->setTextOffset(item, 1, 0.358900011f, 0.0f);
    item = screen->items[0];
    item->methods->setTextOffset(item, 1, 1.0f, 0.0f);
    item = screen->items[1];
    item->methods->setTextOffset(item, 1, 0.25f, 0.0f);
    item = screen->items[12];
    item->methods->setFlags(item, 0x8000, 1);
    item = screen->items[13];
    item->methods->setFlags(item, 0x8000, 1);
    for (i = 0; i < 12; i++) {
        item = screen->items[i];
        item->methods->setFont(item, 1);
        item = screen->items[i];
        item->methods->setFlags(item, 0x40, 1);
    }
    mp_create_restore(screen);
    mp_create_update_map(screen);
}
/* localdecomp:end func_L39_0069A170 */
