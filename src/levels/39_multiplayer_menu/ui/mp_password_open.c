#include "common.h"
#include "names/levels/level_39.h"
#include "structs/mp_widgets.h"

/* localdecomp:start func_L39_006B2FF0 */
typedef struct {
    char pad0[0x110];
    struct MpWidget *heading;
    struct MpWidget *entry;
} PasswordHeadingData;

s32 mp_menu_slot_push(s32);
void mp_menu_enter(void *);

/*
 * Screen 26 (password popup). Enable the password field and set its text flags for the modal
 * prompt.
 */
void mp_password_open(PasswordHeadingData *screen) {
    mp_menu_slot_push(0x3A0000);
    mp_menu_enter(screen);
    screen->heading->vtable->on_state_change(screen->heading, 1, 0);
    screen->heading->vtable->set_flags(screen->heading, 0x40, 1);
    screen->heading->vtable->set_anchor(screen->heading, 3, 3);
    screen->heading->vtable->set_position(screen->heading, 0.5f, 0.3f);
    screen->entry->vtable->clear_text(screen->entry);
    screen->entry->vtable->on_state_change(screen->entry, 3, 0);
    screen->entry->vtable->set_flags(screen->entry, 0x40, 1);
}
/* localdecomp:end func_L39_006B2FF0 */
