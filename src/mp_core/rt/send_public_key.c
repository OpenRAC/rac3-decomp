#include "common.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_send_public_key(void *);
extern s32 rt_send_connect_request(TransportConnection *);
/* --- end of declarations from other files --- */

extern s32 dme_get_key(s32, u8 *);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* localdecomp:start rt_send_public_key */
/* rt_send_public_key: Queue the 64-byte public key from slot zero on this session as RT type
 * 18. Return the queue status. */
s32 rt_send_public_key(void *session) {
    u8 key[64];

    dme_get_key(0, key);
    return rt_queue_frame(session, 18, 0xFFFF, key, sizeof(key), 1);
}
/* localdecomp:end rt_send_public_key */

/* localdecomp:start rt_send_connect_request */
/* The connection as the hello sender reads it. */
typedef struct {
    u32 id;
    u32 mode;
    u8 pad08[0x10];
    u16 worldId;
    u8 pad1a[0x1A];
    u8 *extra;
    u32 extraSize;
    u8 pad3c[0x3C];
    TransportStatus *session;
} ConnectRequestSource;

/* DmeHandshakeApi (structs/mp_dme_item.h) with the signer at 0x48 and the key reader at 0x78. */
typedef struct {
    u8 pad00[0x48];
    s32 (*sign)(u32, s32, u8 *, u8 *, u8 *);
    u8 pad4c[0x78 - 0x4C];
    void (*keys)(u8 *, u8 *);
} ConnectSignatureApi;

extern ConnectSignatureApi *dme_client_api;
extern s32 rt_connect_request_size(s32);
extern s32 dme_heap_calloc(void *, unsigned long);
extern s32 dme_heap_free(void *);
extern void rt_write_version(u8 *major, u8 *minor, u8 *revision);
extern s32 dme_write_le16(u8 *dst, u16 value);
extern s32 dme_write_le32(u8 *dst, u32 value);
extern s32 dme_application_id(void);
extern s32 rt_has_server_key(u32);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 rt_queue_frame(void *, s32, s32, const void *, u32, s32);

/* rt_send_connect_request: Build a TCP connect request from the connection's version, world,
 * application, signature and extra data. Return zero or a mode, allocation, signing or send
 * error. */
s32 rt_send_connect_request(TransportConnection *connection) {
    ConnectRequestSource *source = (ConnectRequestSource *)connection;
    u8 key[0x40];
    u8 nonce[0x40];
    u8 version[3];
    u8 signature[0x40];
    u8 *buffer = 0;
    /* FAKEMATCH: register pin: retail keeps extra in $s6 and size in $s5 (gcc swaps them) */
    register u8 *extra __asm__("$22") = source->extra;
    u32 extraSize = source->extraSize;
    u32 size;
    u8 *cursor;
    s32 result = 0;

    if (source->mode >= 2) {
        return 2;
    }
    size = rt_connect_request_size(extraSize);
    if (dme_heap_calloc(&buffer, size) != 0) {
        return 8;
    }
    cursor = buffer;
    rt_write_version(&version[0], &version[1], &version[2]);
    cursor[0] = version[0];
    cursor[1] = version[1];
    cursor[2] = version[2];
    cursor += 3;
    dme_write_le16(cursor, source->worldId);
    cursor += 2;
    dme_write_le32(cursor, dme_application_id());
    cursor += 4;
    if (rt_has_server_key(source->id)) {
        if (dme_client_api) {
            dme_client_api->keys(key, nonce);
        }
        result = dme_client_api->sign(source->id & 0x7FFFFFFF, 0xFFFF, key, nonce, signature) ? 0x1B : 0;
        func_0011D380(cursor, signature, 0x40);
    } else {
        func_0011D534(cursor, 0, 0x40);
    }
    cursor += 0x40;
    if (extra && extraSize) {
        func_0011D380(cursor, extra, extraSize);
    }
    /* Type 0 asks for TCP alone. Type 0x15 also requests UDP. */
    if (!result) {
        result = rt_queue_frame(source->session, source->mode ? 0x15 : 0, 0xFFFF, buffer, size, 1);
    }
    if (buffer) {
        dme_heap_free(&buffer);
    }
    return result;
}
/* localdecomp:end rt_send_connect_request */

/* localdecomp:start rt_connect_request_size */
/* rt_connect_request_size: Return the 73-byte fixed TCP connect body size plus the supplied
 * extra byte count. */
s32 rt_connect_request_size(s32 extraBytes) {
    return extraBytes + 73;
}
/* localdecomp:end rt_connect_request_size */

/* localdecomp:start rt_udp_hello_size */
/* rt_udp_hello_size: Return the fixed 29-byte body length used for an auxiliary UDP hello. */
s32 rt_udp_hello_size(void) {
    return 29;
}
/* localdecomp:end rt_udp_hello_size */
