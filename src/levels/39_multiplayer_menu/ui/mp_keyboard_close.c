#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006AA9B8 */
extern void mp_menu_close(void *);
extern s32 mp_menu_slot_pop();

/* Release the GUI slot and invalidate the extra keyboard element ids. */
void mp_keyboard_close(struct MpKeyboardCloseScreen *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
    screen->unk_39C = -1;
    screen->unk_3A0 = -1;
    screen->unk_3AC = -1;
    screen->unk_3A8 = -1;
    screen->unk_3A4 = -1;
    screen->unk_3B0 = -1;
    screen->unk_3B4 = -1;
    screen->unk_3B8 = -1;
}
/* localdecomp:end func_L39_006AA9B8 */
