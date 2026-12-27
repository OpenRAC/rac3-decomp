#include "common.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"

/* localdecomp:start func_L40_003ED698 */
extern s32 net_time_us[];
extern struct MsgRecord *net_msg_alloc(void);
extern s32 net_msg_header_us(s32, void *, s32, void *, struct MsgRecord *);

/*
 * Writes a network message: gets a buffer from `net_msg_alloc`, fills it with
 * `net_msg_header_us`(4, ...), appends the word of the entity's data, and stores the total length
 * at the buffer start.
 */
void unit_net_send_value_us(void *object, void *context, struct Moby *entity) {
    struct SquadVars *state = entity->pvar;
    struct MsgRecord *buffer = net_msg_alloc();
    u8 *cursor;
    s32 offset;
    if (buffer != 0) {
        offset = net_msg_header_us(4, object, net_time_us[0] + 0x1F4, context, buffer);
        cursor = (u8 *)buffer + offset;
        *(s32 *)cursor = state->unk_26C;
        cursor += 4;
        buffer->msg = (s32)cursor - (s32)buffer;
    }
}
/* localdecomp:end func_L40_003ED698 */
