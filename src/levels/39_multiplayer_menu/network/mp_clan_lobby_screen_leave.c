#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00697100 */
extern void mp_menu_close(void *);
extern void mp_clan_lobby_screen_leave(void *);

extern s32 mp_menu_slot_pop();
/* Leaves the screen: gives its GUI slot back and closes the menu. */
void mp_clan_lobby_screen_leave(void *menu) {
    mp_menu_slot_pop(menu);
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00697100 */
