#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006B2120.c, which this file was cut from */
extern s32 *mp_menu_manager;

/* localdecomp:start func_L39_006B3108 */
typedef struct PasswordWidget PasswordWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*setState)(PasswordWidget *, s32, s32);
    u8 pad20[0x28 - 0x20];
    void (*setPosition)(PasswordWidget *, f32, f32);
    u8 pad2C[0x48 - 0x2C];
    void (*setAlignment)(PasswordWidget *, s32, s32);
    void (*setFlags)(PasswordWidget *, s32, s32);
} PasswordWidgetMethods;
struct PasswordWidget {
    u8 pad0[0x60];
    PasswordWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    PasswordWidget *firstItem;
    PasswordWidget *item1;
    u8 pad118[0x290 - 0x118];
    s32 focus;
    u8 pad294[0x2A8 - 0x294];
    s32 result;
    s32 buttonCount;
} PasswordScreen;
__asm__(".extern D_L39_00247914, 16");
extern s32 *mp_menu_manager;
s32 mp_menu_input(void *, s32);
void mp_menu_row_bars_set(void *, s32, s32, f32, f32, f32, f32, s32);

/* mp_password_input: (screen, event) Store result 1 or 2 for the selected button and dismiss
 * the overlay. Return 1 for a handled event, 0 otherwise. */
s32 mp_password_input(PasswordScreen *screen, s32 event) {
    f32 x;

    if (mp_menu_input(screen, event) == 1) {
        return 1;
    }
    if (event == 7) {
        s32 chosen = 0;
        if (screen->focus == 2) {
            screen->result = 1;
            chosen = 1;
        } else if (screen->focus == 3) {
            screen->result = 2;
            chosen = 1;
        }
        if (chosen == 1) {
            mp_menu_manager[0x284 / 4] = 0x2C;
            return 1;
        }
    } else if (event == 5) {
        if (screen->buttonCount >= 2) {
            return 1;
        }
    }
    x = 0.3f;
    screen->firstItem->methods->setState(screen->firstItem, 1, 0);
    screen->firstItem->methods->setFlags(screen->firstItem, 0x40, 1);
    screen->firstItem->methods->setAlignment(screen->firstItem, 3, 3);
    screen->firstItem->methods->setPosition(screen->firstItem, 0.5f, x);
    screen->item1->methods->setPosition(screen->item1, 0.502f, 0.705f);
    mp_menu_row_bars_set(screen, 0, 1, x, x, 0.0f, x, 0x332299DE);
    return 0;
}
/* localdecomp:end func_L39_006B3108 */
