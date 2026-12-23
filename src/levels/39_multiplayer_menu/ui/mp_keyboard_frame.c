#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_keyboard_frame.h"

/* localdecomp:start func_L39_006A9E90 */
__asm__(".extern D_001DBC5C_sda, 4");
__asm__(".extern D_001DD26C_sda, 4");
__asm__(".extern D_001DD270_sda, 4");
__asm__(".extern D_001DD274_sda, 4");
__asm__(".extern D_001DD278_sda, 4");
__asm__(".extern D_001DD27C_sda, 4");
__asm__(".extern D_001DD280_sda, 4");
__asm__(".extern D_001DD284_sda, 4");
__asm__(".extern D_001DD288_sda, 4");
__asm__(".extern D_001DD28C_sda, 4");
__asm__(".extern D_001DD290_sda, 4");
__asm__(".extern D_001DD294_sda, 4");
__asm__(".extern D_001DD298_sda, 4");
__asm__(".extern D_001DD29C_sda, 4");
__asm__(".extern D_001DD2A0_sda, 4");
__asm__(".extern D_001DD2A4_sda, 4");
__asm__(".extern D_001DD2A8_sda, 4");
__asm__(".extern D_001DD2AC_sda, 4");
__asm__(".extern D_001DD2B0_sda, 4");
__asm__(".extern D_001DD2B4_sda, 4");
__asm__(".extern D_001DD2B8_sda, 4");
__asm__(".extern D_001DD2BC_sda, 4");
__asm__(".extern D_001DD2C0_sda, 4");
extern s32 mp_menu_widget_container_id;
extern f32 D_001DD26C_sda, D_001DD270_sda, D_001DD274_sda, D_001DD278_sda, D_001DD27C_sda;
extern f32 D_001DD280_sda, D_001DD284_sda, D_001DD288_sda, D_001DD28C_sda, D_001DD290_sda;
extern f32 D_001DD294_sda, D_001DD298_sda, D_001DD29C_sda, D_001DD2A0_sda;
extern f32 D_001DD2A4_sda, D_001DD2A8_sda, D_001DD2AC_sda, D_001DD2B0_sda;
extern f32 D_001DD2B4_sda, D_001DD2B8_sda, D_001DD2BC_sda, D_001DD2C0_sda;
extern s32 mp_menu_slot_next_id(void);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_container_add(s32, s32);
extern void mp_menu_elements_create(void *a0, void *p1, void *p2, void *p3, void *p4, void *p5, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);

typedef struct {
    u8 pad0[0x39C];
    s32 leftModel, rightModel, shadow, separator, panelId, elementA, elementB, elementC;
} KeyboardScreen;

/* mp_keyboard_frame: (screen) Create the keyboard background, rules and highlight elements in
 * the active GUI container. */
