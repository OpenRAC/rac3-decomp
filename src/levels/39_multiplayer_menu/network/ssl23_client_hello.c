#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/ssl23_client_hello.h"

/* localdecomp:start func_L39_004BF3A0 */
typedef struct Ssl23InitBuffer {
    s32 pad0;
    u8 *buf;
} Ssl23InitBuffer;
typedef struct Ssl23HelloContext {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} Ssl23HelloContext;
typedef struct Ssl23HelloSsl3State {
    u8 pad0[0x64];
    u8 client_random[32];
} Ssl23HelloSsl3State;
typedef struct Ssl23HelloConnection {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Ssl23InitBuffer *c;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x54 - 0x48];
    Ssl23HelloSsl3State *ssl3;
    u8 pad58[0xC4 - 0x58];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    Ssl23HelloContext *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
    u8 pad108[0x10C - 0x108];
    s32 client_version;
} Ssl23HelloConnection;
extern s32 crypto_get_random_method(void);
extern s32 crypto_random_bytes(s32, u8 *, s32);
extern s32 ssl_get_ciphers(Ssl23HelloConnection *);
extern s32 ssl_encode_cipher_list(Ssl23HelloConnection *, s32, u8 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_update_finished_hashes(Ssl23HelloConnection *, u8 *, s32);
extern s32 ssl23_write_bytes(Ssl23HelloConnection *);
extern void mp_memset(void *, s32, s32);
extern void *mp_memcpy(void *, void *, s32);

/* ssl23_client_hello: Build a compatible client hello for ssl with the highest enabled version.
 * Return the pending write result or -1. */
s32 ssl23_client_hello(Ssl23HelloConnection *ssl) {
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
        crypto_random_bytes(crypto_get_random_method(), cursor, 0x20);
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
            ERR_put_error(0x14, 0x74, 0xBF, 0, 0);
            return -1;
        }
        i = ssl_encode_cipher_list(ssl, ssl_get_ciphers(ssl), cursor);
        if (i == 0) {
            if (cb) {
                cb(ssl, 0x4004, 1, callback_arg);
            }
            ERR_put_error(0x14, 0x74, 0xB5, 0, 0);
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
        mp_memset(ssl->ssl3->client_random, 0, 0x20);
        crypto_random_bytes(crypto_get_random_method(), &ssl->ssl3->client_random[32 - i], i);
        mp_memcpy(cursor, &ssl->ssl3->client_random[32 - i], i);
        cursor += i;
        i = cursor - (buf + 2);
        buf[1] = i;
        buf[0] = (i >> 8) | 0x80;
        ssl->state = 0x1211;
        ssl->init_num = i + 2;
        ssl->init_off = 0;
        ssl3_update_finished_hashes(ssl, buf + 2, i);
    }
    return ssl23_write_bytes(ssl);
}
/* localdecomp:end func_L39_004BF3A0 */

/* localdecomp:start func_L39_004BF630 */
/* OpenSSL's ssl23_get_server_hello (s23_clnt.c) */
typedef struct Ssl23ServerHelloSsl2State {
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
} Ssl23ServerHelloSsl2State;
typedef struct Ssl23ServerHelloSsl3State {
    u8 pad0[0x64];
    u8 client_random[32];
    u8 pad84[0x8C - 0x84];
    s32 rbuf_left;
    s32 rbuf_offset;
    u8 *rbuf_buf;
} Ssl23ServerHelloSsl3State;
typedef struct Ssl23ServerHelloContext {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} Ssl23ServerHelloContext;
typedef struct Ssl23ServerHelloConnection {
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
    Ssl23ServerHelloSsl2State *s2;
    Ssl23ServerHelloSsl3State *s3;
    u8 pad58[0xC0 - 0x58];
    void (*info_callback)(void *, s32, s32);
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    Ssl23ServerHelloContext *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
    s32 first_packet;
} Ssl23ServerHelloConnection;
extern s32 ssl23_read_bytes(Ssl23ServerHelloConnection *, s32);
extern s32 ssl2_new(Ssl23ServerHelloConnection *);
extern void ssl2_clear(Ssl23ServerHelloConnection *);
extern void ssl3_free(Ssl23ServerHelloConnection *);
extern s32 buf_mem_grow(void *, s32);
extern s32 ssl2_setup_buffers(void *);
extern int ssl2_grow_read_buffer(void *, int);
extern void *SSLv2_client_method(void);
extern s32 SSL_connect(void *);
extern s32 ssl_init_buffering(Ssl23ServerHelloConnection *, s32);
extern void *SSLv3_client_method(void);
extern void *TLSv1_client_method(void);
extern s32 ssl_get_new_session(Ssl23ServerHelloConnection *, s32);

/* ssl23_get_server_hello: Inspect the first response bytes, switch ssl to the negotiated method
 * and return its connect result or a read error. */
