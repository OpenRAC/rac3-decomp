#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00697100 */
/*
 * mp_clan_lobby_screen_leave: Closes the clan lobby screen (screen 9, vtable `mp_clan_lobby_screen_vtable`)
 * (vtable +0xF0): pops the menu slot and closes the menu.
 */
extern void mp_menu_close(void *);
extern void mp_clan_lobby_screen_leave(void *);

extern s32 mp_menu_slot_pop();
void mp_clan_lobby_screen_leave(void *menu) {
    mp_menu_slot_pop(menu);
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_00697100 */
