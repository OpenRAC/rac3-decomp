#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_006A04F8 */
/* Store the rule values and borrow the weapon flags for display. */
void mp_match_rules_load(struct MpScreen *screen, s32 mode, s32 minutes, s32 killLimit, u8 nodes, s32 captures, s32 style, s32 weapons, u8 chargeBoots, u8 spawnWithWeapons, u8 baseDefenses, u8 unlimitedAmmo, u8 teams)
{
    screen->teams = teams;
    screen->minutes = minutes;
    screen->weapons = weapons;
    screen->mode = mode;
    screen->nodes = nodes;
    screen->kill_limit = killLimit;
    screen->captures = captures;
    screen->style = style;
    screen->rule_four = chargeBoots;
    screen->rule_two = spawnWithWeapons;
    screen->rule_three = baseDefenses;
    screen->rule_six = unlimitedAmmo;
}
/* localdecomp:end func_L39_006A04F8 */

/* localdecomp:start func_L39_006A0540 */
typedef struct MatchRulesHeaderData {
    s32 header;
    u8 localIndex;
    u8 flags;
    u8 state;
    u8 payload[0x11];
} MatchRulesHeaderData;


extern struct MpNetworkState mp_network_state;
extern struct MpMatchSettings *mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern s32 mp_slot_update_channel;
__asm__(".extern D_L39_00240640, 16");
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/*
 * As host, send the seven pending slot notifications on channel 17. Mark each sent destination
 * free with -1.
 */
void mp_match_rules_send_slot_notices(void) {
    MatchRulesHeaderData update;
    s32 i;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.host != 0) {
            for (i = 0; i < 7; i++) {
                s32 *destination = &((s32 *)&mp_network_state.request_clients[1])[i];

                if (*destination != -1) {
                    update.state = *(u8 *)&destination[8];
                    update.header = 0;
                    update.flags = 0;
                    update.localIndex = 0;
                    /* Send the 32-byte slot update reliably to one client. */
                    dme_send_app(0x50, mp_network_state.connection, *destination, mp_slot_update_channel, 0x20, &update);
                    *destination = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006A0540 */

LINKER_REMNANT("asm/levels", func_L39_006A05F0);
