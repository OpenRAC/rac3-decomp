#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 peer_codec_start_tick;
extern u32 peer_clock(void);

/* localdecomp:start peer_start_codec_timer */
/* peer_start_codec_timer: Save the starting tick for one media operation. */
void peer_start_codec_timer(void) {
    peer_codec_start_tick = peer_clock();
}
/* localdecomp:end peer_start_codec_timer */

/* localdecomp:start peer_codec_elapsed */
/* peer_codec_elapsed: Return the tick difference since the last codec timer start. */
u32 peer_codec_elapsed(void) {
    return peer_clock() - peer_codec_start_tick;
}
/* localdecomp:end peer_codec_elapsed */

/* localdecomp:start peer_count_encode */
/* peer_count_encode: Add rawBytes and elapsed ticks to the encoder totals in stats. */
void peer_count_encode(u32 *stats, u32 rawBytes, u32 elapsed) {
    stats[12] += elapsed;
    stats[10] += rawBytes;
}
/* localdecomp:end peer_count_encode */

/* localdecomp:start peer_count_decode */
/* peer_count_decode: Add rawBytes and elapsed ticks to the decoder totals in stats. */
void peer_count_decode(u32 *stats, u32 rawBytes, u32 elapsed) {
    stats[13] += elapsed;
    stats[11] += rawBytes;
}
/* localdecomp:end peer_count_decode */

typedef struct {
    u8 pad00[0x18];
    s32 codecId;
    u8 pad1c[0x840 - 0x1C];
    void *resource;
    void *component;
    void *stream;
} PeerAudioQueue;

extern u32 peer_media_flags(const u32 *session);
extern s32 peer_read_audio(void *source, s32 *size, void *buffer, u32 capacity);
extern s32 peer_decode_audio(void *ctx, void *packet, s32 size, void *buffer, s32 length);
extern u32 peer_get_media_pool(const u32 *);
extern void peer_return_audio_queue(u32, void *);
extern void peer_mark_media(u32 *session, u32 mask);
extern void peer_unmark_media(u32 *session, u32 mask);

/* The resource interface D_001A1B88 points at. */
typedef struct {
    s32 (*send)(s32, s32, s32, s32, s32, void *);
    s32 (*submit)(s32, s32, s32, s32, s32, u8 *);
    u8 pad08[8];
    void *(*open)(s32, s32);
    u8 pad14[4];
    s32 (*commit)(s32, s32, s32, void *);
} ResourceApi_00175C18;

extern ResourceApi_00175C18 *dme_image_api;

/* localdecomp:start peer_encode_image */
typedef struct ImageEncoder_175B60 {
    u8 pad00[0x38];
    s32 frames;
    u8 pad3C[4];
    s32 elapsed;
    u8 pad44[0xC];
    s32 (*poll)(struct ImageEncoder_175B60 *, s32, s32, s32);
    u8 pad54[0x44];
    s32 ready;
    s32 source;
    s32 format;
    s32 luma;
    s32 chromaU;
    s32 chromaV;
} ImageEncoder_175B60;


/* peer_encode_image: Poll stream for three image planes and encode them into data. Return the
 * encoder result or 0 when no frame is ready. */
s32 peer_encode_image(ImageEncoder_175B60 *stream, void *data, s32 capacity) {
    s32 result;

    result = 0;
    if (stream->poll != 0 && stream->poll(stream, stream->luma, stream->chromaU, stream->chromaV) > 0 && stream->ready > 0) {
        peer_start_codec_timer();
        result = dme_image_api->send(stream->source, stream->format, stream->luma, stream->chromaU, stream->chromaV, data);
        stream->elapsed += peer_codec_elapsed();
        stream->frames++;
    }
    return result;
}
/* localdecomp:end peer_encode_image */
/* localdecomp:start peer_decode_image */
typedef struct ImageDecoder_175C18 {
    u8 pad00[0x3C];
    s32 frames;
    u8 pad40[4];
    s32 elapsed;
    u8 pad48[0xC];
    s32 (*deliver)(struct ImageDecoder_175C18 *, s32, void *);
    u8 pad58[0x44];
    s32 source;
    s32 format;
    u8 padA4[0xC];
    s32 luma;
    s32 chromaU;
    s32 chromaV;
} ImageDecoder_175C18;

typedef struct {
    u8 pad00[0x34];
    s32 tag;
    u8 pad38[0x840 - 0x38];
    void *resource;
    void *component;
    u8 pad848[0x10];
    s32 pending;
    u8 *pendingData;
} Channel_00175C18;

extern s32 peer_read_image(); /* defined with ImageRing_17C948 * in 17C948.c */

