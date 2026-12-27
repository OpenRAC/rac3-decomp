#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004C1F40 */
typedef struct Ssl2SessionKey {
    u8 pad0[0x10];
    u32 len;
    u8 data[1];
} Ssl2SessionKey;

typedef struct Ssl2KeyMaterialState {
    u8 pad0[0x6C];
    u32 challenge_len;
    u8 challenge[0x90 - 0x70];
    u32 conn_id_len;
    u8 conn_id[0xA4 - 0x94];
    u32 total;
    u8 key_material[1];
} Ssl2KeyMaterialState;

typedef struct Ssl2KeyMaterialConnection {
    u8 pad0[0x50];
    Ssl2KeyMaterialState *ssl2;
    u8 pad54[0xB0 - 0x54];
    Ssl2SessionKey *session;
} Ssl2KeyMaterialConnection;

extern void *evp_md_ctx_new(void);
extern s32 evp_md5(void);
extern void evp_digest_init(void *, s32);
extern u32 evp_md_ctx_size(void *);
extern void evp_digest_update(void *, void *, u32);
extern void evp_digest_final(void *, void *, void *);
extern void evp_md_ctx_free(void *);

typedef struct Ssl2KeyMaterialScratch {
    u8 counter;
    u32 out[3];
} Ssl2KeyMaterialScratch;

/*
 * Fill the SSLv2 key material of ssl in digest-sized blocks using the session secret and both
 * hello values.
 */
void ssl2_generate_key_material(Ssl2KeyMaterialConnection *ssl) {
    Ssl2KeyMaterialScratch scratch;
    void *ctx;
    u32 step;
    u32 generated;
    u8 *cursor;

    scratch.counter = '0';
    generated = 0;
    ctx = evp_md_ctx_new();
    evp_digest_init(ctx, evp_md5());
    step = evp_md_ctx_size(ctx);
    cursor = ssl->ssl2->key_material;
    while (generated < ssl->ssl2->total) {
        evp_digest_init(ctx, 0);
        generated += step;
        evp_digest_update(ctx, ssl->session->data, ssl->session->len);
        evp_digest_update(ctx, &scratch.counter, 1);
        scratch.counter++;
        evp_digest_update(ctx, ssl->ssl2->challenge, ssl->ssl2->challenge_len);
        evp_digest_update(ctx, ssl->ssl2->conn_id, ssl->ssl2->conn_id_len);
        evp_digest_final(ctx, cursor, scratch.out);
        cursor += step;
    }
    evp_md_ctx_free(ctx);
}
/* localdecomp:end func_L39_004C1F40 */

/* localdecomp:start func_L39_004C2068 */

extern char *CRYPTO_malloc(void);
extern int ssl2_grow_read_buffer(void *, int);
typedef struct Ssl2RecordBuffers {
    /* 0x00 */ int pad[12];
    /* 0x30 */ int read_buffer;
    /* 0x34 */ void *write_buffer;
} Ssl2RecordBuffers;
typedef struct Ssl2SetupConnection {
    /* 0x000 */ char pad[80];
    /* 0x050 */ Ssl2RecordBuffers *ssl2;
    /* 0x054 */ char pad2[188];
    /* 0x110 */ unsigned int write_size;
    /* 0x114 */ int read_size;
} Ssl2SetupConnection;

