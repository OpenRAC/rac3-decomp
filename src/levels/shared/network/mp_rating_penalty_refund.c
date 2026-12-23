#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/mp_rating_penalty_refund.h"

/* localdecomp:start func_L39_00672400 */
typedef struct {
    u8 pad0[0x88];
    f32 f88[4];
    u8 pad98[0xBC - 0x98];
    u8 bBC;
    u8 bBD;
} MpRefundNetState;

typedef struct {
    u8 pad0[0x180];
    s32 f180;
} MpRefundGameRules;

extern MpRefundNetState mp_network_state;
extern f32 mp_rating_penalty[];
extern MpRefundGameRules *mp_staging_match_roster;
extern s32 net_rating_index(s32);
extern void net_request_player_report(void);

/* If the match is rated and a penalty is pending, adds it back to the rating and requests a
   report. */
void mp_rating_penalty_refund(void) {
    MpRefundNetState *net = &mp_network_state;
    if (net->bBD != 0) {
        if (net->bBC != 0) {
            s32 rating_index = net_rating_index(mp_staging_match_roster->f180);
            net->bBC = 0;
            net->f88[rating_index] += mp_rating_penalty[0];
            net_request_player_report();
        }
    }
}
/* localdecomp:end func_L39_00672400 */
