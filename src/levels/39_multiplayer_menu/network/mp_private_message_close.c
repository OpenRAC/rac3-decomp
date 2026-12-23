#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006B6860 */
extern void mp_menu_close(void *);
extern void mp_private_message_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_private_message_close: (screen) Pop the GUI slot and close the Private Message widgets. */
void mp_private_message_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B6860 */
