#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_006A04F8 */
/* mp_match_rules_load: (screen, mode, minutes, killLimit, nodes, captures, style, weapons,
 * ruleFour, ruleTwo, ruleThree, ruleSix, teams) Store the rule values and borrow the weapon
 * flags for display. */
void mp_match_rules_load(u8 *screen, s32 mode, s32 minutes, s32 killLimit, u8 nodes, s32 captures, s32 style, s32 weapons, u8 ruleFour, u8 ruleTwo, u8 ruleThree, u8 ruleSix, u8 teams)
{
    *(u8 *)(screen + 0x2C4) = teams;
    *(s32 *)(screen + 0x2A8) = minutes;
    *(s32 *)(screen + 0x2AC) = weapons;
    *(s32 *)(screen + 0x2B0) = mode;
    *(u8 *)(screen + 0x2B4) = nodes;
    *(s32 *)(screen + 0x2B8) = killLimit;
    *(s32 *)(screen + 0x2BC) = captures;
    *(s32 *)(screen + 0x2C0) = style;
    *(u8 *)(screen + 0x2C7) = ruleFour;
    *(u8 *)(screen + 0x2C5) = ruleTwo;
    *(u8 *)(screen + 0x2C6) = ruleThree;
    *(u8 *)(screen + 0x2C8) = ruleSix;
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

typedef struct MatchRulesNetworkData {
    s32 network;
    s32 connection;
    u8 pad8[0x160];
    u8 isHost;
    u8 pad169[0x4DB];
    s32 destinations[8];
} MatchRulesNetworkData;

extern MatchRulesNetworkData mp_network_state;
extern s32 mp_match_settings_ptr;
__asm__(".extern D_L39_00241640, 16");
extern s32 mp_slot_update_channel;
__asm__(".extern D_L39_00240640, 16");
extern void dme_send_app(s32, s32, s32, s32, s32, void *);

/* mp_match_rules_send_slot_notices: As host, send the seven pending slot notifications on
 * channel 17. Mark each sent destination free with -1. */
void mp_match_rules_send_slot_notices(void) {
    MatchRulesHeaderData update;
    s32 i;

    if (mp_match_settings_ptr != 0) {
        if (mp_network_state.isHost != 0) {
            for (i = 0; i < 7; i++) {
                s32 *destination = &mp_network_state.destinations[i];

                if (*destination != -1) {
                    update.state = *(u8 *)(destination + 8);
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
