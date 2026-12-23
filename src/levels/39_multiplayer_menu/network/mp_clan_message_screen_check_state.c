#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_message_screen_check_state.h"

/* localdecomp:start func_L39_00695328 */
/*
 * Returns 1 and asks for screen 8 (CLAN) when the clan record is idle and the player has no
 * clan; otherwise returns 0.
 */
extern void *mp_lobby_services[];
extern void *mp_menu_manager;

/* Returns 1 and asks for screen 8 (CLAN) when the player has no clan (id -1) and is not flagged
   as leader (+0x34, probably); otherwise returns 0. */
s32 mp_clan_message_screen_check_state(void)
{
    u8 *clan;
    s32 redirected;

    clan = (u8 *)mp_lobby_services[0];
    clan = *(u8 **)(clan + 0x38);
    redirected = 0;
    if (clan[0x34] == 0) {
        if (*(s32 *)clan == -1) {
            *(s32 *)((u8 *)mp_menu_manager + 0x284) = 8;
            redirected = 1;
        }
    }
    return redirected;
}
/* localdecomp:end func_L39_00695328 */
