#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_message_screen_check_state.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00695328 */
extern void *mp_lobby_services[];
extern struct MpMenuManager *mp_menu_manager;

/* Returns 1 and asks for screen 8 (CLAN) when the player has no clan (id -1) and is not flagged
   as leader (+0x34, probably); otherwise returns 0. */
s32 mp_clan_message_screen_check_state(void)
{
    struct MpClanMessageRecord *clan;
    s32 redirected;

    clan = mp_lobby_services[0];
    clan = clan->clan;
    redirected = 0;
    if (clan->unk_34 == 0) {
        if (clan->unk_00 == -1) {
            mp_menu_manager->goto_id = 8;
            redirected = 1;
        }
    }
    return redirected;
}
/* localdecomp:end func_L39_00695328 */
