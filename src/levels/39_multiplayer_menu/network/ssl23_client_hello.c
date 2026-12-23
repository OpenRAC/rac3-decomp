#include "common.h"

/* localdecomp:start func_L39_004BF3A0 */
typedef struct Ssl23ClientHelloView_004BF3A0 {
    s32 pad0;
    u8 *buf;
} Ssl23ClientHelloView_004BF3A0;
typedef struct Ssl23ClientHelloView2_004BF3A0 {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} Ssl23ClientHelloView2_004BF3A0;
typedef struct Ssl23ClientHelloView3_004BF3A0 {
    u8 pad0[0x64];
    u8 client_random[32];
} Ssl23ClientHelloView3_004BF3A0;
typedef struct Ssl23ClientHelloView4_004BF3A0 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Ssl23ClientHelloView_004BF3A0 *c;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x54 - 0x48];
    Ssl23ClientHelloView3_004BF3A0 *ssl3;
    u8 pad58[0xC4 - 0x58];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    Ssl23ClientHelloView2_004BF3A0 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
    u8 pad108[0x10C - 0x108];
    s32 client_version;
} Ssl23ClientHelloView4_004BF3A0;
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E4FC8(s32, u8 *, s32);
extern s32 func_L39_004C4168(Ssl23ClientHelloView4_004BF3A0 *);
extern s32 func_L39_004C41D0(Ssl23ClientHelloView4_004BF3A0 *, s32, u8 *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004C23F8(Ssl23ClientHelloView4_004BF3A0 *, u8 *, s32);
extern s32 func_L39_004BFE20(Ssl23ClientHelloView4_004BF3A0 *);
extern void func_11D534(void *, s32, s32);
extern void *func_11D380(void *, void *, s32);

/* ssl23_client_hello: Build a compatible client hello for ssl with the highest enabled version.
 * Return the pending write result or -1. */
s32 func_L39_004BF3A0(Ssl23ClientHelloView4_004BF3A0 *ssl) {
    s32 (*cb)(void *, s32, s32, s32) = 0;
    s32 callback_arg = 0;
    u8 *buf;
    u8 *cursor;
    u8 *header;
    s32 i;
    s32 challenge_len;

    if (ssl->cb) {
        cb = ssl->cb;
        callback_arg = ssl->arg;
    } else if (ssl->ctx->cb) {
        cb = ssl->ctx->cb;
        callback_arg = ssl->ctx->arg;
    }
    buf = ssl->c->buf;
    if (ssl->state == 0x1210) {
        cursor = ssl->ssl3->client_random;
        func_L39_004E4FC8(func_L39_004E5090(), cursor, 0x20);
        header = buf + 2;
        cursor = buf + 11;
        *(header++) = 1;
        if ((ssl->flags & 0x4000000) == 0) {
            *(header++) = 3;
            *(header++) = 1;
            ssl->client_version = 0x301;
        } else if ((ssl->flags & 0x2000000) == 0) {
            *(header++) = 3;
            *(header++) = 0;
            ssl->client_version = 0x300;
        } else if ((ssl->flags & 0x1000000) == 0) {
            *(header++) = 0;
            *(header++) = 2;
            ssl->client_version = 2;
        } else {
            if (cb) {
                cb(ssl, 0x4008, 0, callback_arg);
            }
            func_L39_004BC6C8(0x14, 0x74, 0xBF, 0, 0);
            return -1;
        }
        i = func_L39_004C41D0(ssl, func_L39_004C4168(ssl), cursor);
        if (i == 0) {
            if (cb) {
                cb(ssl, 0x4004, 1, callback_arg);
            }
            func_L39_004BC6C8(0x14, 0x74, 0xB5, 0, 0);
            return -1;
        }
        header[1] = i;
        header[0] = i >> 8;
        header += 2;
        cursor += i;
        header[0] = 0;
        header[1] = 0;
        header += 2;
        if (ssl->flags & 2) {
            challenge_len = 16;
        } else {
            challenge_len = 32;
        }
        if (32 < challenge_len) {
            i = 32;
        } else {
            i = challenge_len;
        }
        header[1] = i;
        header[0] = 0;
        header += 2;
        func_11D534(ssl->ssl3->client_random, 0, 0x20);
        func_L39_004E4FC8(func_L39_004E5090(), &ssl->ssl3->client_random[32 - i], i);
        func_11D380(cursor, &ssl->ssl3->client_random[32 - i], i);
        cursor += i;
        i = cursor - (buf + 2);
        buf[1] = i;
        buf[0] = (i >> 8) | 0x80;
        ssl->state = 0x1211;
        ssl->init_num = i + 2;
        ssl->init_off = 0;
        func_L39_004C23F8(ssl, buf + 2, i);
    }
    return func_L39_004BFE20(ssl);
}
/* localdecomp:end func_L39_004BF3A0 */

/* localdecomp:start func_L39_004BF630 */
/* OpenSSL's ssl23_get_server_hello (s23_clnt.c) */
typedef struct Ssl23GetServerHelloView_004BF630 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
    u8 pad10[0x28 - 0x10];
    s32 rbuf_left;
    s32 rbuf_offs;
    u8 *rbuf;
    u8 pad34[0x6C - 0x34];
    s32 challenge_length;
    u8 challenge[32];
    u8 pad90[0xE0 - 0x90];
    unsigned long write_sequence;
} Ssl23GetServerHelloView_004BF630;
typedef struct Ssl23GetServerHelloView2_004BF630 {
    u8 pad0[0x64];
    u8 client_random[32];
    u8 pad84[0x8C - 0x84];
    s32 rbuf_left;
    s32 rbuf_offset;
    u8 *rbuf_buf;
} Ssl23GetServerHelloView2_004BF630;
typedef struct Ssl23GetServerHelloView3_004BF630 {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} Ssl23GetServerHelloView3_004BF630;
typedef struct Ssl23GetServerHelloView4_004BF630 {
    s32 version;
    u8 pad4[0x8 - 0x4];
    void *method;
    u8 padC[0x18 - 0xC];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake_func)(void *);
    u8 pad24[0x30 - 0x24];
    s32 state;
    u8 pad34[0x38 - 0x34];
    s32 rstate;
    void *init_buf;
    s32 init_num;
    u8 pad44[0x48 - 0x44];
    u8 *packet;
    s32 packet_length;
    Ssl23GetServerHelloView_004BF630 *s2;
    Ssl23GetServerHelloView2_004BF630 *s3;
    u8 pad58[0xC0 - 0x58];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    Ssl23GetServerHelloView3_004BF630 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
    s32 first_packet;
} Ssl23GetServerHelloView4_004BF630;
extern s32 func_L39_004BFEC8(Ssl23GetServerHelloView4_004BF630 *, s32);
extern s32 func_L39_004C1C60(Ssl23GetServerHelloView4_004BF630 *);
extern void func_L39_004C1D38(Ssl23GetServerHelloView4_004BF630 *);
extern void func_L39_004C2588(Ssl23GetServerHelloView4_004BF630 *);
extern s32 func_L39_004DB1C0(void *, s32);
extern s32 func_L39_004C2068(void *);
extern int func_L39_004C2118(void *, int);
extern void *func_L39_004BFF90(void);
extern s32 func_L39_004C3CC0(void *);
extern s32 func_L39_004C4D48(Ssl23GetServerHelloView4_004BF630 *, s32);
extern void *func_L39_004C6250(void);
extern void *func_L39_004CC5B8(void);
extern s32 func_L39_004CB730(Ssl23GetServerHelloView4_004BF630 *, s32);

