#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0069E740 */
extern u8 mp_two_choice_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_two_choice_destroy: (screen, flags) Restore the two-choice popup method table and call the
 * base destructor with the supplied flags. */
void mp_two_choice_destroy(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = mp_two_choice_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_0069E740 */

/* localdecomp:start func_L39_0069E768 */
extern f32 D_001DCCA4_sda;
extern f32 D_001DCCA8_sda;
extern f32 D_001DCCAC_sda;
extern f32 D_001DCCB0_sda;
extern f32 D_001DCCB4_sda;
extern void mp_menu_elements_create(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/* mp_two_choice_frame: (screen) Create the shared frame and highlight elements for two-choice
 * popup. */
void mp_two_choice_frame(void *screen)
{
    s32 elementIds[4];
    mp_menu_elements_create(screen, D_001DCCA4_sda, D_001DCCA8_sda, D_001DCCAC_sda, D_001DCCB0_sda, D_001DCCB4_sda, elementIds, elementIds, elementIds, elementIds, elementIds);
}
/* localdecomp:end func_L39_0069E768 */

/* localdecomp:start func_L39_0069E7A8 */
extern f32 D_001DCCB8_sda;
extern f32 D_001DCCBC_sda;
extern f32 D_001DCCC0_sda;
extern f32 D_001DCCC4_sda;
extern f32 D_001DCCC8_sda;
extern f32 D_001DCCCC_sda;
extern f32 D_001DCCD0_sda;
extern f32 D_001DCCD4_sda;
extern f32 D_001DCCD8_sda;
void mp_menu_slot_push(s32);
void mp_menu_enter(void *);
void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);
void mp_menu_highlight_set(void *, s32, s32, f32, f32, f32, f32, f32, f32, s32);
void mp_menu_select_item(void *, s32, s32);

typedef struct TwoChoiceWidgetMethods TwoChoiceWidgetMethods;
typedef struct TwoChoiceWidget {
    u8 pad[0x60];
    TwoChoiceWidgetMethods *methods;
} TwoChoiceWidget;
struct TwoChoiceWidgetMethods {
    u8 pad[0x1C];
    void (*setState)(TwoChoiceWidget *, s32, s32);
    u8 pad20[0x20];
    void (*setFont)(TwoChoiceWidget *, s32);
    void (*setTextOffset)(TwoChoiceWidget *, s32, f32, f32);
    u8 pad48[4];
    void (*setFlags)(TwoChoiceWidget *, s32, s32);
};

/* mp_two_choice_open: (screen) Screen 41 (two-choice popup). Focus the first action and leave
 * the result at -1 until a choice is made. */
void mp_two_choice_open(u8 *screen) {
    TwoChoiceWidget **items;
    s32 i;
    f32 width;
    f32 left;
    f32 right;

    i = 1;
    mp_menu_slot_push(0x2E0000);
    items = (TwoChoiceWidget **)(screen + 0x110);
    mp_menu_enter(screen);
    width = D_001DCCC4_sda - D_001DCCC8_sda;
    left = D_001DCCBC_sda + width * 0.0f * 0.5f;
    right = D_001DCCBC_sda + width * 0.5f;
    mp_menu_row_bars_set(screen, 0, 1, 0x332299DE, D_001DCCB8_sda, left + D_001DCCCC_sda, right - left, D_001DCCC0_sda - D_001DCCC8_sda);
    mp_menu_highlight_set(screen, 0, 3, 1.5f, 1.5f, D_001DCCC0_sda - D_001DCCC8_sda, D_001DCCD0_sda, D_001DCCD4_sda, D_001DCCD8_sda, 3);
    do {
        (*items)->methods->setFont(*items, 0);
        (*items)->methods->setFlags(*items, 0x40, 1);
        (*items)->methods->setTextOffset(*items, 1, D_001DCCC0_sda - (D_001DCCC8_sda + D_001DCCC8_sda), 0.0f);
        (*items)->methods->setState(*items, 3, 0);
        items++;
    } while (--i >= 0);
    *(s32 *)(screen + 0x2A8) = -1;
    mp_menu_select_item(screen, 0, 0);
}
/* localdecomp:end func_L39_0069E7A8 */

/* localdecomp:start func_L39_0069E920 */
extern void mp_menu_close(void *);
extern void mp_two_choice_close(void *);

extern void mp_menu_slot_pop();
/* mp_two_choice_close: (screen) Pop the GUI slot and close the two-choice popup widgets. */
void mp_two_choice_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_0069E920 */

/* localdecomp:start func_L39_0069E950 */
__asm__(".extern D_L39_00247914, 16");
extern u8 *mp_menu_manager;
extern s32 mp_first_card_type[];
extern f32 D_001DCCDC_sda;
extern f32 D_001DCCB8_sda;
void mp_profile_editor_set_preview_clip(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 level_sound_play_now(s32, s32, s32);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct TwoChoiceWidgetMethods4 TwoChoiceWidgetMethods4;
typedef struct TwoChoiceWidget3 {
    u8 pad[0x60];
    TwoChoiceWidgetMethods4 *methods;
} TwoChoiceWidget3;
struct TwoChoiceWidgetMethods4 {
    u8 pad[0x30];
    void (*getPosition)(TwoChoiceWidget3 *, s32 *, f32 *);
};

typedef struct TwoChoiceScreen {
    u8 pad0[0x110];
    TwoChoiceWidget3 *items[0x60];
    s32 focus;
    u8 pad294[0x14];
    s32 result;
    u8 monitorCard;
} TwoChoiceScreen;

/* mp_two_choice_input: (screen, event) Accept the highlighted action or return result 3 if the
 * monitored memory card stops being ready. Return 1 for a handled event, 0 otherwise. */
s32 mp_two_choice_input(TwoChoiceScreen *screen, s32 event) {
    s32 x;
    f32 y;
    s32 index;
    s32 arrowMask;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (event == 7) {
        screen->result = screen->focus;
        *(s32 *)(mp_menu_manager + 0x284) = 0x2C;
        return 1;
    }
    if ((u32)(event - 3) < 2) {
        level_sound_play_now(3, 0, 0);
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    if (screen->monitorCard && mp_first_card_type[0] != 2) {
        screen->result = 3;
        *(s32 *)(mp_menu_manager + 0x284) = 0x2C;
        return 1;
    }
    index = screen->focus;
    if (index >= 0) {
        TwoChoiceWidget3 *widget = screen->items[index];
        widget->methods->getPosition(widget, &x, &y);
        arrowMask = screen->focus == 0 ? 2 : 0;
        if (screen->focus == 1) {
            arrowMask |= 1;
        }
        mp_menu_highlight_move(screen, arrowMask, 3, 3, D_001DCCB8_sda, y + D_001DCCDC_sda);
    }
    return 0;
}
/* localdecomp:end func_L39_0069E950 */
