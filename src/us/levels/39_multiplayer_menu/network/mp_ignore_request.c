#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006D35D8 */
extern u16 mp_ignore_message_id_us[];
extern u8 net_forward_ignore_list_callback_us[];
extern s32 timer_ticks_us(void);
extern long divide_u64_us(s32, long);
extern s32 medius_send_ignore_list_us(void *, void *, s32);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);

/* If the object's first byte is nonzero, sets up a request (copies a 16-bit pattern, marks it used,
 * allocates a buffer) and starts it; returns 0 when the request fails, else 1. */
s32 mp_ignore_request_us(struct MpIgnoreRequestList *object) {
    u16 buffer[24];
    s32 result = 1;
    s32 value;

    if (object->list != 0) {
        buffer[0] = mp_ignore_message_id_us[0];
        object->unk_08 = result;
        value = timer_ticks_us();
        object->unk_0C = divide_u64_us(value, 0x24000);
        net_set_request_status_us(medius_send_ignore_list_us(buffer, net_forward_ignore_list_callback_us, 0));
        if (net_get_request_status_us() != 0) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006D35D8 */
