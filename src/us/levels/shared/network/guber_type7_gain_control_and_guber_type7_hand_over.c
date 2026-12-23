#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066D938 (src/levels/shared/L39_0066D938.c) */
/* localdecomp:start func_L39_0066B108 */
extern u8 mp_network_state_us[];
extern void guber_owned_remove(void);
extern void guber_type7_send_grant(void *, s32, u8, u8);

/* Calls `guber_owned_remove` if the record's field 0x34 equals the global's field 8, forwards its
 * arguments to `guber_type7_send_grant`, then sets fields 0x34 and 4 to -1. */
void guber_type7_hand_over(u8 *s, s32 a1, u8 a2, u8 a3) {
    if (*(s32 *)(s + 0x34) == *(s32 *)(mp_network_state_us + 8)) {
        guber_owned_remove();
    }
    guber_type7_send_grant(s, a1, a2, a3);
    *(s32 *)(s + 0x34) = -1;
    *(s32 *)(s + 4) = -1;
}
/* localdecomp:end func_L39_0066B108 */
