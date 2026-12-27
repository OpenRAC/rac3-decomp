#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0069DD30 */
typedef struct MatchRulesHeaderData {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07[0x11];
} MatchRulesHeaderData;


extern struct MpNetworkState mp_network_state_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002417C0, 16");
extern s32 mp_slot_update_channel_us;
__asm__(".extern D_L39_002407C0, 16");
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* When the global state and its flag are set, sends a 0x20-byte message with `dme_send_app_us` for each
 * of 7 queued entries that is not -1, then marks each entry as -1 (empty). */
void mp_match_rules_send_slot_notices_us(void) {
    MatchRulesHeaderData s;
    s32 i;

    if (mp_match_settings_ptr_us != 0) {
        if (mp_network_state_us.host != 0) {
            for (i = 0; i < 7; i++) {
                s32 *p = &((s32 *)&mp_network_state_us.request_clients[1])[i];

                if (*p != -1) {
                    s.unk_06 = *(u8 *)&p[8];
                    s.unk_00 = 0;
                    s.unk_05 = 0;
                    s.unk_04 = 0;
                    dme_send_app_us(0x50, mp_network_state_us.connection, *p, mp_slot_update_channel_us, 0x20, &s);
                    *p = -1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0069DD30 */
