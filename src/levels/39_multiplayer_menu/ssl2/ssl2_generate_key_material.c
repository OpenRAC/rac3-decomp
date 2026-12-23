#include "common.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004C1F40 */
typedef struct Ssl2GenerateKeyMaterialView_004C1F40 {
    u8 pad0[0x10];
    u32 len;
    u8 data[1];
} Ssl2GenerateKeyMaterialView_004C1F40;

typedef struct Ssl2GenerateKeyMaterialView2_004C1F40 {
    u8 pad0[0x6C];
    u32 challenge_len;
    u8 challenge[0x90 - 0x70];
    u32 conn_id_len;
    u8 conn_id[0xA4 - 0x94];
    u32 total;
    u8 key_material[1];
} Ssl2GenerateKeyMaterialView2_004C1F40;

typedef struct Ssl2GenerateKeyMaterialView3_004C1F40 {
    u8 pad0[0x50];
    Ssl2GenerateKeyMaterialView2_004C1F40 *ssl2;
    u8 pad54[0xB0 - 0x54];
    Ssl2GenerateKeyMaterialView_004C1F40 *session;
} Ssl2GenerateKeyMaterialView3_004C1F40;

extern void *func_L39_004DE940(void);
extern s32 func_L39_004DF698(void);
extern void func_L39_004DD690(void *, s32);
extern u32 func_L39_004DE8E8(void *);
extern void func_L39_004DD778(void *, void *, u32);
extern void func_L39_004DD7A8(void *, void *, void *);
extern void func_L39_004DE9B8(void *);

typedef struct Ssl2GenerateKeyMaterialView4_004C1F40 {
    u8 c;
    u32 out[3];
} Ssl2GenerateKeyMaterialView4_004C1F40;

/* ssl2_generate_key_material: Fill the SSLv2 key material of ssl in digest-sized blocks using
 * the session secret and both hello values. */
void func_L39_004C1F40(Ssl2GenerateKeyMaterialView3_004C1F40 *ssl) {
    Ssl2GenerateKeyMaterialView4_004C1F40 scratch;
    void *ctx;
    u32 step;
    u32 generated;
    u8 *cursor;

    scratch.c = '0';
    generated = 0;
    ctx = func_L39_004DE940();
    func_L39_004DD690(ctx, func_L39_004DF698());
    step = func_L39_004DE8E8(ctx);
    cursor = ssl->ssl2->key_material;
    while (generated < ssl->ssl2->total) {
        func_L39_004DD690(ctx, 0);
        generated += step;
        func_L39_004DD778(ctx, ssl->session->data, ssl->session->len);
        func_L39_004DD778(ctx, &scratch.c, 1);
        scratch.c++;
        func_L39_004DD778(ctx, ssl->ssl2->challenge, ssl->ssl2->challenge_len);
        func_L39_004DD778(ctx, ssl->ssl2->conn_id, ssl->ssl2->conn_id_len);
        func_L39_004DD7A8(ctx, cursor, scratch.out);
        cursor += step;
    }
    func_L39_004DE9B8(ctx);
}
/* localdecomp:end func_L39_004C1F40 */

/* localdecomp:start func_L39_004C2068 */
/* Near miss, ported from rac4-decomp's func_L00_004FDE68 (cross-game near pair). NEAR: SQ_RA: frame 0x20/ra@0x10 vs 0x10; v0/v1 swap in inner-pointer loads goes with it; rest of body identical */
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern char *func_L39_004BEED8(void);
extern int func_L39_004C2118(void *, int);
typedef struct Ssl2Buffers_004C2068 { int pad[12]; int read_buffer; void *write_buffer; } Ssl2Buffers_004C2068;
typedef struct Ssl2BufferSettings_004C2068 { char pad[80]; Ssl2Buffers_004C2068 *ssl2; char pad2[188]; unsigned int write_size; int read_size; } Ssl2BufferSettings_004C2068;

