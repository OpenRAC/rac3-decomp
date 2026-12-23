#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00669C50 */
typedef struct {
    u8 reserved0[8];
    s32 field8;
    u8 reservedC[0x11C];
    s32 field128;
} NetHeirState;

extern NetHeirState mp_network_state_us;
extern void *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, s32, void *);

/* Fetches a free entry from `net_msg_alloc` and, if there is one, fills its first word with the
 * result of `net_msg_header_us`(6, object, ...) using two fields of the global `mp_network_state_us`. */
void unit_send_ownership_us(void *object) {
    void *entry = net_msg_alloc();
    if (entry != 0) {
        *(s32 *)entry = net_msg_header_us(6, object, mp_network_state_us.field128,
                                          mp_network_state_us.field8, entry);
    }
}
/* localdecomp:end func_L39_00669C50 */
