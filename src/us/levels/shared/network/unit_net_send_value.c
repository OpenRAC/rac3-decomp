#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_003ED698 */
extern s32 net_time_us[];
extern u8 *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, u8 *);

/* Writes a network message: gets a buffer from `net_msg_alloc`, fills it with
 * `net_msg_header_us`(4, ...), appends the word at +0x26C of the entity's data, and stores the total
 * length at the buffer start. */
void unit_net_send_value(void *object, void *context, u8 *entity) {
    u8 *state = *(u8 **)(entity + 0x68);
    u8 *buffer = net_msg_alloc();
    u8 *cursor;
    s32 offset;
    if (buffer != 0) {
        offset = net_msg_header_us(4, object, net_time_us[0] + 0x1F4, context, buffer);
        cursor = buffer + offset;
        *(s32 *)cursor = *(s32 *)(state + 0x26C);
        cursor += 4;
        *(s32 *)buffer = (s32)cursor - (s32)buffer;
    }
}
/* localdecomp:end func_L40_003ED698 */