s32 ssl23_get_server_hello(Ssl23ServerHelloConnection *ssl) {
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
    n = ssl23_read_bytes(ssl, 7);
    if (n != 7) {
        return n;
    }
    p = ssl->packet;
    mp_memcpy(buf, p, n);

    if ((p[0] & 0x80) && p[2] == 4 && p[5] == 0 && p[6] == 2) {
        if (ssl->options & 0x1000000) {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        if (ssl->s2 == 0) {
            if (!ssl2_new(ssl)) {
                goto err;
            }
        } else {
            ssl2_clear(ssl);
        }
        if (ssl->options & 2) {
            ch_len = 16;
        } else {
            ch_len = 32;
        }
        i = (32 < ch_len) ? 32 : ch_len;
        ssl->s2->challenge_length = i;
        mp_memcpy(ssl->s2->challenge, &ssl->s3->client_random[32 - i], i);
        if (ssl->s3 != 0) {
            ssl3_free(ssl);
        }
        if (!buf_mem_grow(ssl->init_buf, 0x800)) {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x807, 0, 0);
            goto err;
        }
        ssl->state = 0x1020;
        ssl->s2->ssl2_rollback = 1;
        if (!ssl2_setup_buffers(ssl)) {
            goto err;
        }
        if (!ssl2_grow_read_buffer(ssl, n + 0x12C)) {
            goto err;
        }
        ssl->rstate = 0xF0;
        ssl->packet_length = n;
        ssl->packet = ssl->s2->rbuf;
        mp_memcpy(ssl->packet, buf, n);
        ssl->s2->rbuf_left = n;
        ssl->s2->rbuf_offs = 0;
        ssl->s2->write_sequence = 1;
        ssl->method = SSLv2_client_method();
        ssl->handshake_func = SSL_connect;
    } else if (p[0] == 0x16 && p[1] == 3 && (p[2] == 0 || p[2] == 1) && p[5] == 2) {
        if (!ssl_init_buffering(ssl, 1)) {
            goto err;
        }
        ssl->state = 0x1120;
        ssl->rstate = 0xF0;
        ssl->packet_length = n;
        ssl->packet = ssl->s3->rbuf_buf;
        mp_memcpy(ssl->packet, buf, n);
        ssl->s3->rbuf_left = n;
        ssl->s3->rbuf_offset = 0;
        if (p[2] == 0 && !(ssl->options & 0x2000000)) {
            ssl->version = 0x300;
            ssl->method = SSLv3_client_method();
        } else if (p[2] == 1 && !(ssl->options & 0x4000000)) {
            ssl->version = 0x301;
            ssl->method = TLSv1_client_method();
        } else {
            if (cb) {
                cb(ssl, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x77, 0x102, 0, 0);
            goto err;
        }
        ssl->handshake_func = SSL_connect;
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
        ERR_put_error(0x14, 0x77, 1000 + p[6], 0, 0);
        goto err;
    } else {
        ERR_put_error(0x14, 0x77, 0xFC, 0, 0);
        goto err;
    }
    ssl->init_num = 0;
    if (!ssl_get_new_session(ssl, 0)) {
        goto err;
    }
    ssl->first_packet = 1;
    return SSL_connect(ssl);
err:
    return -1;
}
/* localdecomp:end func_L39_004BF630 */

/* localdecomp:start func_L39_004BFAD0 */
typedef struct Ssl23Method {
    u8 pad0[0x54];
    s32 extensions;
} Ssl23Method;
extern Ssl23Method ssl23_common_methods;
extern s32 ssl_global_classes(void);

/* ssl23_init_method: Attach the shared method data to the negotiating SSL method once. */
void ssl23_init_method(void) {
    s32 methods = ssl_global_classes();
    if (ssl23_common_methods.extensions == 0) {
        ssl23_common_methods.extensions = methods + 0x10;
    }
}
/* localdecomp:end func_L39_004BFAD0 */

/* localdecomp:start func_L39_004BFB08 */
/* ssl23_zero_status: Return zero for the negotiating method's empty status hook. */
s32 ssl23_zero_status(void) {
    return 0;
}
/* localdecomp:end func_L39_004BFB08 */

/* localdecomp:start func_L39_004BFB10 */
/* ssl23_default_timeout: Return the negotiating method's default timeout of 300 seconds. */
s32 ssl23_default_timeout(void) {
    return 300;
}
/* localdecomp:end func_L39_004BFB10 */

/* localdecomp:start func_L39_004BFB18 */
extern void ssl23_init_method(void);

/* ssl23_base_method: Finish initializing and return the common version negotiation method. */
Ssl23Method *ssl23_base_method(void) {
    ssl23_init_method();
    return &ssl23_common_methods;
}
/* localdecomp:end func_L39_004BFB18 */

/* localdecomp:start func_L39_004BFB40 */
extern u32 ssl3_num_ciphers(void);
extern u32 ssl2_cipher_count(void);

/* ssl23_cipher_count: Return the combined number of SSLv3 and SSLv2 cipher entries. */
u32 ssl23_cipher_count(void) {
    u32 ssl3_count = ssl3_num_ciphers();
    return ssl3_count + ssl2_cipher_count();
}
/* localdecomp:end func_L39_004BFB40 */

/* localdecomp:start func_L39_004BFB70 */
extern u32 ssl3_num_ciphers(void);
extern u32 ssl3_cipher_at(u32);
extern u32 ssl2_cipher_at(u32);

/* ssl23_cipher_at: Return the cipher at index in the SSLv3 list followed by the SSLv2 list. */
s32 ssl23_cipher_at(u32 index) {
    u32 ssl3_count = ssl3_num_ciphers();
    if (index < ssl3_count) {
        return ssl3_cipher_at(index);
    }
    return ssl2_cipher_at(index - ssl3_count);
}
/* localdecomp:end func_L39_004BFB70 */

/* localdecomp:start func_L39_004BFBC0 */
/* OpenSSL's ssl23_get_cipher_by_char: `ssl3_num_ciphers` is ssl3_num_ciphers, `ssl3_get_cipher_by_char`
   ssl3_get_cipher_by_char, `ssl2_get_cipher_by_char` ssl2_get_cipher_by_char */
typedef struct Ssl23Cipher {
    s32 valid;
    const char *name;
    unsigned long id;
    u8 pad10[0x30 - 0x10];
} Ssl23Cipher;
extern u32 ssl3_num_ciphers(void);
extern Ssl23Cipher *ssl3_get_cipher_by_char(const u8 *);
extern Ssl23Cipher *ssl2_get_cipher_by_char(const u8 *);

/* ssl23_get_cipher_by_char: Decode the three-byte cipher identifier at bytes and return its
 * matching cipher or null. */
Ssl23Cipher *ssl23_get_cipher_by_char(const u8 *bytes) {
    Ssl23Cipher c, *cp;
    unsigned long id;
    s32 n;

    n = ssl3_num_ciphers();
    id = 0x03000000 | ((unsigned long)bytes[0] << 16) | ((unsigned long)bytes[1] << 8) | (unsigned long)bytes[2];
    c.id = id;
    cp = ssl3_get_cipher_by_char(bytes);
    if (cp == 0) {
        cp = ssl2_get_cipher_by_char(bytes);
    }
    return cp;
}
/* localdecomp:end func_L39_004BFBC0 */

/* localdecomp:start func_L39_004BFC28 */
typedef struct Ssl23CipherId { u8 pad0[8]; long id; } Ssl23CipherId;
/* ssl23_put_cipher: Write the low three bytes of the cipher ID to out if supplied. Return 3. */
s32 ssl23_put_cipher(Ssl23CipherId *cipher, u8 *out) {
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
/* OpenSSL's ssl23_read/ssl23_write with a handshake_func check: `SSL_state` is SSL_state,
   `ssl_undefined_function` ssl_undefined_function */
typedef struct Ssl23ReadConnection {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct Ssl23ReadConnection *);
} Ssl23ReadConnection;
extern s32 *libc_context_slot(void);
extern s32 SSL_state(void *);
extern s32 ssl_undefined_function(void *);
extern s32 ssl_read(void *, u8 *, s32);

/* ssl23_read: Complete negotiation for ssl before reading up to len bytes into buf. Return the
 * read count or handshake status. */
s32 ssl23_read(Ssl23ReadConnection *ssl, u8 *buf, s32 len) {
    s32 n;

    *libc_context_slot() = 0;
    if ((SSL_state(ssl) & 0x3000) && !ssl->in_handshake) {
        if (ssl->handshake_func == 0) {
            ERR_put_error(0x14, 0x78, 0x44D, 0, 0);
            return -1;
        }
        n = ssl->handshake_func(ssl);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            ERR_put_error(0x14, 0x78, 0xE5, 0, 0);
            return -1;
        }
        return ssl_read(ssl, buf, len);
    } else {
        ssl_undefined_function(ssl);
        return -1;
    }
}
/* localdecomp:end func_L39_004BFC60 */