/* peer_decode_image: Take a pending or queued frame from channel and deliver it through stream
 * after decoding. Return 0 even if no frame is ready. */
s32 peer_decode_image(ImageDecoder_175C18 *stream, Channel_00175C18 *channel) {
    u8 buffer[0x7E00];
    s32 frameReady;
    u8 *data;

    frameReady = channel->pending;
    data = channel->pendingData;
    if (frameReady != 0) {
        channel->pending = 0;
    } else if (channel->component != 0) {
        data = buffer;
        frameReady = peer_read_image(channel->component, buffer, sizeof(buffer));
    }
    if (frameReady == 0) {
        return 0;
    }
    if (stream->deliver != 0) {
        if (channel->resource == 0) {
            channel->resource = dme_image_api->open(stream->source, stream->format);
        }
        peer_start_codec_timer();
        dme_image_api->submit(stream->source, stream->format, stream->luma, stream->chromaU, stream->chromaV, data);
        stream->elapsed += peer_codec_elapsed();
        stream->frames++;
        dme_image_api->commit(stream->luma, stream->chromaU, stream->chromaV, channel->resource);
        stream->deliver(stream, channel->tag, channel->resource);
    }
    return 0;
}
/* localdecomp:end peer_decode_image */
/* localdecomp:start peer_drain_audio */
/* peer_drain_audio: Drain queued audio from packet through the decoder for peer. Return the total
 * decoded bytes and release a finished stream. */
s32 peer_drain_audio(void *peer, PeerAudioQueue *packet) {
    u8 buffer[0x800];
    s32 codecId;
    s32 total = 0;
    u32 flags = peer_media_flags((u32 *)packet);
    s32 bytesRead;
    s32 chunkBytes;

    if (flags & 0x2000) {
        bytesRead = 0;
        codecId = 0;
        do {
            chunkBytes = peer_read_audio(packet->stream, &codecId, buffer, sizeof(buffer));
            bytesRead += chunkBytes;
            if (bytesRead != 0 && chunkBytes == 0) {
                break;
            }
            total += peer_decode_audio(peer, packet, codecId, buffer, chunkBytes);
        } while (chunkBytes != 0);
        /* Without a continuing stream, mark the decoder for a final flush. */
        if (!(flags & 0x4000)) {
            peer_return_audio_queue(peer_get_media_pool(peer), packet->stream);
            packet->stream = 0;
            peer_mark_media((u32 *)packet, 0x1000);
        }
        peer_unmark_media((u32 *)packet, 0x2000);
    } else if (flags & 0x1000) {
        peer_decode_audio(peer, packet, packet->codecId, buffer, 0);
    }
    return total;
}
/* localdecomp:end peer_drain_audio */

extern s32 peer_encode_image(ImageEncoder_175B60 *, void *, s32);
extern void peer_send_image_packet(void *peer, u8 *data, s32 size);

/* localdecomp:start peer_send_image */
/* peer_send_image: Encode one frame from peer and send it only when the encoder produced data. */
void peer_send_image(void *peer) {
    u8 data[0x7E00];
    s32 size = peer_encode_image(peer, data, sizeof(data));

    if (size > 0) {
        peer_send_image_packet(peer, data, size);
    }
}
/* localdecomp:end peer_send_image */

typedef struct {
    u8 pad00[0x74];
    void *channelOptions;
    u8 pad78[0x18];
    void *streamType;
    void *channelState;
    u8 pad98[0x24];
    void *connectState;
    u8 padC0[0x14];
    void *asyncConnect;
} PeerStorage_175EA8;
extern s32 dme_heap_calloc(void *, unsigned long);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start peer_allocate_state */
/* peer_allocate_state: Allocate and zero the peer state. Return its address or null. */
void *peer_allocate_state(void) {
    PeerStorage_175EA8 *peer = 0;

    dme_heap_calloc(&peer, sizeof(PeerStorage_175EA8));
    if (peer != 0) {
        func_0011D534(peer, 0, sizeof(PeerStorage_175EA8));
        peer->streamType = 0;
        peer->channelState = 0;
        peer->connectState = 0;
        peer->asyncConnect = 0;
        peer->channelOptions = 0;
    }
    return peer;
}
/* localdecomp:end peer_allocate_state */

extern void peer_return_codec(u32, void *);
extern void peer_free_state(PeerState *);

/* localdecomp:start peer_destroy_state */
/* peer_destroy_state: Release the active binding in state before tearing down the peer and its
 * channels. */
void peer_destroy_state(u32 *state) {
    if (state[24]) {
        peer_return_codec(state[23], (void *)state[24]);
        state[24] = 0;
        state[36] = 0;
    }
    peer_free_state((PeerState *)state);
}
/* localdecomp:end peer_destroy_state */
