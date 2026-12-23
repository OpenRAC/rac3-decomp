#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_006B0720.c, which this file was cut from */
void mp_menu_destroy(void *, s32);

/* localdecomp:start func_L39_006B19B0 */
extern void mp_menu_close(void *);
extern void mp_online_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_online_close: (screen) Pop the GUI slot and close the Online Play widgets. */
void mp_online_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006B19B0 */
