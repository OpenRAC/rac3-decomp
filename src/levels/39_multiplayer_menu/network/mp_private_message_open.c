#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B66B8 */
typedef struct PrivateMessageWidget PrivateMessageWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(PrivateMessageWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    void (*setFont)(PrivateMessageWidget *, s32);
    void (*setTextOffset)(PrivateMessageWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    void (*setFlags)(PrivateMessageWidget *, s32, s32);
} PrivateMessageWidgetMethods;
struct PrivateMessageWidget {
    s32 kind;
    s32 state;
    u8 pad8[0x60 - 0x8];
    PrivateMessageWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    PrivateMessageWidget *heading;
    PrivateMessageWidget *message;
    PrivateMessageWidget *buttons[4];
} PrivateMessageHeadingData;

s32 mp_menu_slot_push(s32);
void mp_menu_enter(void *);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
s32 mp_menu_select_item(void *, s32, s32);

/* mp_private_message_open: (screen) Screen 28 (Private Message). Lay out the actions and select
 * an enabled default. */
void mp_private_message_open(PrivateMessageHeadingData *screen) {
    s32 i;
    f32 x;
    f32 y;

    mp_menu_slot_push(0x3C0000);
    y = 0.0f;
    x = 0.44f;
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0, 1, 0.5f, 0.36f, y, x, 0x332299DE);
    screen->heading->methods->setState(screen->heading, 1, 0);
    screen->heading->methods->setFlags(screen->heading, 0x40, 1);
    screen->heading->methods->setTextOffset(screen->heading, 1, x, y);
    screen->message->methods->setState(screen->message, 1, 0);
    screen->message->methods->setFont(screen->message, 1);
    for (i = 0; i < 4; i++) {
        screen->buttons[i]->methods->setFlags(screen->buttons[i], 0x40, 1);
        screen->buttons[i]->methods->setTextOffset(screen->buttons[i], 1, 0.18f, 0.0f);
    }
    if (screen->buttons[1]->state == 3) {
        mp_menu_select_item(screen, 3, 0);
    }
    if (screen->buttons[3]->state == 3) {
        mp_menu_select_item(screen, 5, 0);
    }
}
/* localdecomp:end func_L39_006B66B8 */
