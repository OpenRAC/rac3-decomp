#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006AC438 */
extern void mp_menu_close(void *);
extern void mp_local_create_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_local_create_close: (screen) Pop the GUI slot and close the local Create Game widgets. */
void mp_local_create_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006AC438 */
