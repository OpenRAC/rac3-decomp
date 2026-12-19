#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 D_001A30C4;
extern u32 func_0017C370(void);

/* localdecomp:start func_00175AD0 */
void func_00175AD0(void) {
    D_001A30C4 = func_0017C370();
}
/* localdecomp:end func_00175AD0 */

/* localdecomp:start func_00175AF8 */
u32 func_00175AF8(void) {
    return func_0017C370() - D_001A30C4;
}
/* localdecomp:end func_00175AF8 */

/* localdecomp:start func_00175B20 */
void func_00175B20(u32 *stats, u32 count, u32 bytes) {
    stats[12] += bytes;
    stats[10] += count;
}
/* localdecomp:end func_00175B20 */

/* localdecomp:start func_00175B40 */
void func_00175B40(u32 *stats, u32 count, u32 bytes) {
    stats[13] += bytes;
    stats[11] += count;
}
/* localdecomp:end func_00175B40 */

typedef struct {
    u8 pad00[0x18];
    s32 field18;
    u8 pad1c[0x840 - 0x1C];
    void *resource;
    void *component;
    void *stream;
} Packet_175D40;

extern u32 func_0017B4D8(const u32 *session);
extern s32 func_0017C748(void *source, s32 *size, void *buffer, u32 capacity);
extern s32 func_001773E0(void *ctx, void *packet, s32 size, void *buffer, s32 length);
extern u32 func_00175F58(const u32 *);
extern void func_0017C058(u32, void *);
extern void func_0017B4E0(u32 *session, u32 mask);
extern void func_0017B4F0(u32 *session, u32 mask);

/* The resource interface D_001A1B88 points at. */
typedef struct {
    s32 (*send)(s32, s32, s32, s32, s32, void *);
    s32 (*submit)(s32, s32, s32, s32, s32, u8 *);
    u8 pad08[8];
    void *(*open)(s32, s32);
    u8 pad14[4];
    s32 (*commit)(s32, s32, s32, void *);
} ResourceApi_00175C18;

extern ResourceApi_00175C18 *D_001A1B88;

/* localdecomp:start func_00175B60 */
typedef struct Stream_00175B60 {
    u8 pad00[0x38];
    s32 frames;
    u8 pad3C[4];
    s32 elapsed;
    u8 pad44[0xC];
    s32 (*poll)(struct Stream_00175B60 *, s32, s32, s32);
    u8 pad54[0x44];
    s32 ready;
    s32 source;
    s32 format;
    s32 x;
    s32 y;
    s32 z;
} Stream_00175B60;


s32 func_00175B60(Stream_00175B60 *stream, void *data) {
    s32 result;

    result = 0;
    if (stream->poll != 0 && stream->poll(stream, stream->x, stream->y, stream->z) > 0 && stream->ready > 0) {
        func_00175AD0();
        result = D_001A1B88->send(stream->source, stream->format, stream->x, stream->y, stream->z, data);
        stream->elapsed += func_00175AF8();
        stream->frames++;
    }
    return result;
}
/* localdecomp:end func_00175B60 */
/* localdecomp:start func_00175C18 */
typedef struct Stream_00175C18 {
    u8 pad00[0x3C];
    s32 frames;
    u8 pad40[4];
    s32 elapsed;
    u8 pad48[0xC];
    s32 (*deliver)(struct Stream_00175C18 *, s32, void *);
    u8 pad58[0x44];
    s32 source;
    s32 format;
    u8 padA4[0xC];
    s32 x;
    s32 y;
    s32 z;
} Stream_00175C18;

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

extern s32 func_0017CBE0(); /* defined with Ring_17C948 * in 17C948.c */

s32 func_00175C18(Stream_00175C18 *stream, Channel_00175C18 *channel) {
    u8 buffer[0x7E00];
    s32 ready;
    u8 *data;

    ready = channel->pending;
    data = channel->pendingData;
    if (ready != 0) {
        channel->pending = 0;
    } else if (channel->component != 0) {
        data = buffer;
        ready = func_0017CBE0(channel->component, buffer, sizeof(buffer));
    }
    if (ready == 0) {
        return 0;
    }
    if (stream->deliver != 0) {
        if (channel->resource == 0) {
            channel->resource = D_001A1B88->open(stream->source, stream->format);
        }
        func_00175AD0();
        D_001A1B88->submit(stream->source, stream->format, stream->x, stream->y, stream->z, data);
        stream->elapsed += func_00175AF8();
        stream->frames++;
        D_001A1B88->commit(stream->x, stream->y, stream->z, channel->resource);
        stream->deliver(stream, channel->tag, channel->resource);
    }
    return 0;
}
/* localdecomp:end func_00175C18 */
/* localdecomp:start func_00175D40 */
s32 func_00175D40(void *ctx, Packet_175D40 *packet) {
    u8 buffer[0x800];
    s32 size;
    s32 total = 0;
    u32 flags = func_0017B4D8((u32 *)packet);
    s32 sum;
    s32 n;

    if (flags & 0x2000) {
        sum = 0;
        size = 0;
        do {
            n = func_0017C748(packet->stream, &size, buffer, sizeof(buffer));
            sum += n;
            if (sum != 0 && n == 0) {
                break;
            }
            total += func_001773E0(ctx, packet, size, buffer, n);
        } while (n != 0);
        if (!(flags & 0x4000)) {
            func_0017C058(func_00175F58(ctx), packet->stream);
            packet->stream = 0;
            func_0017B4E0((u32 *)packet, 0x1000);
        }
        func_0017B4F0((u32 *)packet, 0x2000);
    } else if (flags & 0x1000) {
        func_001773E0(ctx, packet, packet->field18, buffer, 0);
    }
    return total;
}
/* localdecomp:end func_00175D40 */