/* ssl2_setup_buffers: Ensure ssl has both SSLv2 record buffers. Return 1 on success or zero. */
int func_L39_004C2068(Ssl2BufferSettings_004C2068 *ssl)
{
    void *write_buffer;
    unsigned int size;
    if (ssl->ssl2->read_buffer == 0 && func_L39_004C2118(ssl, ssl->read_size) == 0) goto fail;
    if (ssl->ssl2->write_buffer) goto success;
    size = ssl->write_size;
    if (size - 1 > 0x8000) { ssl->write_size = 0x8001; size = 0x8001; }
    write_buffer = ((void *(*)(unsigned int))func_L39_004BEED8)(size);
    if (!write_buffer) goto fail;
    ssl->ssl2->write_buffer = write_buffer;
success:
    return 1;
fail:
    func_L39_004BC6C8(20, 219, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C2068 */

/* localdecomp:start func_L39_004C2118 */
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEF00(void *, s32, s32);
typedef struct Ssl2GrowReadBufferView_004C2118 { char pad[48]; char *buf; } Ssl2GrowReadBufferView_004C2118;
typedef struct Ssl2GrowReadBufferView2_004C2118 { char pad[72]; char *cur; char pad2[4]; Ssl2GrowReadBufferView_004C2118 *inner; char pad3[192]; s32 cap; } Ssl2GrowReadBufferView2_004C2118;

/* ssl2_grow_read_buffer: Grow the read buffer of connection to size while preserving the packet
 * offset. Return 1 or zero on failure. */
int func_L39_004C2118(void *connection, int size)
{
    Ssl2GrowReadBufferView2_004C2118 *ssl = connection;
    s32 offset;
    char *buf;

    if (size <= 0) {
        size = 0x8001;
    }
    if (ssl->cap < size || ssl->inner->buf == 0) {
        buf = ssl->inner->buf;
        offset = ssl->cur - buf;
        if (buf != 0) {
            buf = func_L39_004BEF00(buf, size, ssl->cap);
        } else {
            buf = ((char *(*)(s32))func_L39_004BEED8)(size);
        }
        if (buf == 0) goto err;
        ssl->inner->buf = buf;
        ssl->cur = buf + offset;
        ssl->cap = size;
    }
    return 1;
err:
    func_L39_004BC6C8(20, 218, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C2118 */

/* localdecomp:start func_L39_004C21E0 */
typedef struct Ssl3SetupBuffersView_004C21E0 {
    u8 pad0[0x94];
    char *rbuf;
    u8 pad98[0xAC - 0x98];
    char *wbuf;
    u32 wlen;
} Ssl3SetupBuffersView_004C21E0;
typedef struct Ssl3SetupBuffersView2_004C21E0 {
    u8 pad0[0x48];
    char *packet;
    u8 pad4C[0x54 - 0x4C];
    Ssl3SetupBuffersView_004C21E0 *s3;
    u8 pad58[0x110 - 0x58];
    u32 len;
    s32 rlen;
} Ssl3SetupBuffersView2_004C21E0;
struct SslConnection_004C22B0;
extern int func_L39_004C22B0(struct SslConnection_004C22B0 *, int);

/* ssl3_setup_buffers: Allocate record buffers for ssl and reserve space for the record overhead.
 * Return 1 or zero on failure. */
s32 func_L39_004C21E0(Ssl3SetupBuffersView2_004C21E0 *ssl) {
    char *write_buffer;
    u32 len;
    u32 size;

    if (ssl->s3->rbuf == 0 && func_L39_004C22B0((struct SslConnection_004C22B0 *)ssl, ssl->rlen) == 0) goto err;
    if (ssl->s3->wbuf == 0) {
        len = ssl->len;
        if (len - 1 >= 0x4000) {
            ssl->len = 0x4000;
            len = 0x4000;
        }
        /* Allow room for the record header, authentication and padding. */
        size = len + 0x39;
        write_buffer = ((char *(*)(u32))func_L39_004BEED8)(size);
        if (write_buffer == 0) goto err;
        ssl->s3->wbuf = write_buffer;
        ssl->s3->wlen = size;
    }
    ssl->packet = ssl->s3->rbuf;
    return 1;
err:
    func_L39_004BC6C8(20, 157, 33, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004C21E0 */

/* localdecomp:start func_L39_004C22B0 */
extern void *func_L39_004BEF00(void *, s32, s32);
typedef struct Ssl3Buffer_004C22B0 { char pad[0x94]; char *buf; s32 size; } Ssl3Buffer_004C22B0;
typedef struct SslConnection_004C22B0 { char pad[0x48]; char *cur; char pad2[8]; Ssl3Buffer_004C22B0 *inner; char pad3[0x114 - 0x58]; s32 cap; } SslConnection_004C22B0;

/* ssl3_grow_read_buffer: Grow the SSLv3 read buffer to size and relocate the packet cursor.
 * Return 1 on success or zero. */
int func_L39_004C22B0(SslConnection_004C22B0 *ssl, int size)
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
            buf = func_L39_004BEF00(buf, size, ssl->inner->size);
        } else {
            buf = ((char *(*)(s32))func_L39_004BEED8)(size);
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
typedef struct Ssl3InitFinishedHashesView_004C23A0 { u8 _00[0xF8]; s32 md5_ctx; s32 sha1_ctx; } Ssl3InitFinishedHashesView_004C23A0;
typedef struct Ssl3InitFinishedHashesView2_004C23A0 { u8 _00[0x104]; s32 md5; s32 sha1; } Ssl3InitFinishedHashesView2_004C23A0;
typedef struct Ssl3InitFinishedHashesView3_004C23A0 { u8 _00[0x54]; Ssl3InitFinishedHashesView_004C23A0 *ssl3; u8 _58[0xDC - 0x58]; Ssl3InitFinishedHashesView2_004C23A0 *context; } Ssl3InitFinishedHashesView3_004C23A0;

/* ssl3_init_finished_hashes: Initialize both handshake digests for ssl. Return 1 if both succeed
 * or zero. */
s32 func_L39_004C23A0(Ssl3InitFinishedHashesView3_004C23A0 *ssl) {
    if (((s32 (*)(s32, s32))func_L39_004DD690)(ssl->ssl3->md5_ctx, ssl->context->md5) == 0) {
        return 0;
    }
    return ((s32 (*)(s32, s32))func_L39_004DD690)(ssl->ssl3->sha1_ctx, ssl->context->sha1) != 0;
}
/* localdecomp:end func_L39_004C23A0 */

/* localdecomp:start func_L39_004C23F8 */
typedef struct Ssl3UpdateFinishedHashesView_004C23F8 { u8 _00[0xF8]; void *md5_ctx; void *sha1_ctx; } Ssl3UpdateFinishedHashesView_004C23F8;
typedef struct Ssl3UpdateFinishedHashesView2_004C23F8 { u8 _00[0x54]; Ssl3UpdateFinishedHashesView_004C23F8 *ssl3; } Ssl3UpdateFinishedHashesView2_004C23F8;

/* ssl3_update_finished_hashes: Include length bytes from data in both handshake digests for ssl. */
void func_L39_004C23F8(Ssl3UpdateFinishedHashesView2_004C23F8 *ssl, void *data, u32 length) {
    func_L39_004DD778(ssl->ssl3->md5_ctx, data, length);
    func_L39_004DD778(ssl->ssl3->sha1_ctx, data, length);
}
/* localdecomp:end func_L39_004C23F8 */

/* localdecomp:start func_L39_004C2450 */
/* ssl3_default_timeout: Return the SSLv3 session timeout of two hours. */
s32 func_L39_004C2450(void) {
    return 7200;
}
/* localdecomp:end func_L39_004C2450 */
