#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006B6890 */
typedef struct PrivateMessageWidget PrivateMessageWidget;
typedef struct {
    u8 pad0[0x30];
    void (*getPosition)(PrivateMessageWidget *, f32 *, f32 *);
} PrivateMessageWidgetMethods;
struct PrivateMessageWidget {
    u8 pad0[0x60];
    PrivateMessageWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    PrivateMessageWidget *items[(0x290 - 0x110) / 4];
    s32 focus;
    u8 pad294[0x14];
    char message[0x70];
    s32 result;
    s32 buttonCount;
} PrivateMessageScreen;
typedef struct {
    u8 pad0[0x284];
    s32 nextScreen;
} PrivateMessageMenuStack;

__asm__(".extern D_L39_00247914, 16");
extern PrivateMessageMenuStack *mp_menu_manager;
extern char mp_private_message_empty_text[];
void mp_menu_highlight_set(void *, s32, f32, f32, f32, f32, f32, f32, s32, s32);
s32 mp_menu_next_selectable(void *, s32);
s32 mp_menu_select_item(void *, s32, s32);
s32 mp_menu_input(void *, s32);
s32 mp_menu_text_input(void *, void *, void *, s32, s32, s32, s32);
s32 mp_strcmp(void *, void *);

/* mp_private_message_input: (screen, event) Move between actions, open the keyboard and reject
 * an empty composition. Record the selected result bit. Return 1 for a handled event, 0
 * otherwise. */
s32 mp_private_message_input(PrivateMessageScreen *screen, s32 event) {
    f32 x;
    f32 y;
    s32 accepted;

    if (screen->focus >= 0) {
        PrivateMessageWidget *focus = screen->items[screen->focus];
        focus->methods->getPosition(focus, &x, &y);
        mp_menu_highlight_set(screen, 0, x, y, 0.2f, 0.07f, 0.0f, 0.0f, 3, 3);
    }
    if (event >= 1 && event <= 4) {
        if (event == 3 || event == 4) {
            mp_menu_select_item(screen, mp_menu_next_selectable(screen, -1), event);
        }
        return 1;
    }
    if (event == 7) {
        accepted = 0;
        if (screen->focus == 3) {
            screen->result = 1;
            accepted = 1;
        } else if (screen->focus == 2) {
            screen->message[0] = 0;
            mp_menu_text_input(mp_menu_manager, mp_private_message_empty_text, screen->message, 0, 0x3E, 0, 0);
            screen->result = 4;
            accepted = mp_strcmp(screen->message, mp_private_message_empty_text) != 0;
        } else if (screen->focus == 4) {
            screen->result = 8;
            accepted = 1;
        } else if (screen->focus == 5) {
            screen->result = 0x10;
            accepted = 1;
        }
        if (accepted == 1) {
            mp_menu_manager->nextScreen = 0x2C;
            return 1;
        }
    } else if (event == 5) {
        if (screen->buttonCount >= 2) {
            return 1;
        }
    }
    return mp_menu_input(screen, event) == 1;
}
/* localdecomp:end func_L39_006B6890 */
