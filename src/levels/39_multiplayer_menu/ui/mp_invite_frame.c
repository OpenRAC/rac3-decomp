#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006A5AA0 */
extern void mp_menu_elements_create(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);
/* mp_invite_frame: (screen) Create the shared frame and highlight elements for Game invitation. */
void mp_invite_frame(void *screen)
{
    s32 elementIds[4];
    ((void (*)(void *, void *, void *, void *, void *, void *, f32, f32, f32, f32, f32))mp_menu_elements_create)(screen, elementIds, elementIds, elementIds, elementIds, elementIds, 0.5f, 0.5f, 1.0f, 1.0f, 1.21f);
}
/* localdecomp:end func_L39_006A5AA0 */

/* localdecomp:start func_L39_006A5AF0 */
typedef struct InviteWidgetMethods {
    char pad0[0x1C];
    void (*setState)(void *, s32, s32);
    char pad20[0x2C];
    void (*setFlags)(void *, s32, s32);
} InviteWidgetMethods;

typedef struct InviteWidget {
    char pad0[0x60];
    InviteWidgetMethods *methods;
} InviteWidget;

typedef struct InviteClanData {
    char pad0[0x38];
    void *clan;
} InviteClanData;

typedef struct InviteScreen {
    char pad0[0x110];
    InviteWidget *items[5];
    char pad124[0x18C];
    u8 restricted;
    u8 requestBuddies;
    char pad2B2[0xA0A];
    u8 requestClan;
    char padCBD[0xA0B];
    u8 requestRecent;
} InviteScreen;

extern InviteClanData *mp_lobby_context;
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(InviteScreen *);
extern void mp_menu_row_bars_set(InviteScreen *, f32, f32, f32, s32, s32, f32, s32);
extern void mp_menu_highlight_set(InviteScreen *, f32, f32, f32, f32, f32, f32, s32, s32, s32);
extern s32 mp_menu_select_item(InviteScreen *, s32, s32);
extern s32 mp_clan_refresh(u8 *, s32);

/* mp_invite_open: (screen) Screen 17 (Game invitation). Set up the five actions and mark the
 * buddy, clan and recent player lists for refresh. */
void mp_invite_open(InviteScreen *screen)
{
    s32 i;
    InviteWidget **item;
    f32 state;

    mp_menu_slot_push(0x320000);
    state = 0.5f - 0.045f;
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0.502f, 0.4171f, 0.4757f - 0.4171f, 0, 4, state, 0x332299DE);
    mp_menu_highlight_set(screen, 1.5f, 1.5f, state, 0.044f, 0.044f, 0.1f, 0, 3, 3);
    item = screen->items;
    for (i = 4; i >= 0; i--) {
        (*item)->methods->setState(*item, 3, 0);
        (*item)->methods->setFlags(*item, 0x40, 1);
        item++;
    }
    if (screen->restricted) {
        screen->items[0]->methods->setState(screen->items[0], 2, 0);
        screen->items[2]->methods->setState(screen->items[2], 2, 0);
        screen->items[3]->methods->setState(screen->items[3], 2, 0);
        mp_menu_select_item(screen, 1, 0);
    } else {
        mp_menu_select_item(screen, 0, 0);
    }
    mp_clan_refresh(mp_lobby_context->clan, 0);
    screen->requestClan = 1;
    screen->requestBuddies = 1;
    screen->requestRecent = 1;
}
/* localdecomp:end func_L39_006A5AF0 */
