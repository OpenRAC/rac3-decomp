#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0066C808.c, which this file was cut from */
typedef struct {
    char pad0[0x44];
    union {
        u8 b;
        s32 w;
    } team;
    char pad48[0x50 - 0x48];
    u8 unk50;
} Obj;

/* localdecomp:start func_L39_0066D938 */
typedef struct {
    s32 pad0;
    s32 owner;
    u8 pad8[0x2C];
    s32 held_by;
    u8 pad38[0x18];
    u8 sequence;
} ControlledGuber;
typedef struct {
    s32 pad[2];
    s32 f8;
} ControlGrantNetState;
extern void guber_owned_add(ControlledGuber *, s32);
extern ControlGrantNetState mp_network_state;

/* Handles a control grant: if the event is current, records its sequence and, if not already
   holding it, makes this console the guber's owner. */
void guber_type7_gain_control(ControlledGuber *guber, u8 sequence, u8 sender) {
    if (guber_type7_accept_event((Obj *)guber, sequence, sender) != 0) {
        guber->sequence = sequence;
        if (guber->held_by != mp_network_state.f8) {
            guber->held_by = mp_network_state.f8;
            guber->owner = mp_network_state.f8;
            guber_owned_add(guber, 0);
        }
    }
}
/* localdecomp:end func_L39_0066D938 */

/* localdecomp:start func_L39_0066D9A8 */
extern void guber_owned_remove(s32 *);

/* Handles a control release: if the event is current, drops this console's ownership of the
   guber. */
void guber_type7_lose_control(Obj *guber, u8 sequence, u8 sender) {
    if (guber_type7_accept_event(guber, sequence, sender)) {
        guber->unk50 = sequence;
        if (*(s32 *)((u8 *)guber + 0x34) == mp_network_state.f8) {
            guber_owned_remove((s32 *)guber);
        }
        *(s32 *)((u8 *)guber + 0x34) = -1;
        *(s32 *)((u8 *)guber + 4) = -1;
    }
}
/* localdecomp:end func_L39_0066D9A8 */

/* localdecomp:start func_L39_0066DA10 */
extern s32 net_client_index[];
extern void guber_owned_remove(s32 *);
extern void guber_type7_send_grant(s32 *, s32, u8, u8);
/* Handles a hand-over: gives up this console's ownership of the guber if it holds it, then
   grants control to the new client. */
void guber_type7_hand_over(s32 *guber, s32 new_client, u8 sequence, u8 sender) {
    if (guber[13] == net_client_index[0]) {
        guber_owned_remove(guber);
    }
    guber_type7_send_grant(guber, new_client, sequence, sender);
    guber[13] = -1;
    guber[1] = -1;
}
/* localdecomp:end func_L39_0066DA10 */
