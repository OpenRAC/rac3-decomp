#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void mp_menu_destroy(void *, s32);

/* localdecomp:start func_L39_006B15F8 */
typedef struct OnlineWidget OnlineWidget;

typedef struct {
    char pad0[0x1C];
    void (*setState)(OnlineWidget *, s32, s32);
    char pad20[0x20];
    void (*setFont)(OnlineWidget *, s32);
    char pad44[0x0];
    void (*setTextOffset)(OnlineWidget *, s32, f32, f32);
    char pad48[0x4];
    void (*setFlags)(OnlineWidget *, s32, s32);
    char pad50[0x1C];
    s32 (*setChoices)(OnlineWidget *, s32, char **);
    char pad70[0x14];
    void (*setListMode)(OnlineWidget *, s32);
    char pad88[0x8];
    void (*setRowHeight)(OnlineWidget *, f32);
} OnlineWidgetMethods;

struct OnlineWidget {
    char pad[0x60];
    OnlineWidgetMethods *methods;
};

typedef struct {
    char pad0[0x110];
    OnlineWidget *items[8];
    char pad130[0x4];
    OnlineWidget *item9;
    OnlineWidget *buddyList;
    OnlineWidget *help;
    char pad140[0x16C];
    s32 searchState;
    s32 lastAction;
    char pad2B4[0x1D8];
    u8 requestBuddies;
} OnlineScreen;

extern char mp_online_empty_text[];
char *text_get(s32);
s32 mp_menu_slot_push(s32);
void mp_menu_frame_reset(s32);
void mp_menu_set_title(void *, void *);
void mp_menu_set_footer_left(void *, char *);
void mp_menu_set_footer_right(void *, char *);
void mp_menu_scroll_arrow_set(void *, s32, f32, f32, f32, f32, u32);
void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);
void mp_menu_enter(void *);
s32 mp_menu_select_item(void *, s32, s32);

/* mp_online_open: (screen) Screen 25 (Online Play). Set up the action list and buddy panel,
 * focus Quick Play and request a buddy refresh. */
void mp_online_open(OnlineScreen *screen)
{
    OnlineWidget **items;
    s32 i;

    items = screen->items;
    mp_menu_slot_push(0x390000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(screen, text_get(0xF5B));
    mp_menu_set_footer_left(screen, text_get(0x124));
    mp_menu_set_footer_right(screen, text_get(0x18D5));
    mp_menu_scroll_arrow_set(screen, 0, 0.272f, 0.34f, 0.372f, 0.405f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 1, 0.688f, 0.34f, 0.445f, 0.405f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 2, 0.312f, 0.706f, 0.45f, 0.31f, 0x332299DE);
    mp_menu_scroll_arrow_set(screen, 3, 0.728f, 0.706f, 0.367f, 0.31f, 0x332299DE);
    mp_menu_row_bars_set(screen, 0, 6, 0x332299DE, 0.272f, 0.2025f, 0.054999992f, 0.33200002f);
    mp_menu_enter(screen);
    {
        char *second[2] = { mp_online_empty_text, text_get(0x100C) };
        screen->buddyList->methods->setChoices(screen->buddyList, 2, second);
    }
    screen->buddyList->methods->setState(screen->buddyList, 2, 0);
    screen->buddyList->methods->setListMode(screen->buddyList, 1);
    screen->buddyList->methods->setFont(screen->buddyList, 1);
    screen->buddyList->methods->setRowHeight(screen->buddyList, 0.048333347f);
    screen->item9->methods->setState(screen->item9, 1, 0);
    screen->item9->methods->setFlags(screen->item9, 0x40, 1);
    screen->item9->methods->setTextOffset(screen->item9, 1, 0.32700002f, 0.0f);
    for (i = 7; i >= 0; i--) {
        (*items)->methods->setState(*items, 3, 0);
        (*items)->methods->setFlags(*items, 0x40, 1);
        (*items)->methods->setTextOffset(*items, 1, 0.33200002f, 0.0f);
        items++;
    }
    screen->help->methods->setState(screen->help, 0, 0);
    screen->help->methods->setFont(screen->help, 1);
    screen->items[7]->methods->setState(screen->items[7], 0, 0);
    mp_menu_select_item(screen, 0, 0);
    screen->lastAction = 0;
    screen->requestBuddies = 1;
    screen->searchState = 0;
}
/* localdecomp:end func_L39_006B15F8 */
