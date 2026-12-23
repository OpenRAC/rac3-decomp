#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006A0380 */
extern void mp_menu_close(void *);
extern void mp_match_rules_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_match_rules_close: (screen) Pop the GUI slot and close the match rules widgets. */
void mp_match_rules_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006A0380 */
