#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B2FF0 */
typedef struct PasswordWidgetMethods PasswordWidgetMethods;
typedef struct {
    char pad0[0x60];
    PasswordWidgetMethods *methods;
} PasswordWidget;
struct PasswordWidgetMethods {
    char pad0[0x1C];
    void (*setState)(PasswordWidget *, s32, s32);
    char pad20[0x28 - 0x20];
    void (*setPosition)(PasswordWidget *, f32, f32);
    char pad2C[0x48 - 0x2C];
    void (*setAlignment)(PasswordWidget *, s32, s32);
    void (*setFlags)(PasswordWidget *, s32, s32);
    char pad50[0xB4 - 0x50];
    void (*resetText)(PasswordWidget *);
};
typedef struct {
    char pad0[0x110];
    PasswordWidget *heading;
    PasswordWidget *entry;
} PasswordHeadingData;

s32 mp_menu_slot_push(s32);
void mp_menu_enter(void *);

/* mp_password_open: (screen) Screen 26 (password popup). Enable the password field and set its
 * text flags for the modal prompt. */
void mp_password_open(PasswordHeadingData *screen) {
    mp_menu_slot_push(0x3A0000);
    mp_menu_enter(screen);
    screen->heading->methods->setState(screen->heading, 1, 0);
    screen->heading->methods->setFlags(screen->heading, 0x40, 1);
    screen->heading->methods->setAlignment(screen->heading, 3, 3);
    screen->heading->methods->setPosition(screen->heading, 0.5f, 0.3f);
    screen->entry->methods->resetText(screen->entry);
    screen->entry->methods->setState(screen->entry, 3, 0);
    screen->entry->methods->setFlags(screen->entry, 0x40, 1);
}
/* localdecomp:end func_L39_006B2FF0 */
