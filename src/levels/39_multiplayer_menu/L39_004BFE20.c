#include "common.h"

/* localdecomp:start func_L39_004BFE20 */
typedef struct Ssl23WriteBytesView_004BFE20 {
    s32 pad0;
    u8 *buf;
} Ssl23WriteBytesView_004BFE20;
typedef struct Ssl23WriteBytesView2_004BFE20 {
    u8 pad0[0x10];
    s32 wbio;
    u8 pad14[0x18 - 0x14];
    s32 rwstate;
    u8 pad1C[0x3C - 0x1C];
    Ssl23WriteBytesView_004BFE20 *init_buf;
    s32 init_num;
    s32 init_off;
} Ssl23WriteBytesView2_004BFE20;

extern s32 func_L39_004DACB0(s32, u8 *, s32);

/* ssl23_write_bytes: Flush the pending hello on ssl, retaining the offset on a short write.
 * Return the total or an I/O error. */
s32 func_L39_004BFE20(Ssl23WriteBytesView2_004BFE20 *ssl) {
    s32 written, remaining, total;
    u8 *buf;

    buf = ssl->init_buf->buf;
    total = ssl->init_off;
    remaining = ssl->init_num;
    for (;;) {
        ssl->rwstate = 2;
        written = func_L39_004DACB0(ssl->wbio, &buf[total], remaining);
        if (written <= 0) {
            ssl->init_off = total;
            ssl->init_num = remaining;
            return written;
        }
        ssl->rwstate = 1;
        if (written == remaining) {
            return total + written;
        }
        remaining -= written;
        total += written;
    }
}
/* localdecomp:end func_L39_004BFE20 */

/* localdecomp:start func_L39_004BFEC8 */
/* OpenSSL ssl23_read_bytes (s23_pkt.c) */
typedef struct Ssl23ReadBytesView_004BFEC8 {
    u8 pad0[0xC];
    s32 rbio;
    u8 pad10[0x18 - 0x10];
    s32 rwstate;
    u8 pad1C[0x48 - 0x1C];
    u8 *packet;
    u32 packet_length;
} Ssl23ReadBytesView_004BFEC8;

extern s32 func_L39_004DAB90(s32, u8 *, s32);

/* ssl23_read_bytes: Accumulate count bytes in the packet buffer of ssl. Return the packet length
 * or the read status. */
s32 func_L39_004BFEC8(Ssl23ReadBytesView_004BFEC8 *ssl, s32 count) {
    u8 *cursor;
    s32 received;

    if (ssl->packet_length < (u32)count) {
        cursor = ssl->packet;
        for (;;) {
            ssl->rwstate = 3;
            received = func_L39_004DAB90(ssl->rbio, &cursor[ssl->packet_length], count - ssl->packet_length);
            if (received <= 0) {
                return received;
            }
            ssl->rwstate = 1;
            ssl->packet_length += received;
            if (ssl->packet_length >= (u32)count) {
                return ssl->packet_length;
            }
        }
    }
    return count;
}
/* localdecomp:end func_L39_004BFEC8 */

/* localdecomp:start func_L39_004BFF60 */
extern s32 func_L39_004BFF90(void);

/* ssl2_client_method_for_version: Return the SSLv2 client method for version 2 or null. */
s32 func_L39_004BFF60(s32 version) {
    if (version == 2) {
        return func_L39_004BFF90();
    }
    return 0;
}
/* localdecomp:end func_L39_004BFF60 */

/* localdecomp:start func_L39_004BFF90 */
/* OpenSSL SSLv2_client_method (s2_clnt.c) */
typedef struct Sslv2ClientMethodView_004BFF90 {
    u8 pad0[0x14];
    s32 (*ssl_connect)(void *);
    u8 pad18[0x4C - 0x18];
    void *(*get_ssl_method)(s32);
    u8 pad50[0x5C - 0x50];
} Sslv2ClientMethodView_004BFF90;

struct SSL_004C00E8;
extern s32 D_L39_0046491C __attribute__((section(".data")));
extern Sslv2ClientMethodView_004BFF90 D_L39_00443690;
extern Sslv2ClientMethodView_004BFF90 *func_L39_004C1BE8(void);
extern s32 func_L39_004C00E8(struct SSL_004C00E8 *);
extern s32 func_L39_004BFF60(s32);

