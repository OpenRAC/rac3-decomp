#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_clan_join_screen_check_state.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L39_00695FC0 */
__asm__(".extern D_L39_0024D760, 16");
__asm__(".extern D_L39_00247914, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern struct MpMenuManager *mp_menu_manager;
extern struct MpMenuManager *mp_menu_manager_sda;
/* Sends a player who already has a clan off the CLAN screen: asks for screen 9 (clan lobby) when
   flagged as leader (+0x34, probably), or for screen 6 (clan members) when in a clan, and
   returns 1; otherwise returns 0. */
s32 mp_clan_join_screen_check_state(void)
{
    struct MpLobbyContextClan *clan = mp_lobby_context->clan;
    if (clan->is_leader != 0) {
        mp_menu_manager->replace_id = 9;
        return 1;
    }
    if (clan->clan_id >= 0) {
        mp_menu_manager_sda->replace_id = 6;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_00695FC0 */
