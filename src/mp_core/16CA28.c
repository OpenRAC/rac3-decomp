#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);
/* --- end of declarations from other files --- */

/* The message a transport peer is building at 0x80 of its state: the type,
 * the destination, the bytes held and the number of records. */
typedef struct {
    s32 type;
    s32 destination;
    u32 length;
    u32 count;
    u8 data[0x200];
} PendingMessage;

/* A transport peer's send state: whether a destination was recorded and
 * which one (0xFFFF everyone, 0xFFFE several), and the pending message. */
typedef struct {
    u8 pad00[0x40];
    s32 hasDestination;
    s32 destination;
    u8 pad48[0x38];
    PendingMessage message;
} SendState;

extern s32 func_0016E618(void *);
extern void *func_0011D380(void *dst, const void *src, u32 size);

/* localdecomp:start func_0016CA28 */
s32 func_0016CA28(void *handle, s32 type, s32 destination, const void *data, u32 size,
                  s32 track)
{
    SendState *state = handle;
    PendingMessage *message;
    s32 append;

    if (data == 0 && size != 0) {
        return 2;
    }
    if (size > 0x200) {
        return 2;
    }
    message = &state->message;
    if (message->count != 0) {
        append = 0;
        if ((u32)(type - 2) < 2 && message->type == type && message->destination == destination) {
            append = 1;
            if (message->length + size > 0x200) {
                append = 0;
            }
        }
    } else {
        append = 1;
    }
    if (!append) {
        s32 result = func_0016E618(state);
        if (result != 0) {
            return result;
        }
    }
    message->type = type;
    message->destination = destination;
    func_0011D380(message->data + message->length, data, size);
    message->length += size;
    message->count++;
    if ((u32)(type - 2) >= 2) {
        func_0016E618(state);
    }
    if (track) {
        if (state->hasDestination != 0) {
            if (state->destination == 0xFFFF) {
                state->destination = destination;
            } else if (state->destination != destination && destination != 0xFFFF) {
                state->destination = 0xFFFE;
            }
        } else {
            state->destination = destination;
        }
        state->hasDestination = 1;
    }
    return 0;
}
/* localdecomp:end func_0016CA28 */
