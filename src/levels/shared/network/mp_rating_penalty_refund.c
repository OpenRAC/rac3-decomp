#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_rating_penalty_refund.h"
#include "structs/globals_network.h"
#include "structs/globals_vehicles.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00672400 */


extern struct MpNetworkState mp_network_state;
extern f32 mp_rating_penalty[];
extern struct MpMatchSettings *mp_staging_match_settings;
extern s32 net_rating_index(s32);
extern void net_request_player_report(void);

/* If the match is rated and a penalty is pending, adds it back to the rating and requests a
   report. */
void mp_rating_penalty_refund(void) {
    struct MpNetworkState *net = &mp_network_state;
    if (net->unk_BD != 0) {
        if (net->unk_BC != 0) {
            s32 rating_index = net_rating_index(mp_staging_match_settings->mode);
            net->unk_BC = 0;
            net->rating_a[rating_index] += mp_rating_penalty[0];
            net_request_player_report();
        }
    }
}
/* localdecomp:end func_L39_00672400 */