void mp_keyboard_frame(void *screen)
{
    s32 elementIds[4];
    KeyboardScreen *keyboard = screen;

    gui_sprite_create(keyboard->shadow = mp_menu_slot_next_id(), 0x80000000, 0, D_001DD294_sda, D_001DD298_sda, D_001DD29C_sda, D_001DD2A0_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->shadow);
    gui_sprite_create(keyboard->separator = mp_menu_slot_next_id(), 0x331465B7, 0, D_001DD294_sda, D_001DD298_sda, D_001DD29C_sda, D_001DD2A0_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->separator);
    gui_sprite_create(keyboard->elementA = mp_menu_slot_next_id(), 0x80000000, 0, D_001DD2A4_sda, D_001DD2A8_sda, D_001DD2AC_sda, D_001DD2B0_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->elementA);
    gui_sprite_create(keyboard->elementB = mp_menu_slot_next_id(), 0x331465B7, 0, D_001DD2A4_sda, D_001DD2A8_sda, D_001DD2AC_sda, D_001DD2B0_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->elementB);
    gui_outline_create(keyboard->elementC = mp_menu_slot_next_id(), 0x332299DE, D_001DD2B4_sda, D_001DD2B8_sda, D_001DD2BC_sda, D_001DD2C0_sda, 0.004f, 0.004f);
    gui_container_add(mp_menu_widget_container_id, keyboard->elementC);
    gui_model_create(keyboard->leftModel = mp_menu_slot_next_id(), 0x64, 0x332299DE, D_001DD26C_sda, D_001DD270_sda, D_001DD274_sda, D_001DD278_sda, D_001DD27C_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->leftModel);
    gui_model_create(keyboard->rightModel = mp_menu_slot_next_id(), 0x65, 0x332299DE, D_001DD280_sda, D_001DD284_sda, D_001DD288_sda, D_001DD28C_sda, D_001DD290_sda);
    gui_container_add(mp_menu_widget_container_id, keyboard->rightModel);
    gui_sprite_create(keyboard->panelId = mp_menu_slot_next_id(), 0x8066CCFF, 0, 2.0f, 2.0f, 0.02f, 0.05f);
    gui_container_add(mp_menu_widget_container_id, keyboard->panelId);
    mp_menu_elements_create(screen, elementIds, elementIds, elementIds, elementIds, elementIds, 2.0f, 2.0f, 0.0f, 0.0f, 1.0f);
}
/* localdecomp:end func_L39_006A9E90 */

/* localdecomp:start func_L39_006AA0F0 */
typedef struct { f32 x, y, z, w; } KeyboardData;
typedef struct KeyboardWidgetMethods {
    u8 pad0[0x28];
    void (*setPosition)(void *, f32, f32);
    void (*setScale)(void *, f32, f32);
    u8 pad30[0x10];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, f32, f32);
    u8 pad48[4];
    void (*setFlags)(void *, s32, s32);
} KeyboardWidgetMethods;
typedef struct { u8 pad0[0x60]; KeyboardWidgetMethods *methods; } KeyboardWidget;
typedef struct {
    u8 pad0[0x118];
    KeyboardWidget *items[52];
    u8 pad1E8[0x2AA - 0x1E8];
    u8 shift;
    u8 restricted;
    s32 keyRow, keyColumn, pageCount;
    s16 page;
} KeyboardShiftData;
__asm__(".extern D_L39_00248A18, 16");
__asm__(".extern D_L39_00248A1C, 16");
__asm__(".extern D_L39_00248A20, 16");
__asm__(".extern D_L39_00248A24, 16");
__asm__(".extern D_L39_00248A28, 16");
__asm__(".extern D_L39_00248A2C, 16");
__asm__(".extern D_L39_00248A30, 16");
__asm__(".extern D_L39_00248A34, 16");
__asm__(".extern D_L39_00248A38, 16");
__asm__(".extern D_L39_00248A3C, 16");
__asm__(".extern D_L39_00248A40, 16");
__asm__(".extern D_L39_00248A44, 16");
extern const f32 mp_keyboard_row0_x, mp_keyboard_row1_x, mp_keyboard_row2_x, mp_keyboard_row3_x, mp_keyboard_row0_y, mp_keyboard_row1_y, mp_keyboard_row2_y, mp_keyboard_row3_y, mp_keyboard_row0_spacing, mp_keyboard_row1_spacing, mp_keyboard_row2_spacing, mp_keyboard_row3_spacing;

extern u8 mp_menu_language_index[];
extern u16 mp_keyboard_chars_restricted[][5], mp_keyboard_chars_default[][5], mp_keyboard_chars_language_2[][5], mp_keyboard_chars_language_3[][5], mp_keyboard_chars_language_4[][5], mp_keyboard_chars_language_5[][5];
extern void mp_keyboard_init_encoding(void);
extern void mp_keyboard_copy_layout(u16 (*src)[5], s32 n);
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_keyboard_set_modifiers(u8 *p, s32 a1, s32 a2);
extern void mp_keyboard_update_labels(void *);
extern s32 mp_menu_select_item(void *, s32, s32);

