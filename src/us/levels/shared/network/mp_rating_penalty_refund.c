#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/hero.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0066FAB0 */


extern struct MpNetworkState mp_network_state_us;
extern f32 mp_rating_penalty_us[];
extern struct MpMatchSettings *D_001D5F30_sda_0066FAB0;
extern s32 net_rating_index_us(s32);
extern void net_request_player_report_us(void);

/* When both flags are set, clears the pending one, adds the amount in `mp_rating_penalty_us` to the slot chosen
 * by `net_rating_index_us`, and calls `net_request_player_report_us`. */
void mp_rating_penalty_refund_us(void) {
    struct MpNetworkState *p = &mp_network_state_us;
    if (p->unk_BD != 0) {
        if (p->unk_BC != 0) {
            s32 i = net_rating_index_us(*(s32 *)&D_001D5F30_sda_0066FAB0->mode);
            p->unk_BC = 0;
            p->rating_a[i] += mp_rating_penalty_us[0];
            net_request_player_report_us();
        }
    }
}
/* localdecomp:end func_L39_0066FAB0 */
