#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_weapons_destroy.h"

/* localdecomp:start func_L39_0069F100 */
extern u8 mp_weapons_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_weapons_destroy: (screen, flags) Restore the weapon picker method table and call the base
 * destructor with the supplied flags. */
void mp_weapons_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_weapons_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_0069F100 */

/* localdecomp:start func_L39_0069F128 */
/* Same shape as `mp_two_choice_frame` (task 4); constants from the $gp slots 0x4B0..0x4C0. */
extern f32 D_001DCD60_sda;
extern f32 D_001DCD64_sda;
extern f32 D_001DCD68_sda;
extern f32 D_001DCD6C_sda;
extern f32 D_001DCD70_sda;
extern void mp_menu_elements_create(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/* mp_weapons_frame: (screen) Create the shared frame and highlight elements for weapon picker. */
void mp_weapons_frame(void *screen)
{
    s32 elementIds[4];
    mp_menu_elements_create(screen, D_001DCD60_sda, D_001DCD64_sda, D_001DCD68_sda, D_001DCD6C_sda, D_001DCD70_sda, elementIds, elementIds, elementIds, elementIds, elementIds);
}
/* localdecomp:end func_L39_0069F128 */

/* localdecomp:start func_L39_0069F168 */
typedef struct WeaponsWidget WeaponsWidget;
typedef struct {
    char _p0[0x1C];
    void (*setState)(WeaponsWidget *, s32, s32);
    char _p20[0x4];
    void (*setText)(WeaponsWidget *, s32);
    char _p28[0x18];
    void (*setFont)(WeaponsWidget *, s32);
    void (*setTextOffset)(WeaponsWidget *, s32, f32, f32);
    char _p48[0x4];
    void (*setFlags)(WeaponsWidget *, s32, s32);
    void (*setColor)(WeaponsWidget *, u32);
} WeaponsWidgetMethods;
struct WeaponsWidget {
    char _p0[0x60];
    WeaponsWidgetMethods *methods;
};
typedef struct {
    char _p0[0x110];
    WeaponsWidget *items[8];
    WeaponsWidget *label;
    char _p134[0x174];
    u8 enabled[8];
    s32 selected;
} WeaponsScreen;

extern s32 mp_weapon_name_ids;
extern f32 D_001DCD74_sda;
extern f32 D_001DCD78_sda;
extern f32 D_001DCD7C_sda;
extern f32 D_001DCD80_sda;
extern f32 D_001DCD8C_sda;
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern void mp_menu_row_bars_set(void *, s32, s32, u32, f32, f32, f32, f32);
extern s32 text_get(s32);

/* mp_weapons_open: (screen) Screen 40 (weapon picker). Color each icon according to
 * availability and start on weapon zero. */
void mp_weapons_open(WeaponsScreen *screen) {
    WeaponsWidget *widget;
    WeaponsWidgetMethods *methods;
    s32 i;

    mp_menu_slot_push(0x320000);
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0, 1, 0x332299DE, D_001DCD74_sda,
                      D_001DCD78_sda + ((D_001DCD80_sda - D_001DCD8C_sda) * 0.5f) / 3.0f, 0.0f,
                      D_001DCD7C_sda - D_001DCD8C_sda);
    widget = screen->label;
    widget->methods->setFont(widget, 0);
    widget = screen->label;
    widget->methods->setTextOffset(widget, 1, D_001DCD7C_sda - D_001DCD8C_sda * 2.0f, 0.0f);
    widget = screen->label;
    widget->methods->setState(widget, 1, 0);
    methods = screen->label->methods;
    methods->setText(screen->label, text_get(mp_weapon_name_ids));
    widget = screen->label;
    widget->methods->setFlags(widget, 0x40, 1);
    for (i = 0; i < 8; i++) {
        if (screen->enabled[i]) {
            widget = screen->items[i];
            widget->methods->setColor(widget, 0x706EC8FF);
        } else {
            widget = screen->items[i];
            widget->methods->setColor(widget, 0x80404040);
        }
    }
    screen->selected = 0;
}
/* localdecomp:end func_L39_0069F168 */