/* SSLv2_client_method: Install the SSLv2 client handshake and version selector once and return
 * the method address. */
s32 func_L39_004BFF90(void) {
    if (D_L39_0046491C) {
        D_L39_0046491C = 0;
        D_L39_00443690 = *func_L39_004C1BE8();
        D_L39_00443690.ssl_connect = (s32 (*)(void *))func_L39_004C00E8;
        D_L39_00443690.get_ssl_method = (void *(*)(s32))func_L39_004BFF60;
    }
    return (s32)&D_L39_00443690;
}
/* localdecomp:end func_L39_004BFF90 */

/* localdecomp:start func_L39_004C00E8 */
/* OpenSSL ssl2_connect (s2_clnt.c) */
typedef void (*CB_004C00E8)(void *, s32, s32);

typedef struct HandshakeBuffer_004C04D0 BUF_004C00E8; /* BUF_MEM, laid out by func_L39_004C04D0 */

typedef struct {
    u8 pad0[0x4];
    s32 clear_text;
} Ssl2ConnectView4_004C00E8;

typedef struct {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x54 - 0x50];
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    CB_004C00E8 info_callback;
} CTX_004C00E8;

typedef struct SSL_004C00E8 {
    s32 version;
    s32 type;
    u8 pad8[0x1C - 0x8];
    s32 in_handshake;
    void (*handshake_func)(void);
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    BUF_004C00E8 *init_buf;
    s32 init_num;
    u8 pad44[0x50 - 0x44];
    Ssl2ConnectView4_004C00E8 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xC0 - 0x60];
    CB_004C00E8 info_callback;
    u8 padC4[0xDC - 0xC4];
    CTX_004C00E8 *ctx;
} SSL_004C00E8;

