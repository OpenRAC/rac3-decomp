#include "common.h"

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
extern PrivateMessageMenuStack *D_L39_00247914;
extern char D_L39_002490D8[];
void func_L39_00689F00(void *, s32, f32, f32, f32, f32, f32, f32, s32, s32);
s32 func_L39_0068B1E0(void *, s32);
s32 func_L39_0068B2F8(void *, s32, s32);
s32 func_L39_0068AEF8(void *, s32);
s32 func_L39_00687450(void *, void *, void *, s32, s32, s32, s32);
s32 func_001205B0(void *, void *);

/* mp_private_message_input: (screen, event) Move between actions, open the keyboard and reject
 * an empty composition. Record the selected result bit. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006B6890(PrivateMessageScreen *screen, s32 event) {
    f32 x;
    f32 y;
    s32 accepted;

    if (screen->focus >= 0) {
        PrivateMessageWidget *focus = screen->items[screen->focus];
        focus->methods->getPosition(focus, &x, &y);
        func_L39_00689F00(screen, 0, x, y, 0.2f, 0.07f, 0.0f, 0.0f, 3, 3);
    }
    if (event >= 1 && event <= 4) {
        if (event == 3 || event == 4) {
            func_L39_0068B2F8(screen, func_L39_0068B1E0(screen, -1), event);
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
            func_L39_00687450(D_L39_00247914, D_L39_002490D8, screen->message, 0, 0x3E, 0, 0);
            screen->result = 4;
            accepted = func_001205B0(screen->message, D_L39_002490D8) != 0;
        } else if (screen->focus == 4) {
            screen->result = 8;
            accepted = 1;
        } else if (screen->focus == 5) {
            screen->result = 0x10;
            accepted = 1;
        }
        if (accepted == 1) {
            D_L39_00247914->nextScreen = 0x2C;
            return 1;
        }
    } else if (event == 5) {
        if (screen->buttonCount >= 2) {
            return 1;
        }
    }
    return func_L39_0068AEF8(screen, event) == 1;
}
/* localdecomp:end func_L39_006B6890 */
