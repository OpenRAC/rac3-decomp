#include "common.h"
#include "version.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006B66B8 */
typedef struct {
    u8 pad0[0x110];
    struct MpWidget *heading;
    struct MpWidget *message;
    struct MpWidget *buttons[4];
} PrivateMessageHeadingData;

s32 mp_menu_slot_push(s32);
void mp_menu_enter(void *);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);
s32 mp_menu_select_item(void *, s32, s32);

/* Screen 28 (Private Message). Lay out the actions and select an enabled default. */
void mp_private_message_open(PrivateMessageHeadingData *screen) {
    s32 i;
    f32 x;
    f32 y;

    mp_menu_slot_push(0x3C0000);
    y = 0.0f;
    x = 0.44f;
    mp_menu_enter(screen);
    mp_menu_row_bars_set(screen, 0, 1, 0.5f, 0.36f, y, x, 0x332299DE);
    screen->heading->vtable->on_state_change(screen->heading, 1, 0);
    screen->heading->vtable->set_flags(screen->heading, 0x40, 1);
    screen->heading->vtable->set_shrink_to_fit(screen->heading, 1, x, y);
    screen->message->vtable->on_state_change(screen->message, 1, 0);
    screen->message->vtable->set_font_mode(screen->message, 1);
#ifdef VERSION_ASIA
    screen->message->vtable->set_text_scale(screen->message, 0.9f);
#endif
    for (i = 0; i < 4; i++) {
        screen->buttons[i]->vtable->set_flags(screen->buttons[i], 0x40, 1);
        screen->buttons[i]->vtable->set_shrink_to_fit(screen->buttons[i], 1, 0.18f, 0.0f);
    }
    if (screen->buttons[1]->state == 3) {
        mp_menu_select_item(screen, 3, 0);
    }
    if (screen->buttons[3]->state == 3) {
        mp_menu_select_item(screen, 5, 0);
    }
}
/* localdecomp:end func_L39_006B66B8 */