struct SslConnection_004C04D0;
struct SSL_004C09B0;
struct Ssl2SendMasterKeyView6_004C0BD8;
extern void *func_L39_004E5090(void);
extern s32 func_L39_004E5058(void *, s32);
extern void func_L39_004DE0C8(void);
extern s32 *func_0011A6E0(void);
extern BUF_004C00E8 *func_L39_004DB110(void);
extern void func_L39_004DB168(BUF_004C00E8 *);
extern s32 func_L39_004DB1C0(BUF_004C00E8 *, s32);
extern void func_L39_004C3CC0(void);
extern s32 func_L39_004C2068(void *);
extern s32 func_L39_004C09B0(struct SSL_004C09B0 *);
extern s32 func_L39_004C04D0(struct SslConnection_004C04D0 *);
extern s32 func_L39_004C0BD8(struct Ssl2SendMasterKeyView6_004C0BD8 *);
extern s32 func_L39_004C19B8(void *, s32);
extern s32 func_L39_004C0E50(void *);
extern s32 func_L39_004C1318(void *);
extern s32 func_L39_004C1478(void *);
extern s32 func_L39_004C0EC8(void *);
extern void func_L39_004C47F8(void *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl2_connect: Advance the SSLv2 client handshake on ssl. Return 1 on completion or the status
 * of the failed or pending step. */
s32 func_L39_004C00E8(SSL_004C00E8 *ssl) {
    BUF_004C00E8 *buf;
    s32 ret = -1;
    CB_004C00E8 cb = 0;
    s32 new_state, state;

    func_L39_004E5058(func_L39_004E5090(), 2);
    func_L39_004DE0C8();
    *func_0011A6E0() = 0;

    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else {
        cb = ssl->ctx->info_callback;
    }

    ssl->in_handshake++;

    for (;;) {
        state = ssl->state;

        switch (ssl->state) {
        case 0x1000:
        case 0x1003:
        case 0x4000:
        case 0x5000:
            ssl->server = 0;
            if (cb != 0) {
                cb(ssl, 0x10, 1);
            }
            ssl->version = 2;
            ssl->type = 0x1000;
            buf = ssl->init_buf;
            if (buf == 0 && (buf = func_L39_004DB110()) == 0) {
                ret = -1;
                goto end;
            }
            if (!func_L39_004DB1C0(buf, 0x800)) {
                ret = -1;
                goto end;
            }
            ssl->init_buf = buf;
            ssl->state = 0x1010;
            ssl->init_num = 0;
            ssl->ctx->sess_connect++;
            ssl->handshake_func = func_L39_004C3CC0;
            if (!func_L39_004C2068(ssl)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1010:
        case 0x1011:
            ssl->shutdown = 0;
            ret = func_L39_004C09B0((struct SSL_004C09B0 *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1020;
            break;

        case 0x1020:
        case 0x1021:
            ret = func_L39_004C04D0((struct SslConnection_004C04D0 *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            if (!ssl->hit) {
                ssl->state = 0x1030;
                break;
            } else {
                ssl->state = 0x1080;
                break;
            }

        case 0x1030:
        case 0x1031:
            ret = func_L39_004C0BD8((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1080;
            break;

        /* Initialize the record ciphers before exchanging finished messages. */
        case 0x1080:
            if (!func_L39_004C19B8(ssl, 1)) {
                ret = -1;
                goto end;
            }
            ssl->s2->clear_text = 0;
            ssl->state = 0x1040;
            break;

        case 0x1040:
        case 0x1041:
            ret = func_L39_004C0E50(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1060;
            break;

        case 0x1060:
        case 0x1061:
            ret = func_L39_004C1318(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1070;
            break;

        case 0x1070:
        case 0x1071:
            ret = func_L39_004C1478(ssl);
            if (ret <= 0) {
                goto end;
            }
            break;

        /* The server requested a client certificate. */
        case 0x1050:
        case 0x1051:
        case 0x1052:
        case 0x1053:
        case 0x1090:
            ret = func_L39_004C0EC8(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1070;
            break;

        case 3:
            if (ssl->init_buf != 0) {
                func_L39_004DB168(ssl->init_buf);
                ssl->init_buf = 0;
            }
            ssl->init_num = 0;
            func_L39_004C47F8(ssl, 1);
            if (ssl->hit) {
                ssl->ctx->sess_hit++;
            }
            ret = 1;
            ssl->ctx->sess_connect_good++;
            if (cb != 0) {
                cb(ssl, 0x20, 1);
            }
            goto end;

        default:
            func_L39_004BC6C8(0x14, 0x7B, 0xFF, 0, 0);
            return -1;
        }

        if (cb != 0 && ssl->state != state) {
            new_state = ssl->state;
            ssl->state = state;
            cb(ssl, 0x1001, 1);
            ssl->state = new_state;
        }
    }
end:
    ssl->in_handshake--;
    if (cb != 0) {
        cb(ssl, 0x1002, ret);
    }
    return ret;
}
/* localdecomp:end func_L39_004C00E8 */

/* localdecomp:start func_L39_004C04D0 */
typedef struct HandshakeBuffer_004C04D0 {
    s32 pad0;
    u8 *buf;
} HandshakeBuffer_004C04D0;
typedef struct PeerSlot_004C04D0 {
    s32 x509;
} PeerSlot_004C04D0;
typedef struct PeerCert_004C04D0 {
    s32 pad0;
    PeerSlot_004C04D0 *peer_key;
} PeerCert_004C04D0;
typedef struct Session_004C04D0 {
    u8 pad0[0x44];
    s32 session_id_len;
    u8 pad48[0x90 - 0x48];
    PeerCert_004C04D0 *peer_cert;
    s32 peer;
    u8 pad98[0xAC - 0x98];
    s32 cipher;
    u8 padB0[0xB8 - 0xB0];
    s32 cipher_list;
} Session_004C04D0;
typedef struct Ssl2State_004C04D0 {
    u8 pad0[0x90];
    s32 conn_id_len;
    u8 conn_id[0xE8 - 0x94];
    s32 conn_len;
    s32 cert_type;
    s32 cert_len;
    s32 cipher_len;
} Ssl2State_004C04D0;
typedef struct SslContext_004C04D0 {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} SslContext_004C04D0;
typedef struct CipherList_004C04D0 {
    s32 n;
    s32 *d;
} CipherList_004C04D0;
typedef struct SslConnection_004C04D0 {
    s32 version;
    u8 pad4[0x30 - 4];
    s32 state;
    u8 pad34[0x3C - 0x34];
    HandshakeBuffer_004C04D0 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Ssl2State_004C04D0 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    Session_004C04D0 *sess;
    u8 padB4[0xC4 - 0xB4];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    SslContext_004C04D0 *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} SslConnection_004C04D0;
struct Ssl2SendMasterKeyView6_004C0BD8;
extern void func_L39_004C6100(struct Ssl2SendMasterKeyView6_004C0BD8 *, s32);
extern s32 D_L39_004C4130[];
extern s32 func_L39_004C52B0(SslConnection_004C04D0 *, u8 *, s32);
extern s32 func_L39_004C5F70(SslConnection_004C04D0 *, s32, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004DB1C0(HandshakeBuffer_004C04D0 *, s32);
extern s32 func_L39_004CB730(SslConnection_004C04D0 *, s32);
extern s32 func_L39_004C1660(SslConnection_004C04D0 *, s32, s32, u8 *);
extern void *func_L39_004C4270(SslConnection_004C04D0 *, u8 *, s32, s32 *);
extern void func_L39_004CC178(void *, s32 *);
extern s32 func_L39_004CC2C8(void *, s32);
extern void func_L39_004BBBA0(s32);
extern void func_L39_004BBCC0(s32);
extern CipherList_004C04D0 *func_L39_004C4198(SslConnection_004C04D0 *);
extern void func_11D380(void *, void *, s32);

/* ssl2_get_server_hello: Parse the SSLv2 server hello on ssl and select a session cipher. Return
 * 1 on success or a read or handshake error. */
s32 func_L39_004C04D0(SslConnection_004C04D0 *ssl) {
    s32 (*cb)(void *, s32, s32, s32) = 0;
    s32 callback_arg = 0;
    u8 *buf;
    u8 *cursor;
    s32 i;
    u32 j;
    s32 remaining;
    s32 len;
    void *ciphers;
    CipherList_004C04D0 *preferred;

    if (ssl->cb) {
        cb = ssl->cb;
        callback_arg = ssl->arg;
    } else if (ssl->ctx->cb) {
        cb = ssl->ctx->cb;
        callback_arg = ssl->ctx->arg;
    }
    cursor = ssl->init_buf->buf;
    if (ssl->state == 0x1020) {
        i = func_L39_004C52B0(ssl, cursor + ssl->init_num, 11 - ssl->init_num);
        if (i < 11 - ssl->init_num) {
            return func_L39_004C5F70(ssl, 0x6D, i);
        }
        if (*(cursor++) != 4) {
            if (cursor[-1] != 0) {
                func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 0);
                func_L39_004BC6C8(0x14, 0x6D, 0xD4, 0, 0);
            } else {
                func_L39_004BC6C8(0x14, 0x6D, 0xC8, 0, 0);
            }
            return -1;
        }
        ssl->hit = (*(cursor++)) ? 1 : 0;
        ssl->s2->cert_type = *(cursor++);
        i = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        if (i < ssl->version) {
            ssl->version = i;
        }
        j = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        ssl->s2->cert_len = j;
        j = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        ssl->s2->cipher_len = j;
        j = (cursor[0] << 8) | cursor[1];
        cursor += 2;
        if (j > 16) {
            func_L39_004BC6C8(0x14, 0x6D, 0x456, 0, 0);
            return -1;
        }
        ssl->s2->conn_len = j;
        ssl->state = 0x1021;
        ssl->init_num = 0;
    }
    len = ssl->s2->cert_len + ssl->s2->cipher_len + ssl->s2->conn_len;
    remaining = len - ssl->init_num;
    if (!func_L39_004DB1C0(ssl->init_buf, remaining + ssl->init_num)) {
        return -1;
    }
    buf = ssl->init_buf->buf;
    i = func_L39_004C52B0(ssl, buf + ssl->init_num, remaining);
    if (i != remaining) {
        return func_L39_004C5F70(ssl, 0x6D, i);
    }
    cursor = buf;
    if (ssl->hit) {
        if (ssl->s2->cert_len != 0) {
            if (cb) {
                cb(ssl, 0x4004, 0, callback_arg);
            }
            func_L39_004BC6C8(0x14, 0x6D, 0xD8, 0, 0);
            return -1;
        }
        if (ssl->s2->cert_type != 0 && !(ssl->flags & 0x10)) {
            if (cb) {
                cb(ssl, 0x4004, 0, callback_arg);
            }
            func_L39_004BC6C8(0x14, 0x6D, 0xD9, 0, 0);
            return -1;
        }
        if (ssl->s2->cipher_len != 0) {
            if (cb) {
                cb(ssl, 0x4004, 0, callback_arg);
            }
            func_L39_004BC6C8(0x14, 0x6D, 0xDA, 0, 0);
            return -1;
        }
    } else {
        if (ssl->sess->session_id_len != 0) {
            if (func_L39_004CB730(ssl, 0) == 0) {
                func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 0);
                return -1;
            }
        }
        if (func_L39_004C1660(ssl, ssl->s2->cert_type, ssl->s2->cert_len, buf) <= 0) {
            func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 4);
            return -1;
        }
        cursor = buf + ssl->s2->cert_len;
        if (ssl->s2->cipher_len == 0) {
            func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 1);
            func_L39_004BC6C8(0x14, 0x6D, 0xB8, 0, 0);
            return -1;
        }
        ciphers = func_L39_004C4270(ssl, cursor, ssl->s2->cipher_len, &ssl->sess->cipher_list);
        cursor += ssl->s2->cipher_len;
        if (ciphers == 0) {
            func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 0);
            func_L39_004BC6C8(0x14, 0x6D, 0x21, 0, 0);
            return -1;
        }
        func_L39_004CC178(ciphers, D_L39_004C4130);
        preferred = func_L39_004C4198(ssl);
        for (i = 0; i < preferred->n; i++) {
            if (func_L39_004CC2C8(ciphers, preferred->d[i]) >= 0) {
                break;
            }
        }
        if (i >= preferred->n) {
            func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 1);
            func_L39_004BC6C8(0x14, 0x6D, 0xB9, 0, 0);
            return -1;
        }
        ssl->sess->cipher = preferred->d[i];
        if (ssl->sess->peer != 0) {
            func_L39_004BBBA0(ssl->sess->peer);
        }
        func_L39_004BBCC0(ssl->sess->peer_cert->peer_key->x509);
        ssl->sess->peer = ssl->sess->peer_cert->peer_key->x509;
    }
    ssl->s2->conn_id_len = ssl->s2->conn_len;
    func_11D380(ssl->s2->conn_id, cursor, ssl->s2->conn_len);
    return 1;
}
/* localdecomp:end func_L39_004C04D0 */

/* localdecomp:start func_L39_004C09B0 */
/* OpenSSL SSLv2 client_hello (s2_clnt.c), with an info-callback on the error path */
typedef struct SSL_004C09B0 SSL_004C09B0;
typedef void (*CB_004C09B0)(SSL_004C09B0 *, s32, s32, s32);

typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} SESS_004C09B0;

typedef struct {
    u8 pad0[0x6C];
    s32 challenge_length;
    u8 challenge[0x10];
} ClientHelloView2_004C09B0;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004C09B0;

typedef struct {
    u8 pad0[0x80];
    CB_004C09B0 info_callback;
    s32 info_arg;
} CTX_004C09B0;

struct SSL_004C09B0 {
    s32 version;
    u8 pad4[0x2C];
    s32 state;
    u8 pad34[0x8];
    BUF_004C09B0 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x8];
    ClientHelloView2_004C09B0 *s2;
    u8 pad54[0x5C];
    SESS_004C09B0 *session;
    u8 padB4[0x10];
    CB_004C09B0 info_callback;
    s32 info_arg;
    u8 padCC[0x10];
    CTX_004C09B0 *ctx;
};

extern void *func_0011D380(void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern void *func_L39_004C4168(SSL_004C09B0 *);
extern s32 func_L39_004C41D0(SSL_004C09B0 *, void *, u8 *);
extern void *func_L39_004E5090(void);
extern s32 func_L39_004E4FC8(void *, void *, s32);
extern s32 func_L39_004C6020(struct Ssl2SendMasterKeyView6_004C0BD8 *);

/* client_hello: Write the SSLv2 client hello for ssl with its offered ciphers, session ID and
 * challenge. Return the write status or -1. */
s32 func_L39_004C09B0(SSL_004C09B0 *ssl) {
    u8 *buf;
    u8 *p;
    u8 *d;
    s32 i;
    s32 n;
    CB_004C09B0 cb = 0;
    s32 arg = 0;

    buf = ssl->init_buf->data;
    if (ssl->state == 0x1010) {
        if (ssl->session == 0 || ssl->session->ssl_version != ssl->version ||
            ssl->session->not_resumable) {
            if (!func_L39_004CB730((SslConnection_004C04D0 *)ssl, 0)) {
                func_L39_004C6100((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl, 0);
                return -1;
            }
        }

        p = buf;
        d = p + 9;
        *(p++) = 1;
        (p[0] = (u8)((2 >> 8) & 0xff), p[1] = (u8)(2 & 0xff)), p += 2;

        n = func_L39_004C41D0(ssl, func_L39_004C4168(ssl), d);
        d += n;

        if (n == 0) {
            if (ssl->info_callback != 0) {
                cb = ssl->info_callback;
                arg = ssl->info_arg;
            } else if (ssl->ctx->info_callback != 0) {
                cb = ssl->ctx->info_callback;
                arg = ssl->ctx->info_arg;
            }
            if (cb != 0) {
                cb(ssl, 0x4008, 1, arg);
            }
            func_L39_004BC6C8(0x14, 0x65, 0xB5, 0, 0);
            return -1;
        }

        (p[0] = (u8)((n >> 8) & 0xff), p[1] = (u8)(n & 0xff)), p += 2;

        if (ssl->session->session_id_length > 0 && ssl->session->session_id_length <= 0x20) {
            i = ssl->session->session_id_length;
            (p[0] = (u8)((i >> 8) & 0xff), p[1] = (u8)(i & 0xff)), p += 2;
            func_0011D380(d, ssl->session->session_id, i);
            d += i;
        } else {
            (p[0] = (u8)((0 >> 8) & 0xff), p[1] = (u8)(0 & 0xff)), p += 2;
        }

        ssl->s2->challenge_length = 0x10;
        (p[0] = (u8)((0x10 >> 8) & 0xff), p[1] = (u8)(0x10 & 0xff)), p += 2;
        func_L39_004E4FC8(func_L39_004E5090(), ssl->s2->challenge, 0x10);
        memcpy(d, ssl->s2->challenge, 0x10);
        d += 0x10;

        ssl->state = 0x1011;
        ssl->init_num = d - buf;
        ssl->init_off = 0;
    }
    return func_L39_004C6020((struct Ssl2SendMasterKeyView6_004C0BD8 *)ssl);
}
/* localdecomp:end func_L39_004C09B0 */

/* localdecomp:start func_L39_004C0BD8 */
typedef struct Ssl2SendMasterKeyView_004C0BD8 {
    u8 pad0[0x3C];
    s32 (*put_cipher_by_char)(void *cipher, u8 *p);
} Ssl2SendMasterKeyView_004C0BD8;

typedef struct Ssl2SendMasterKeyView2_004C0BD8 {
    s32 length;
    u8 *data;
} Ssl2SendMasterKeyView2_004C0BD8;

typedef struct Ssl2SendMasterKeyView3_004C0BD8 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
} Ssl2SendMasterKeyView3_004C0BD8;

typedef struct Ssl2SendMasterKeyView4_004C0BD8 {
    u8 pad0[0x18];
    unsigned long strength;
} Ssl2SendMasterKeyView4_004C0BD8;

typedef struct Ssl2SendMasterKeyView5_004C0BD8 {
    u8 pad0[4];
    s32 key_arg_length;
    u8 key_arg[8];
    s32 master_key_length;
    u8 master_key[0x7C];
    void *peer_cert;
    u8 pad94[0xAC - 0x94];
    Ssl2SendMasterKeyView4_004C0BD8 *cipher;
} Ssl2SendMasterKeyView5_004C0BD8;

typedef struct Ssl2SendMasterKeyView6_004C0BD8 {
    u8 pad0[8];
    Ssl2SendMasterKeyView_004C0BD8 *method;
    u8 pad0C[0x30 - 0xC];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Ssl2SendMasterKeyView2_004C0BD8 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Ssl2SendMasterKeyView3_004C0BD8 *s2;
    u8 pad54[0xB0 - 0x54];
    Ssl2SendMasterKeyView5_004C0BD8 *session;
    u8 padB4[0x100 - 0xB4];
    long options;
} Ssl2SendMasterKeyView6_004C0BD8;

extern void *func_L39_004E5090(void);
extern s32 func_L39_004CA3D0(void *, void **, void **);
extern void func_L39_004C6100(Ssl2SendMasterKeyView6_004C0BD8 *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L01_004CC758(void *);
extern s32 func_L39_004DE8F8(void *);
extern s32 func_L39_004E4FC8(void *, void *, s32);
extern void *func_0011D380(void *, void *, s32);
extern s32 func_L39_004C18B8(void *, s32, void *, void *, s32);
extern s32 func_L39_004C6020(Ssl2SendMasterKeyView6_004C0BD8 *);

/* ssl2_send_master_key: Prepare the client master key message for ssl and return its write
 * status or -1. */
s32 func_L39_004C0BD8(Ssl2SendMasterKeyView6_004C0BD8 *ssl) {
    void *rng = func_L39_004E5090();
    u8 *buf = ssl->init_buf->data;
    u8 *cursor;
    u8 *payload;
    Ssl2SendMasterKeyView5_004C0BD8 *sess;
    void *cipher;
    void *md;
    s32 i;
    s32 clear;
    s32 enc;
    s32 karg;

    cursor = buf;
    if (ssl->state == 0x1030) {
        if (!func_L39_004CA3D0(ssl->session->cipher, &cipher, &md)) {
            func_L39_004C6100(ssl, 1);
            func_L39_004BC6C8(0x14, 0x66, 0xCE, 0, 0);
            return -1;
        }
        sess = ssl->session;
        *(cursor++) = 2;
        payload = cursor + 9;
        i = ssl->method->put_cipher_by_char(sess->cipher, cursor);
        cursor += i;

        i = func_L01_004CC758(cipher);
        sess->key_arg_length = i;
        if (i > 0) {
            func_L39_004E4FC8(rng, sess->key_arg, i);
        }

        i = func_L39_004DE8F8(cipher);
        sess->master_key_length = i;
        if (i > 0) {
            func_L39_004E4FC8(rng, sess->master_key, i);
        }

        enc = sess->cipher->strength & 0xFF;
        if (enc == 0) {
            enc = i;
        }
        if (i < enc) {
            func_L39_004C6100(ssl, 0);
            func_L39_004BC6C8(0x14, 0x66, 0x8B, 0, 0);
            return -1;
        }
        clear = i - enc;
        cursor[1] = clear;
        cursor[0] = clear >> 8;
        cursor += 2;
        func_0011D380(payload, sess->master_key, clear);
        payload += clear;

        enc = func_L39_004C18B8(sess->peer_cert, enc, &sess->master_key[clear], payload, ssl->s2->ssl2_rollback ? 2 : 1);
        if (enc <= 0) {
            func_L39_004C6100(ssl, 0);
            func_L39_004BC6C8(0x14, 0x66, 0xD0, 0, 0);
            return -1;
        }
        if (ssl->options & 0x8000000) {
            payload[1]++;
        }
        if (ssl->options & 0x10000000) {
            sess->master_key[clear]++;
        }
        cursor[1] = enc;
        cursor[0] = enc >> 8;
        cursor += 2;
        payload += enc;
        karg = sess->key_arg_length;
        cursor[1] = karg;
        cursor[0] = karg >> 8;
        cursor += 2;
        func_0011D380(payload, sess->key_arg, karg);
        payload += karg;

        ssl->state = 0x1031;
        ssl->init_num = payload - buf;
        ssl->init_off = 0;
    }
    return func_L39_004C6020(ssl);
}
/* localdecomp:end func_L39_004C0BD8 */