/* localdecomp:start func_L39_0069F310 */
extern void mp_menu_close(void *);
extern void mp_weapons_close(void *);

extern void mp_menu_slot_pop();
/* mp_weapons_close: (screen) Pop the GUI slot and close the weapon picker widgets. */
void mp_weapons_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_0069F310 */

/* localdecomp:start func_L39_0069F340 */
typedef struct WeaponsWidget5 WeaponsWidget5;
typedef struct {
    u8 pad0[0x24];
    void (*setText)(WeaponsWidget5 *, s32);
    u8 pad28[0x8];
    void (*getPosition)(WeaponsWidget5 *, f32 *, f32 *);
    u8 pad34[0x1C];
    void (*setColor)(WeaponsWidget5 *, u32);
} WeaponsWidgetMethods4;
struct WeaponsWidget5 {
    u8 pad[0x60];
    WeaponsWidgetMethods4 *methods;
};
typedef struct {
    u8 pad[0x110];
    WeaponsWidget5 *items[8];
    WeaponsWidget5 *label;
    u8 pad134[0x2A8 - 0x134];
    u8 enabled[8];
    s32 selected;
} WeaponsScreen6;

extern f32 D_001DCD84_sda;
extern f32 D_001DCD88_sda;
extern f32 D_001DCD90_sda;
typedef struct {
    u8 pad[0x284];
    s32 nextScreen;
} WeaponsMenuStack;
__asm__(".extern D_L39_00247914, 16");
extern WeaponsMenuStack *mp_menu_manager;
extern void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void level_sound_play_now(s32, s32, s32);
extern s32 mp_menu_input(void *, s32);

/* mp_weapons_input: (screen, event) Wrap horizontally within each row of four. Up or down
 * switches rows and Cross toggles the weapon. Return 1 for a handled event, 0 otherwise. */
s32 mp_weapons_input(WeaponsScreen6 *screen, s32 event)
{
    f32 x;
    f32 y;
    s32 i;
    WeaponsWidget5 *widget;

    screen->label->methods->setText(screen->label, text_get((&mp_weapon_name_ids)[screen->selected]));
    for (i = 0; i < 8; i++) {
        if (screen->enabled[i]) {
            screen->items[i]->methods->setColor(screen->items[i], 0x706EC8FF);
        } else {
            screen->items[i]->methods->setColor(screen->items[i], 0x80404040);
        }
    }
    widget = screen->items[screen->selected];
    widget->methods->getPosition(widget, &x, &y);
    mp_menu_highlight_set(screen, 0, 3, 3, x, y, D_001DCD84_sda * D_001DCD90_sda,
                      D_001DCD88_sda * D_001DCD90_sda, 0.0f, 0.0f);
    if (event == 5 || event == 6) {
        level_sound_play_now(0x17, 0, 0);
        mp_menu_manager->nextScreen = 0x2C;
        return 1;
    }
    if (event == 7) {
        level_sound_play_now(4, 0, 0);
        screen->enabled[screen->selected] ^= 1;
        return 1;
    }
    /* Keep left and right movement on the same row of four icons. */
    if (event == 3) {
        if (screen->selected == 0) {
            screen->selected = 3;
        } else if (screen->selected == 4) {
            screen->selected = 7;
        } else {
            screen->selected--;
        }
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (event == 4) {
        if (screen->selected == 3) {
            screen->selected = 0;
        } else if (screen->selected == 7) {
            screen->selected = 4;
        } else {
            screen->selected++;
        }
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    if (event == 1 || event == 2) {
        screen->selected = (screen->selected + 4) % 8;
        level_sound_play_now(3, 0, 0);
        return 1;
    }
    return mp_menu_input(screen, event) != 0;
}
/* localdecomp:end func_L39_0069F340 */
