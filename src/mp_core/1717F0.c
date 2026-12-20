#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001717F0(s32 *, s32);
/* --- end of declarations from other files --- */

extern s32 func_00151B80(DmeRing *, u32 *);
extern ObjectSlot *func_0016F130(u32 index);

/* localdecomp:start func_001717F0 */
s32 func_001717F0(s32 *out, s32 id)
{
    u32 used = 0;
    ObjectSlot *slot;

    if (out == 0) {
        return 0x17;
    }
    *out = 0;
    slot = func_0016F130(id);
    if (slot == 0) {
        return 0x17;
    }
    if (slot->state != 2) {
        return 9;
    }
    if (slot->active != 0) {
        return 9;
    }
    if (&slot->buffer == 0) {
        return 9;
    }
    if (func_00151B80(&slot->buffer, &used) == 0) {
        *out = used;
        return 0;
    }
    return 9;
}
/* localdecomp:end func_001717F0 */
/* localdecomp:start func_00171878 */
/* ObjectSlot (structs/mp_dme_item.h) as the stream sender reads it. */
typedef struct {
    u8 state;
    u8 flags;
    u8 mode;
    u8 type;
    u8 active;
    u8 broadcast;
    u8 pad06[2];
    s32 target;
    s32 ownerId;
    u8 *data;
    u8 *end;
    u8 *read;
    s32 pending;
    s32 rate;
    u16 channel;
    u16 chunk;
    u32 sent;
    DmeRing buffer;
} Stream_00171878;

typedef struct {
    u8 pad[0xF5D0];
    s32 flags[256];
} EntryTable_00171878;

extern DmeConnection *D_001D8788;
extern EntryTable_00171878 *D_001A1B70;
extern DmeRuntime *D_001A1B38;
extern u8 D_001D84A0[];
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 index);
extern s32 func_0016F1E0(s32 *out, DmeConnection *connection);
extern s32 func_00151B00(DmeRing *, u32 *);
extern s32 func_001516A8(DmeRing *, u32);
extern s32 func_001519E8(DmeRing *, s32);
extern s32 func_00151638(DmeRing *);
extern void func_0014C228(void *);
extern s32 func_001715E8(u8 *dst, s32 id, s32 size);
extern s32 func_0014CE08(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void func_00171710(s32 target, s32 id);

/* Sends what each stream of this client has queued: at most its chunk size (and 255
 * bytes) a stream, once len * 1000 is below 1.02 times its rate times the time since its
 * last send. A stream with nothing queued and byte 4 set is closed (func_00171710). */
void func_00171878(void) {
    DmeConnection *session = D_001D8788;
    s32 owner = 0x100;
    u32 i;
    ClientInfo *info;
    Stream_00171878 *stream;
    u32 count;
    u32 len;
    u32 n;
    s32 id;
    s32 target;
    s32 elapsed;
    s32 size;

    if (session == 0) {
        return;
    }
    info = func_0014A490(session, session->index);
    if (info == 0) {
        return;
    }
    if (info->streamBase >= 0x800) {
        return;
    }
    if (func_0016F1E0(&owner, session) != 0) {
        return;
    }
    if ((u32)owner >= 0x100) {
        return;
    }
    for (i = 0; i < info->streamCount; i++) {
        id = i + info->streamBase;
        stream = (Stream_00171878 *)func_0016F130(id);
        if (stream == 0) {
            continue;
        }
        if (stream->state != 2) {
            continue;
        }
        target = stream->target;
        if (D_001A1B70->flags[stream->type] != 0 && session->index != owner && stream->broadcast) {
            target = owner;
        }
        if (&stream->buffer == 0) {
            continue;
        }
        count = 0;
        if (func_00151B00(&stream->buffer, &count) != 0) {
            continue;
        }
        if (count != 0) {
            elapsed = D_001A1B38->time - stream->sent;
            n = count;
            if (stream->chunk < n) {
                n = stream->chunk;
            }
            count = n < 256 ? n : 255;
            len = count;
            if ((double)(len * 1000) < (double)(stream->rate * elapsed) * 1.02) {
                size = func_001715E8(D_001D84A0, id, len);
                if (func_0014CE08(session, target, 14, size, D_001D84A0) == 0) {
                    stream->sent = D_001A1B38->time;
                    func_001516A8(&stream->buffer, count);
                    func_001519E8(&stream->buffer, 1);
                    func_0011D380(stream->data, stream->buffer.data, stream->buffer.capacity);
                }
            }
        } else if (stream->active) {
            func_0014C228(&stream->data);
            func_00151638(&stream->buffer);
            stream->data = 0;
            stream->state = 1;
            func_00171710(target, id);
        }
    }
}
/* localdecomp:end func_00171878 */
