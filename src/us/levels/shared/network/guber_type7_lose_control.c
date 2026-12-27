#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_network_records.h"

/* localdecomp:start func_L39_0066B0A0 */
extern s32 guber_type7_accept_event(void *, s32, s32);
extern void guber_owned_remove(void *);
extern s32 net_client_index_us[];

/* If `guber_type7_accept_event` accepts the arguments, stores a1 in byte 0x50, calls `guber_owned_remove` when
 * the entry matches the current id, and resets its two id fields to -1. */
void guber_type7_lose_control_us(struct GuberType7LoseRecord *obj, u8 a1, u8 a2) {
    if (guber_type7_accept_event(obj, a1, a2) != 0) {
        obj->unk_50 = a1;
        if (obj->unk_34 == net_client_index_us[0]) {
            guber_owned_remove(obj);
        }
        obj->unk_34 = -1;
        obj->unk_04 = -1;
    }
}
/* localdecomp:end func_L39_0066B0A0 */
