#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0066D9A8 (src/levels/shared/L39_0066D938.c) */
/* localdecomp:start func_L39_0066B0A0 */
extern s32 guber_type7_accept_event(void *, s32, s32);
extern void guber_owned_remove(void *);
extern s32 net_client_index_us[];

/* If `guber_type7_accept_event` accepts the arguments, stores a1 in byte 0x50, calls `guber_owned_remove` when
 * the entry matches the current id, and resets its two id fields to -1. */
void guber_type7_lose_control_us(u8 *obj, u8 a1, u8 a2) {
    if (guber_type7_accept_event(obj, a1, a2) != 0) {
        obj[0x50] = a1;
        if (*(s32 *)(obj + 0x34) == net_client_index_us[0]) {
            guber_owned_remove(obj);
        }
        *(s32 *)(obj + 0x34) = -1;
        *(s32 *)(obj + 4) = -1;
    }
}
/* localdecomp:end func_L39_0066B0A0 */
