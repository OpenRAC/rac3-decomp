#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"


/* localdecomp:start func_L39_0066B030 */
typedef struct {
    s32 pad0;
    s32 owner;
    u8 pad8[0x2C];
    s32 held_by;
    u8 pad38[0x18];
    u8 sequence;
} ControlledGuber;
extern void guber_owned_add(ControlledGuber *, s32);
extern ControlGrantNetState mp_network_state_us;

/* If `guber_type7_accept_event` accepts the arguments, stores arg1 in the entry's byte 0x50; if the entry's
 * id differs from the current id, sets it and calls `guber_owned_add`. */
void guber_type7_gain_control_us(ControlledGuber *target, u8 sequence, u8 sender) {
    if (guber_type7_accept_event(target, sequence, sender) != 0) {
        target->sequence = sequence;
        if (target->held_by != mp_network_state_us.unk_08) {
            target->held_by = mp_network_state_us.unk_08;
            target->owner = mp_network_state_us.unk_08;
            guber_owned_add(target, 0);
        }
    }
}
/* localdecomp:end func_L39_0066B030 */