/* Ensure ssl has both SSLv2 record buffers. Return 1 on success or zero. */
int ssl2_setup_buffers(Ssl2SetupConnection *ssl)
{
    void *write_buffer;
    unsigned int size;
    if (ssl->ssl2->read_buffer == 0 && ssl2_grow_read_buffer(ssl, ssl->read_size) == 0) goto fail;
    if (ssl->ssl2->write_buffer) goto success;
    size = ssl->write_size;
    if (size - 1 > 0x8000) { ssl->write_size = 0x8001; size = 0x8001; }
    write_buffer = ((void *(*)(unsigned int))CRYPTO_malloc)(size);
    if (!write_buffer) goto fail;
    ssl->ssl2->write_buffer = write_buffer;
success:
    return 1;
fail:
    ERR_put_error(20, 219, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C2068 */

/* localdecomp:start func_L39_004C2118 */
extern void *crypto_realloc(void *, s32, s32);
typedef struct Ssl2GrowReadState {
    /* 0x00 */ char pad[48];
    /* 0x30 */ char *buf;
} Ssl2GrowReadState;
typedef struct Ssl2GrowReadConnection {
    /* 0x000 */ char pad[72];
    /* 0x048 */ char *cur;
    /* 0x04C */ char pad2[4];
    /* 0x050 */ Ssl2GrowReadState *inner;
    /* 0x054 */ char pad3[192];
    /* 0x114 */ s32 cap;
} Ssl2GrowReadConnection;

/*
 * Grow the read buffer of connection to size while preserving the packet offset. Return 1 or zero
 * on failure.
 */
int ssl2_grow_read_buffer(void *connection, int size)
{
    Ssl2GrowReadConnection *ssl = connection;
    s32 offset;
    char *buf;

    if (size <= 0) {
        size = 0x8001;
    }
    if (ssl->cap < size || ssl->inner->buf == 0) {
        buf = ssl->inner->buf;
        offset = ssl->cur - buf;
        if (buf != 0) {
            buf = crypto_realloc(buf, size, ssl->cap);
        } else {
            buf = ((char *(*)(s32))CRYPTO_malloc)(size);
        }
        if (buf == 0) goto err;
        ssl->inner->buf = buf;
        ssl->cur = buf + offset;
        ssl->cap = size;
    }
    return 1;
err:
    ERR_put_error(20, 218, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C2118 */

/* localdecomp:start func_L39_004C21E0 */
typedef struct Ssl3SetupState {
    u8 pad0[0x94];
    char *rbuf;
    u8 pad98[0xAC - 0x98];
    char *wbuf;
    u32 wlen;
} Ssl3SetupState;
typedef struct Ssl3SetupConnection {
    u8 pad0[0x48];
    char *packet;
    u8 pad4C[0x54 - 0x4C];
    Ssl3SetupState *s3;
    u8 pad58[0x110 - 0x58];
    u32 len;
    s32 rlen;
} Ssl3SetupConnection;
struct Ssl3GrowReadConnection;
extern int ssl3_grow_read_buffer(struct Ssl3GrowReadConnection *, int);

/*
 * Allocate record buffers for ssl and reserve space for the record overhead. Return 1 or zero on
 * failure.
 */
s32 ssl3_setup_buffers(Ssl3SetupConnection *ssl) {
    char *write_buffer;
    u32 len;
    u32 size;

    if (ssl->s3->rbuf == 0 && ssl3_grow_read_buffer((struct Ssl3GrowReadConnection *)ssl, ssl->rlen) == 0) goto err;
    if (ssl->s3->wbuf == 0) {
        len = ssl->len;
        if (len - 1 >= 0x4000) {
            ssl->len = 0x4000;
            len = 0x4000;
        }
        /* Allow room for the record header, authentication and padding. */
        size = len + 0x39;
        write_buffer = ((char *(*)(u32))CRYPTO_malloc)(size);
        if (write_buffer == 0) goto err;
        ssl->s3->wbuf = write_buffer;
        ssl->s3->wlen = size;
    }
    ssl->packet = ssl->s3->rbuf;
    return 1;
err:
    ERR_put_error(20, 157, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C21E0 */

/* localdecomp:start func_L39_004C22B0 */
typedef struct Ssl3ReadBufferState {
    /* 0x00 */ char pad[0x94];
    /* 0x94 */ char *buf;
    /* 0x98 */ s32 size;
} Ssl3ReadBufferState;
typedef struct Ssl3GrowReadConnection {
    /* 0x000 */ char pad[0x48];
    /* 0x048 */ char *cur;
    /* 0x04C */ char pad2[8];
    /* 0x054 */ Ssl3ReadBufferState *inner;
    /* 0x058 */ char pad3[0x114 - 0x58];
    /* 0x114 */ s32 cap;
} Ssl3GrowReadConnection;

/*
 * Grow the SSLv3 read buffer to size and relocate the packet cursor. Return 1 on success or zero.
 */
int ssl3_grow_read_buffer(Ssl3GrowReadConnection *ssl, int size)
{
    s32 offset = 0;
    s32 adjust = 0;
    char *buf;
    char *cur;

    if (size <= 0) {
        size = 0x4805;
    }
    if (ssl->cap < size || ssl->inner->buf == 0) {
        cur = ssl->cur;
        buf = ssl->inner->buf;
        if (cur != 0 && buf != 0) {
            offset = cur - buf;
            adjust = 1;
        }
        if (buf != 0) {
            buf = crypto_realloc(buf, size, ssl->inner->size);
        } else {
            buf = ((char *(*)(s32))CRYPTO_malloc)(size);
        }
        if (buf == 0) return 0;
        ssl->inner->buf = buf;
        ssl->cap = size;
        ssl->inner->size = size;
        if (adjust) {
            ssl->cur = ssl->inner->buf + offset;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004C22B0 */

/* localdecomp:start func_L39_004C23A0 */
typedef struct Ssl3HandshakeDigests {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ s32 md5_ctx;
    /* 0xFC */ s32 sha1_ctx;
} Ssl3HandshakeDigests;
typedef struct Ssl3DigestTypes {
    /* 0x000 */ u8 unk_00[0x104];
    /* 0x104 */ s32 md5;
    /* 0x108 */ s32 sha1;
} Ssl3DigestTypes;
typedef struct Ssl3InitDigestConnection {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ Ssl3HandshakeDigests *ssl3;
    /* 0x58 */ u8 unk_58[0xDC - 0x58];
    /* 0xDC */ Ssl3DigestTypes *context;
} Ssl3InitDigestConnection;

/* Initialize both handshake digests for ssl. Return 1 if both succeed or zero. */
s32 ssl3_init_finished_hashes(Ssl3InitDigestConnection *ssl) {
    if (((s32 (*)(s32, s32))evp_digest_init)(ssl->ssl3->md5_ctx, ssl->context->md5) == 0) {
        return 0;
    }
    return ((s32 (*)(s32, s32))evp_digest_init)(ssl->ssl3->sha1_ctx, ssl->context->sha1) != 0;
}
/* localdecomp:end func_L39_004C23A0 */

/* localdecomp:start func_L39_004C23F8 */
typedef struct Ssl3UpdateDigests {
    /* 0x00 */ u8 unk_00[0xF8];
    /* 0xF8 */ void *md5_ctx;
    /* 0xFC */ void *sha1_ctx;
} Ssl3UpdateDigests;
typedef struct Ssl3UpdateDigestConnection {
    /* 0x00 */ u8 unk_00[0x54];
    /* 0x54 */ Ssl3UpdateDigests *ssl3;
} Ssl3UpdateDigestConnection;

/* Include length bytes from data in both handshake digests for ssl. */
void ssl3_update_finished_hashes(Ssl3UpdateDigestConnection *ssl, void *data, u32 length) {
    evp_digest_update(ssl->ssl3->md5_ctx, data, length);
    evp_digest_update(ssl->ssl3->sha1_ctx, data, length);
}
/* localdecomp:end func_L39_004C23F8 */

/* localdecomp:start func_L39_004C2450 */
/* Return the SSLv3 session timeout of two hours. */
s32 ssl3_default_timeout(void) {
    return 7200;
}
/* localdecomp:end func_L39_004C2450 */