/* ssl23_get_server_hello: Inspect the first response bytes, switch ssl to the negotiated method
 * and return its connect result or a read error. */
s32 func_L39_004BF630(Ssl23GetServerHelloView4_004BF630 *ssl) {
    u8 buf[8];
    u8 *p;
    s32 i;
    s32 n;
    s32 ch_len;
    s32 (*cb)(void *, s32, s32, s32) = 0;
    s32 arg = 0;

    if (ssl->cb) {
        cb = ssl->cb;
        arg = ssl->arg;
    } else if (ssl->ctx->cb) {
        cb = ssl->ctx->cb;
        arg = ssl->ctx->arg;
    }
    n = func_L39_004BFEC8(ssl, 7);
    if (n != 7) {
        return n;
    }
    p = ssl->packet;
    func_11D380(buf, p, n);

    if ((p[0] & 0x80) && p[2] == 4 && p[5] == 0 && p[6] == 2) {
        if (ssl->options & 0x1000000) {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            func_L39_004BC6C8(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        if (ssl->s2 == 0) {
            if (!func_L39_004C1C60(ssl)) {
                goto err;
            }
        } else {
            func_L39_004C1D38(ssl);
        }
        if (ssl->options & 2) {
            ch_len = 16;
        } else {
            ch_len = 32;
        }
        i = (32 < ch_len) ? 32 : ch_len;
        ssl->s2->challenge_length = i;
        func_11D380(ssl->s2->challenge, &ssl->s3->client_random[32 - i], i);
        if (ssl->s3 != 0) {
            func_L39_004C2588(ssl);
        }
        if (!func_L39_004DB1C0(ssl->init_buf, 0x800)) {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            func_L39_004BC6C8(0x14, 0x77, 0x807, 0, 0);
            goto err;
        }
        ssl->state = 0x1020;
        ssl->s2->ssl2_rollback = 1;
        if (!func_L39_004C2068(ssl)) {
            goto err;
        }
        if (!func_L39_004C2118(ssl, n + 0x12C)) {
            goto err;
        }
        ssl->rstate = 0xF0;
        ssl->packet_length = n;
        ssl->packet = ssl->s2->rbuf;
        func_11D380(ssl->packet, buf, n);
        ssl->s2->rbuf_left = n;
        ssl->s2->rbuf_offs = 0;
        ssl->s2->write_sequence = 1;
        ssl->method = func_L39_004BFF90();
        ssl->handshake_func = func_L39_004C3CC0;
    } else if (p[0] == 0x16 && p[1] == 3 && (p[2] == 0 || p[2] == 1) && p[5] == 2) {
        if (!func_L39_004C4D48(ssl, 1)) {
            goto err;
        }
        ssl->state = 0x1120;
        ssl->rstate = 0xF0;
        ssl->packet_length = n;
        ssl->packet = ssl->s3->rbuf_buf;
        func_11D380(ssl->packet, buf, n);
        ssl->s3->rbuf_left = n;
        ssl->s3->rbuf_offset = 0;
        if (p[2] == 0 && !(ssl->options & 0x2000000)) {
            ssl->version = 0x300;
            ssl->method = func_L39_004C6250();
        } else if (p[2] == 1 && !(ssl->options & 0x4000000)) {
            ssl->version = 0x301;
            ssl->method = func_L39_004CC5B8();
        } else {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            func_L39_004BC6C8(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        ssl->handshake_func = func_L39_004C3CC0;
    } else if (p[0] == 0x15 && p[1] == 3 && (p[2] == 0 || p[2] == 1) && p[3] == 0 && p[4] == 2) {
        void (*info)(void *, s32, s32) = 0;
        s32 j;

        if (ssl->info_callback != 0) {
            info = ssl->info_callback;
        } else {
            info = ssl->ctx->info_callback;
        }
        i = p[5];
        if (info != 0) {
            j = (i << 8) | p[6];
            info(ssl, 0x4004, j);
        }
        if (cb) {
            cb(ssl, 0x4004, (i << 8) | p[6], arg);
        }
        ssl->rwstate = 1;
        func_L39_004BC6C8(0x14, 0x77, 1000 + p[6], 0, 0);
        goto err;
    } else {
        func_L39_004BC6C8(0x14, 0x77, 0xFC, 0, 0);
        goto err;
    }
    ssl->init_num = 0;
    if (!func_L39_004CB730(ssl, 0)) {
        goto err;
    }
    ssl->first_packet = 1;
    return func_L39_004C3CC0(ssl);
err:
    return -1;
}
/* localdecomp:end func_L39_004BF630 */

/* localdecomp:start func_L39_004BFAD0 */
typedef struct Ssl23InitMethodView_004BFAD0 {
    u8 pad0[0x54];
    s32 extensions;
} Ssl23InitMethodView_004BFAD0;
extern Ssl23InitMethodView_004BFAD0 D_L39_004648C0;
extern s32 func_L39_004CBF60(void);

/* ssl23_init_method: Attach the shared method data to the negotiating SSL method once. */
void func_L39_004BFAD0(void) {
    s32 methods = func_L39_004CBF60();
    if (D_L39_004648C0.extensions == 0) {
        D_L39_004648C0.extensions = methods + 0x10;
    }
}
/* localdecomp:end func_L39_004BFAD0 */

/* localdecomp:start func_L39_004BFB08 */
/* ssl23_zero_status: Return zero for the negotiating method's empty status hook. */
s32 func_L39_004BFB08(void) {
    return 0;
}
/* localdecomp:end func_L39_004BFB08 */

/* localdecomp:start func_L39_004BFB10 */
/* ssl23_default_timeout: Return the negotiating method's default timeout of 300 seconds. */
s32 func_L39_004BFB10(void) {
    return 300;
}
/* localdecomp:end func_L39_004BFB10 */

/* localdecomp:start func_L39_004BFB18 */
extern void func_L39_004BFAD0(void);

/* ssl23_base_method: Finish initializing and return the common version negotiation method. */
Ssl23InitMethodView_004BFAD0 *func_L39_004BFB18(void) {
    func_L39_004BFAD0();
    return &D_L39_004648C0;
}
/* localdecomp:end func_L39_004BFB18 */

/* localdecomp:start func_L39_004BFB40 */
extern u32 func_L39_004C2468(void);
extern u32 func_L39_004C1C10(void);

/* ssl23_cipher_count: Return the combined number of SSLv3 and SSLv2 cipher entries. */
u32 func_L39_004BFB40(void) {
    u32 ssl3_count = func_L39_004C2468();
    return ssl3_count + func_L39_004C1C10();
}
/* localdecomp:end func_L39_004BFB40 */

/* localdecomp:start func_L39_004BFB70 */
extern u32 func_L39_004C2468(void);
extern u32 func_L39_004C2470(u32);
extern u32 func_L39_004C1C18(u32);

/* ssl23_cipher_at: Return the cipher at index in the SSLv3 list followed by the SSLv2 list. */
s32 func_L39_004BFB70(u32 index) {
    u32 ssl3_count = func_L39_004C2468();
    if (index < ssl3_count) {
        return func_L39_004C2470(index);
    }
    return func_L39_004C1C18(index - ssl3_count);
}
/* localdecomp:end func_L39_004BFB70 */

/* localdecomp:start func_L39_004BFBC0 */
/* OpenSSL's ssl23_get_cipher_by_char: func_L39_004C2468 is ssl3_num_ciphers, func_L39_004C2C10
   ssl3_get_cipher_by_char, func_L39_004C1DC8 ssl2_get_cipher_by_char */
typedef struct Ssl23GetCipherByCharView_004BFBC0 {
    s32 valid;
    const char *name;
    unsigned long id;
    u8 pad10[0x30 - 0x10];
} Ssl23GetCipherByCharView_004BFBC0;
extern u32 func_L39_004C2468(void);
extern Ssl23GetCipherByCharView_004BFBC0 *func_L39_004C2C10(const u8 *);
extern Ssl23GetCipherByCharView_004BFBC0 *func_L39_004C1DC8(const u8 *);

/* ssl23_get_cipher_by_char: Decode the three-byte cipher identifier at bytes and return its
 * matching cipher or null. */
Ssl23GetCipherByCharView_004BFBC0 *func_L39_004BFBC0(const u8 *bytes) {
    Ssl23GetCipherByCharView_004BFBC0 c, *cp;
    unsigned long id;
    s32 n;

    n = func_L39_004C2468();
    id = 0x03000000 | ((unsigned long)bytes[0] << 16) | ((unsigned long)bytes[1] << 8) | (unsigned long)bytes[2];
    c.id = id;
    cp = func_L39_004C2C10(bytes);
    if (cp == 0) {
        cp = func_L39_004C1DC8(bytes);
    }
    return cp;
}
/* localdecomp:end func_L39_004BFBC0 */

/* localdecomp:start func_L39_004BFC28 */
typedef struct Ssl23PutCipherView_004BFC28 { u8 pad0[8]; long id; } Ssl23PutCipherView_004BFC28;
/* ssl23_put_cipher: Write the low three bytes of the cipher ID to out if supplied. Return 3. */
s32 func_L39_004BFC28(Ssl23PutCipherView_004BFC28 *cipher, u8 *out) {
    long id;
    if (out) {
        id = cipher->id;
        out[0] = id >> 16;
        out[1] = id >> 8;
        out[2] = id;
    }
    return 3;
}
/* localdecomp:end func_L39_004BFC28 */

/* localdecomp:start func_L39_004BFC60 */
/* OpenSSL's ssl23_read/ssl23_write with a handshake_func check: func_L39_004C4EE0 is SSL_state,
   func_L39_004C4BF8 ssl_undefined_function */
typedef struct Ssl23ReadView_004BFC60 {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct Ssl23ReadView_004BFC60 *);
} Ssl23ReadView_004BFC60;
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C4EE0(void *);
extern s32 func_L39_004C4BF8(void *);
extern s32 func_L39_004C3D20(void *, u8 *, s32);

/* ssl23_read: Complete negotiation for ssl before reading up to len bytes into buf. Return the
 * read count or handshake status. */
s32 func_L39_004BFC60(Ssl23ReadView_004BFC60 *ssl, u8 *buf, s32 len) {
    s32 n;

    *func_0011A6E0() = 0;
    if ((func_L39_004C4EE0(ssl) & 0x3000) && !ssl->in_handshake) {
        if (ssl->handshake_func == 0) {
            func_L39_004BC6C8(0x14, 0x78, 0x44D, 0, 0);
            return -1;
        }
        n = ssl->handshake_func(ssl);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            func_L39_004BC6C8(0x14, 0x78, 0xE5, 0, 0);
            return -1;
        }
        return func_L39_004C3D20(ssl, buf, len);
    } else {
        func_L39_004C4BF8(ssl);
        return -1;
    }
}
/* localdecomp:end func_L39_004BFC60 */

/* localdecomp:start func_L39_004BFD40 */
/* OpenSSL's ssl23_read/ssl23_write with a handshake_func check: func_L39_004C4EE0 is SSL_state,
   func_L39_004C4BF8 ssl_undefined_function */
typedef struct Ssl23WriteView_004BFD40 {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct Ssl23WriteView_004BFD40 *);
} Ssl23WriteView_004BFD40;
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C4EE0(void *);
extern s32 func_L39_004C4BF8(void *);
extern s32 func_L39_004C3D60(void *, u8 *, s32);

/* ssl23_write: Complete negotiation for ssl before writing len bytes from buf. Return the write
 * count or handshake status. */
s32 func_L39_004BFD40(Ssl23WriteView_004BFD40 *ssl, u8 *buf, s32 len) {
    s32 n;

    *func_0011A6E0() = 0;
    if ((func_L39_004C4EE0(ssl) & 0x3000) && !ssl->in_handshake) {
        if (ssl->handshake_func == 0) {
            func_L39_004BC6C8(0x14, 0x79, 0x44D, 0, 0);
            return -1;
        }
        n = ssl->handshake_func(ssl);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            func_L39_004BC6C8(0x14, 0x79, 0xE5, 0, 0);
            return -1;
        }
        return func_L39_004C3D60(ssl, buf, len);
    } else {
        func_L39_004C4BF8(ssl);
        return -1;
    }
}
/* localdecomp:end func_L39_004BFD40 */