/* localdecomp:start func_L39_004BFD40 */
/* OpenSSL's ssl23_read/ssl23_write with a handshake_func check: `SSL_state` is SSL_state,
   `ssl_undefined_function` ssl_undefined_function */
typedef struct Ssl23WriteConnection {
    u8 pad0[0x1C];
    s32 in_handshake;
    s32 (*handshake_func)(struct Ssl23WriteConnection *);
} Ssl23WriteConnection;
extern s32 *libc_context_slot(void);
extern s32 SSL_state(void *);
extern s32 ssl_undefined_function(void *);
extern s32 SSL_write(void *, u8 *, s32);

/* ssl23_write: Complete negotiation for ssl before writing len bytes from buf. Return the write
 * count or handshake status. */
s32 ssl23_write(Ssl23WriteConnection *ssl, u8 *buf, s32 len) {
    s32 n;

    *libc_context_slot() = 0;
    if ((SSL_state(ssl) & 0x3000) && !ssl->in_handshake) {
        if (ssl->handshake_func == 0) {
            ERR_put_error(0x14, 0x79, 0x44D, 0, 0);
            return -1;
        }
        n = ssl->handshake_func(ssl);
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            ERR_put_error(0x14, 0x79, 0xE5, 0, 0);
            return -1;
        }
        return SSL_write(ssl, buf, len);
    } else {
        ssl_undefined_function(ssl);
        return -1;
    }
}
/* localdecomp:end func_L39_004BFD40 */
