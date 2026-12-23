#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006C9398 */
extern void mp_menu_close(void *);
extern void mp_clan_invites_close(void *);

extern s32 mp_menu_slot_pop();
/* mp_clan_invites_close: (screen) Pop the GUI slot and close the Clan Invitations widgets. */
void mp_clan_invites_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006C9398 */
