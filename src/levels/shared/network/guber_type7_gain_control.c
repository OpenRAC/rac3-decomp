#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_network_records.h"
#include "structs/network_types.h"


/* localdecomp:start func_L39_0066D938 */
typedef struct {
    s32 pad0;
    s32 owner;
    u8 pad8[0x2C];
    s32 held_by;
    u8 pad38[0x18];
    u8 sequence;
} ControlledGuber;
extern void guber_owned_add(ControlledGuber *, s32);
extern ControlGrantNetState mp_network_state;

/* Handles a control grant: if the event is current, records its sequence and, if not already
   holding it, makes this console the guber's owner. */
void guber_type7_gain_control(ControlledGuber *guber, u8 sequence, u8 sender) {
    if (guber_type7_accept_event(guber, sequence, sender) != 0) {
        guber->sequence = sequence;
        if (guber->held_by != mp_network_state.unk_08) {
            guber->held_by = mp_network_state.unk_08;
            guber->owner = mp_network_state.unk_08;
            guber_owned_add(guber, 0);
        }
    }
}
/* localdecomp:end func_L39_0066D938 */

/* localdecomp:start func_L39_0066D9A8 */
extern void guber_owned_remove(struct GuberType7Record *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x2C];
    /* 0x34 */ s32 unk_34;
} GuberType7GainControlGuber;


/* Handles a control release: if the event is current, drops this console's ownership of the
   guber. */
void guber_type7_lose_control(GuberType7GainControlView *guber, u8 sequence, u8 sender) {
    if (guber_type7_accept_event(guber, sequence, sender)) {
        guber->sequence = sequence;
        if (((GuberType7GainControlGuber *)guber)->unk_34 == mp_network_state.unk_08) {
            guber_owned_remove(guber);
        }
        ((GuberType7GainControlGuber *)guber)->unk_34 = -1;
        ((GuberType7GainControlGuber *)guber)->unk_04 = -1;
    }
}
/* localdecomp:end func_L39_0066D9A8 */

/* localdecomp:start func_L39_0066DA10 */
extern s32 net_client_index[];
extern void guber_type7_send_grant(struct GuberType7Record *, s32, u8, u8);
/* Handles a hand-over: gives up this console's ownership of the guber if it holds it, then
   grants control to the new client. */
void guber_type7_hand_over(struct GuberType7Record *guber, s32 new_client, u8 sequence, u8 sender) {
    if (guber->unk_34 == net_client_index[0]) {
        guber_owned_remove(guber);
    }
    guber_type7_send_grant(guber, new_client, sequence, sender);
    guber->unk_34 = -1;
    guber->unk_04 = -1;
}
/* localdecomp:end func_L39_0066DA10 */
