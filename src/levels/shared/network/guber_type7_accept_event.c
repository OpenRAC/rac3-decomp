#include "common.h"
#include "names/levels/shared.h"
#include "structs/network_types.h"

/* localdecomp:start func_L39_0066D888 */

extern s32 mp_client_present(s32);

/* Decides whether a type-7 control event is current: one from a different client that is present
   changes the deciding client and is accepted, one from the same client only if its sequence
   byte is newer, allowing for wrap-around. */
s32 guber_type7_accept_event(GuberType7GainControlView *guber, u8 sequence, u8 sender) {
    s32 accept = 0;
    s32 same_sender = 1;

    if (sender != guber->team.b) {
        same_sender = 0;
        if (mp_client_present(sender) != 0) {
            guber->team.w = sender;
            accept = 1;
        }
    }
    if (same_sender) {
        if (guber->sequence < sequence) {
            accept = 1;
        } else if (guber->sequence >= 193 && sequence <= 63) {
            accept = 1;
        }
    }
    return accept;
}
/* localdecomp:end func_L39_0066D888 */
