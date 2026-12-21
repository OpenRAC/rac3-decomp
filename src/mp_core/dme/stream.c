#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 dme_stream_free_space(s32 *, s32);
/* --- end of declarations from other files --- */

extern s32 dme_ring_free(DmeRing *, u32 *);
extern ObjectSlot *dme_get_stream_slot(u32 index);

/* localdecomp:start dme_stream_free_space */
/* dme_stream_free_space: Write the writable bytes of streamId to out. Return 0 on success, 23 for
 * a bad argument or 9 if the stream cannot accept data. */
s32 dme_stream_free_space(s32 *out, s32 streamId)
{
    u32 freeBytes = 0;
    ObjectSlot *slot;

    if (out == 0) {
        return 0x17;
    }
    *out = 0;
    slot = dme_get_stream_slot(streamId);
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
    if (dme_ring_free(&slot->buffer, &freeBytes) == 0) {
        *out = freeBytes;
        return 0;
    }
    return 9;
}
/* localdecomp:end dme_stream_free_space */
/* localdecomp:start dme_flush_streams */
/* ObjectSlot (structs/mp_dme_item.h) as the stream sender reads it. */
typedef struct {
    u8 state;
    u8 relayViaHost;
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
} OutgoingStream_171878;

typedef struct {
    u8 pad[0xF5D0];
    s32 relayViaHost[256];
} StreamRouteTable_171878;

extern DmeConnection *dme_session_connection;
extern StreamRouteTable_171878 *dme_session_api;
extern DmeRuntime *dme_runtime;
extern u8 dme_stream_packet_buffer[];
extern ClientInfo *dme_get_client_info(DmeConnection *connection, s32 index);
extern s32 dme_read_host_index(s32 *out, DmeConnection *connection);
extern s32 dme_ring_used(DmeRing *, u32 *);
extern s32 dme_ring_consume(DmeRing *, u32);
extern s32 dme_ring_normalize(DmeRing *, s32);
extern s32 dme_ring_destroy(DmeRing *);
extern void dme_free_slot(void *);
extern s32 dme_pack_stream_chunk(u8 *dst, s32 id, s32 size);
extern s32 dme_send_control(DmeConnection *connection, s32 target, s32 id, s32 size, void *data);
extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void dme_send_stream_close(s32 target, s32 id);

/* dme_flush_streams: Send one rate-limited chunk of up to 255 bytes per local stream. When a
 * stream marked for close drains, free its buffer and notify the target. */
void dme_flush_streams(void) {
    DmeConnection *session = dme_session_connection;
    s32 host = 0x100;
    u32 streamIndex;
    ClientInfo *info;
    OutgoingStream_171878 *stream;
    u32 count;
    u32 payloadBytes;
    u32 chunkBytes;
    s32 id;
    s32 target;
    s32 elapsed;
    s32 packetBytes;

    if (session == 0) {
        return;
    }
    info = dme_get_client_info(session, session->index);
    if (info == 0) {
        return;
    }
    if (info->streamBase >= 0x800) {
        return;
    }
    if (dme_read_host_index(&host, session) != 0) {
        return;
    }
    if ((u32)host >= 0x100) {
        return;
    }
    for (streamIndex = 0; streamIndex < info->streamCount; streamIndex++) {
        id = streamIndex + info->streamBase;
        stream = (OutgoingStream_171878 *)dme_get_stream_slot(id);
        if (stream == 0) {
            continue;
        }
        if (stream->state != 2) {
            continue;
        }
        target = stream->target;
        if (dme_session_api->relayViaHost[stream->type] != 0 && session->index != host && stream->broadcast) {
            target = host;
        }
        if (&stream->buffer == 0) {
            continue;
        }
        count = 0;
        if (dme_ring_used(&stream->buffer, &count) != 0) {
            continue;
        }
        if (count != 0) {
            elapsed = dme_runtime->time - stream->sent;
            chunkBytes = count;
            if (stream->chunk < chunkBytes) {
                chunkBytes = stream->chunk;
            }
            count = chunkBytes < 256 ? chunkBytes : 255;
            payloadBytes = count;
            /* Allow a two percent margin on the byte budget since the last send. */
            if ((double)(payloadBytes * 1000) < (double)(stream->rate * elapsed) * 1.02) {
                packetBytes = dme_pack_stream_chunk(dme_stream_packet_buffer, id, payloadBytes);
                if (dme_send_control(session, target, 14, packetBytes, dme_stream_packet_buffer) == 0) {
                    stream->sent = dme_runtime->time;
                    dme_ring_consume(&stream->buffer, count);
                    dme_ring_normalize(&stream->buffer, 1);
                    func_0011D380(stream->data, stream->buffer.data, stream->buffer.capacity);
                }
            }
        } else if (stream->active) {
            dme_free_slot(&stream->data);
            dme_ring_destroy(&stream->buffer);
            stream->data = 0;
            stream->state = 1;
            dme_send_stream_close(target, id);
        }
    }
}
/* localdecomp:end dme_flush_streams */