/* mp_keyboard_open: (page) Screen 19 (keyboard). Select the language or restricted character
 * set, place the keys and focus the first entry key. */
void mp_keyboard_open(void *page)
{
    KeyboardShiftData *screen = page;
    s32 i;

    mp_keyboard_init_encoding();
    if (screen->restricted != 0) {
        screen->pageCount = 2;
        mp_keyboard_copy_layout(mp_keyboard_chars_restricted, 2);
    } else {
        switch (mp_menu_language_index[0]) {
        case 2:
            screen->pageCount = 3;
            mp_keyboard_copy_layout(mp_keyboard_chars_language_2, 3);
            break;
        case 3:
            screen->pageCount = 3;
            mp_keyboard_copy_layout(mp_keyboard_chars_language_3, 3);
            break;
        case 4:
            screen->pageCount = 3;
            mp_keyboard_copy_layout(mp_keyboard_chars_language_4, 3);
            break;
        case 5:
            screen->pageCount = 4;
            mp_keyboard_copy_layout(mp_keyboard_chars_language_5, 4);
            break;
        case 0:
        case 1:
        default:
            screen->pageCount = 4;
            mp_keyboard_copy_layout(mp_keyboard_chars_default, 4);
            break;
        }
    }
    mp_menu_slot_push(0x340000);
    mp_menu_enter(screen);
    {
    KeyboardData layout[52] = {
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 0.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 4.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 2.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 2.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 2.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 3.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 4.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 5.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 7.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 6.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 7.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 8.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 6.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 5.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 8.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 9.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 0.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 3.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 1.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 4.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 6.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 3.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 1.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 1.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 5.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 0.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 0.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 1.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 2.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 3.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 4.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 5.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 6.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 7.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 8.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 9.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 7.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 8.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row3_x + mp_keyboard_row3_spacing * 9.0f, mp_keyboard_row3_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 9.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row2_x + mp_keyboard_row2_spacing * 10.0f, mp_keyboard_row2_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 10.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row1_x + mp_keyboard_row1_spacing * 11.0f, mp_keyboard_row1_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 10.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { mp_keyboard_row0_x + mp_keyboard_row0_spacing * 11.0f, mp_keyboard_row0_y, 0.055f, 0.055f },
        { 0.155f, mp_keyboard_row3_y, 0.112f, 0.055f },
        { 0.143f, mp_keyboard_row2_y, 0.09f, 0.055f },
        { 0.837f, mp_keyboard_row3_y, 0.132f, 0.055f },
        { 0.85f, mp_keyboard_row2_y, 0.105f, 0.055f },
        { 0.859f, mp_keyboard_row0_y, 0.09f, 0.055f },
        { 0.0f, 0.0f, 0.05f, 0.05f },
        { 0.0f, 0.0f, 0.05f, 0.05f },
    };

    for (i = 2; i < 0x36; i++) {
        f32 x = layout[i - 2].x;
        f32 y = layout[i - 2].y;
        f32 width = layout[i - 2].z;
        f32 height = layout[i - 2].w;
        s32 specialKey;
        screen->items[i - 2]->methods->setPosition(screen->items[i - 2], x, y);
        screen->items[i - 2]->methods->setScale(screen->items[i - 2], width, height);
        specialKey = i >= 0x2F;
        screen->items[i - 2]->methods->setFont(screen->items[i - 2], specialKey);
        screen->items[i - 2]->methods->setTextOffset(screen->items[i - 2], specialKey, width, 0.0f);
        screen->items[i - 2]->methods->setFlags(screen->items[i - 2], 0x40, 1);
    }
    }
    mp_keyboard_set_modifiers(page, 1, 0);
    screen->keyRow = 0;
    screen->keyColumn = 0;
    screen->shift = 0;
    screen->page = 0;
    mp_keyboard_update_labels(screen);
    mp_menu_select_item(screen, 8, 0);
}
/* localdecomp:end func_L39_006AA0F0 */
