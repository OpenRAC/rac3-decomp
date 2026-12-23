#include "common.h"

/* localdecomp:start func_L39_004C8568 */
typedef struct SslEncryptionMethod_004C8568 { char pad[0x1C]; s32 (*cert_verify_mac)(void *, s32, u8 *); } SslEncryptionMethod_004C8568;
typedef struct SslMethod_004C8568 { char pad[0x54]; SslEncryptionMethod_004C8568 *enc; } SslMethod_004C8568;
typedef struct PrivateKey_004C8568 { s32 type; s32 key_type; char pad[4]; s32 key; } PrivateKey_004C8568;
typedef struct SslConnection_004C8568 {
    char pad0[8]; SslMethod_004C8568 *meth;
    char pad1[0x24]; s32 state;
    char pad2[8]; struct { s32 f0; u8 *data; } *buf;
    s32 init_num; s32 init_off;
    char pad3[0xC]; char *s3;
    char pad4[0x2C]; struct { s32 f0; struct { s32 f0; PrivateKey_004C8568 *key; } *active_key; } *cert;
} SslConnection_004C8568;
extern s32 func_L39_004EA938(s32, u8 *, u8 *, s32 *, s32);
extern s32 func_L39_004DD938(s32, u8 *, s32, u8 *, s32 *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004CA180(SslConnection_004C8568 *, s32);
/* ssl3_send_cert_verify: Sign the handshake transcript with the client key of ssl. Return the
 * CertificateVerify write status or -1. */
s32 func_L39_004C8568(SslConnection_004C8568 *ssl) {
    u8 hashes[0x30];
    s32 dsa_len;
    u8 *cursor;
    u8 *header;
    PrivateKey_004C8568 *pkey;
    s32 rsa_len;
    u64 payload_len;

    if (ssl->state == 0x1190) {
        header = ssl->buf->data;
        cursor = header + 4;
        pkey = ssl->cert->active_key->key;
        if (ssl->meth->enc->cert_verify_mac(ssl, *(s32 *)(ssl->s3 + 0xFC), &hashes[0x10]) == 0) goto err;
        if (pkey->type == 6) {
            if (ssl->meth->enc->cert_verify_mac(ssl, *(s32 *)(ssl->s3 + 0xF8), hashes) == 0) goto err;
            rsa_len = func_L39_004EA938(0x24, hashes, header + 6, (s32 *)pkey->key, 1);
            if (rsa_len <= 0) {
                func_L39_004BC6C8(0x14, 0x9A, 0x804, 0, 0);
                goto err;
            }
            header[4] = rsa_len >> 8;
            cursor[1] = rsa_len;
            payload_len = rsa_len + 2;
        } else if (pkey->type == 0x74) {
            if (!func_L39_004DD938(pkey->key_type, &hashes[0x10], 0x14, header + 6, &dsa_len, pkey->key)) {
                func_L39_004BC6C8(0x14, 0x9A, 0x80A, 0, 0);
                goto err;
            }
            header[4] = dsa_len >> 8;
            cursor[1] = dsa_len;
            payload_len = dsa_len + 2;
        } else {
            func_L39_004BC6C8(0x14, 0x9A, 0x9D, 0, 0);
            goto err;
        }
        *header++ = 0xF;
        header[0] = (u8)((payload_len >> 16) & 0xFF);
        header[1] = (u8)((payload_len >> 8) & 0xFF);
        header[2] = (u8)(payload_len & 0xFF);
        ssl->init_num = (s32)payload_len + 4;
        ssl->init_off = 0;
    }
    return func_L39_004CA180(ssl, 0x16);
err:
    return -1;
}
/* localdecomp:end func_L39_004C8568 */

/* localdecomp:start func_L39_004C8748 */
typedef struct CertKeyPair_004C8748 {
    void *x509;
    void *privatekey;
} CertKeyPair_004C8748;

typedef struct Certificate_004C8748 {
    s32 f0;
    CertKeyPair_004C8748 *key;
} Certificate_004C8748;

typedef struct Ssl3State_004C8748 {
    char _p0[0x16C];
    s32 cert_req;
} Ssl3State_004C8748;

struct SslConnection_004C8748;

typedef struct SslContext_004C8748 {
    char _p0[0xDC];
    s32 (*client_cert_cb)(struct SslConnection_004C8748 *, void **, void **);
} SslContext_004C8748;

typedef struct SslConnection_004C8748 {
    s32 version;
    char _p4[0x18 - 0x4];
    s32 rwstate;
    char _p1C[0x30 - 0x1C];
    s32 state;
    char _p34[0x40 - 0x34];
    s32 init_num;
    s32 init_off;
    char _p48[0x54 - 0x48];
    Ssl3State_004C8748 *s3;
    char _p58[0x84 - 0x58];
    Certificate_004C8748 *cert;
    char _p88[0xDC - 0x88];
    SslContext_004C8748 *ctx;
} SslConnection_004C8748;

extern s32 func_L39_004C4F48(SslConnection_004C8748 *, void *);
extern s32 func_L39_004C5000(SslConnection_004C8748 *, void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BC420(void *);
extern unsigned long func_L39_004EB100(SslConnection_004C8748 *, void *);

/* ssl3_send_client_certificate: Select client credentials for ssl and send their chain or the
 * appropriate empty response. Return the handshake status. */
s32 func_L39_004C8748(SslConnection_004C8748 *ssl) {
    void *x509 = 0;
    void *pkey = 0;
    s32 i;
    unsigned long l;

    if (ssl->state == 0x1170) {
        if (ssl->cert == 0 || ssl->cert->key->x509 == 0 || ssl->cert->key->privatekey == 0) {
            ssl->state = 0x1171;
        } else {
            ssl->state = 0x1172;
        }
    }
    if (ssl->state == 0x1171) {
        i = 0;
        if (ssl->ctx->client_cert_cb != 0) {
            i = ssl->ctx->client_cert_cb(ssl, &x509, &pkey);
        }
        if (i < 0) {
            ssl->rwstate = 4;
            return -1;
        }
        ssl->rwstate = 1;
        if (i == 1 && pkey != 0 && x509 != 0) {
            ssl->state = 0x1171;
            if (!func_L39_004C4F48(ssl, x509) || !func_L39_004C5000(ssl, pkey)) {
                i = 0;
            }
        } else if (i == 1) {
            i = 0;
            func_L39_004BC6C8(0x14, 0x98, 0x6A, 0, 0);
        }
        if (x509 != 0) {
            func_L39_004BBBA0(x509);
        }
        if (pkey != 0) {
            func_L39_004BC420(pkey);
        }
        if (i == 0) {
            if (ssl->version == 0x300) {
                ssl->s3->cert_req = 0;
                func_L39_004C9F50(ssl, 1, 0x29);
                return 1;
            } else {
                ssl->s3->cert_req = 2;
            }
        }
        ssl->state = 0x1172;
    }
    if (ssl->state == 0x1172) {
        ssl->state = 0x1173;
        l = func_L39_004EB100(ssl, (ssl->s3->cert_req == 2) ? 0 : ssl->cert->key->x509);
        ssl->init_num = (s32)l;
        ssl->init_off = 0;
    }
    return func_L39_004CA180((SslConnection_004C8568 *)ssl, 0x16);
}
/* localdecomp:end func_L39_004C8748 */

/* localdecomp:start func_L39_004C8950 */
/* OpenSSL ssl3_check_cert_and_algorithm (s3_clnt.c), older layout */
typedef struct {
    void *x509;
    void *privatekey;
} PK_004C8950;

typedef struct {
    s32 peer_cert_type;
    u8 pad4[0x1C];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    PK_004C8950 peer_pkeys[1];
} SC_004C8950;

typedef struct {
    u8 pad0[0x90];
    SC_004C8950 *sess_cert;
} SESS_004C8950;

typedef struct {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} CIPH_004C8950;

typedef struct {
    u8 pad0[0x15C];
    CIPH_004C8950 *new_cipher;
} Ssl3CheckCertAndAlgorithmView_004C8950;

typedef struct {
    u8 pad0[0x54];
    Ssl3CheckCertAndAlgorithmView_004C8950 *s3;
    u8 pad58[0x58];
    SESS_004C8950 *session;
} SSL_004C8950;

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BBD08(void *);
extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004CC0B0(void *, void *);
extern u32 func_L39_004EA5A8(void *);
extern u32 func_L39_004DD2D8(void *);
extern void func_L39_004C9F50(SSL_004C8950 *, s32, s32);

/* ssl3_check_cert_and_algorithm: Check whether the peer certificates and temporary keys suit the
 * cipher of ssl. Return 1 on success or zero. */
s32 func_L39_004C8950(SSL_004C8950 *ssl) {
    s32 i;
    s32 idx;
    long algs;
    long strength;
    SC_004C8950 *sc;
    void *rsa = 0;
    void *dh;

    sc = ssl->session->sess_cert;
    if (sc == 0) {
        func_L39_004BC6C8(0x14, 0x82, 0x9D, 0, 0);
        return 0;
    }

    algs = ssl->s3->new_cipher->algorithms;
    strength = ssl->s3->new_cipher->algo_strength;

    if (algs & 0x300) {
        return 1;
    }

    if (algs & 0x100000) {
        if ((s32)(strength & 0xFF00) == 0x400) {
            rsa = sc->rsa_c;
        }
        if (rsa == 0) {
            rsa = sc->rsa_b;
        }
        dh = sc->dh_b;
    } else {
        rsa = sc->rsa_a;
        dh = sc->dh_a;
    }

    idx = sc->peer_cert_type;
    i = func_L39_004CC0B0(func_L39_004BBD08(sc->peer_pkeys[idx].x509),
                          func_L39_004BBDE0(sc->peer_pkeys[idx].x509));

    if ((algs & 0x20) && (i & 0x11) != 0x11) {
        func_L39_004BC6C8(0x14, 0x82, 0xAA, 0, 0);
        goto f_err;
    } else if ((algs & 0x40) && (i & 0x12) != 0x12) {
        func_L39_004BC6C8(0x14, 0x82, 0xA5, 0, 0);
        goto f_err;
    }
    if ((algs & 0x1) && !((i & 0x21) == 0x21 || rsa != 0)) {
        func_L39_004BC6C8(0x14, 0x82, 0xA9, 0, 0);
        goto f_err;
    }
    if ((algs & 0x10) && !((i & 0x44) == 0x44 || dh != 0)) {
        func_L39_004BC6C8(0x14, 0x82, 0xA3, 0, 0);
        goto f_err;
    } else if ((algs & 0x2) && (i & 0x104) != 0x104) {
        func_L39_004BC6C8(0x14, 0x82, 0xA4, 0, 0);
        goto f_err;
    } else if ((algs & 0x4) && (i & 0x204) != 0x204) {
        func_L39_004BC6C8(0x14, 0x82, 0xA2, 0, 0);
        goto f_err;
    }

    if ((algs & 0x100000) && !(i & 0x1000)) {
        if (algs & 0x1) {
            if (rsa == 0 || func_L39_004EA5A8(rsa) > (s32)(strength & 0xFF00)) {
                func_L39_004BC6C8(0x14, 0x82, 0xA7, 0, 0);
                goto f_err;
            }
        } else if (algs & 0x16) {
            if (dh == 0 || func_L39_004DD2D8(dh) > (s32)(strength & 0xFF00)) {
                func_L39_004BC6C8(0x14, 0x82, 0xA6, 0, 0);
                goto f_err;
            }
        } else {
            func_L39_004BC6C8(0x14, 0x82, 0xFA, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    func_L39_004C9F50(ssl, 2, 0x28);
    return 0;
}
/* localdecomp:end func_L39_004C8950 */

/* localdecomp:start func_L39_004C8C10 */
typedef struct Ssl3ReadNView_004C8C10 {
    char pad[0x8C];
    s32 left;
    s32 offset;
    u8 *buf;
    s32 len;
} Ssl3ReadNView_004C8C10;
typedef struct Ssl3GetRecordView6_004C8E30 {
    char pad0[0xC];
    void *rbio;
    char pad10[8];
    s32 rwstate;
    char pad1C[0x2C];
    u8 *packet;
    u32 packet_length;
    char pad50[4];
    Ssl3ReadNView_004C8C10 *s3;
    s32 read_ahead;
} Ssl3GetRecordView6_004C8E30;
extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004DAB90(void *, u8 *, s32);

/* ssl3_read_n: Collect count packet bytes from ssl, extending the packet if requested and
 * reading ahead up to limit. Return count or the I/O status. */
s32 func_L39_004C8C10(Ssl3GetRecordView6_004C8E30 *ssl, s32 count, s32 limit, s32 extend) {
    s32 received, offset, newb;

    if (ssl->s3->left >= count) {
        if (extend) {
            ssl->packet_length += count;
        } else {
            ssl->packet = &ssl->s3->buf[ssl->s3->offset];
            ssl->packet_length = count;
        }
        ssl->s3->left -= count;
        ssl->s3->offset += count;
        return count;
    }

    if (!ssl->read_ahead) limit = count;
    if (limit > ssl->s3->len) limit = ssl->s3->len;

    offset = 0;
    if (ssl->s3->left != 0 || (ssl->packet_length != 0 && extend)) {
        newb = ssl->s3->left;
        if (extend) {
            offset = ssl->packet_length;
            if (ssl->packet != ssl->s3->buf)
                func_0011D380(ssl->s3->buf, ssl->packet, newb + offset);
        } else if (ssl->s3->offset != 0) {
            func_0011D380(ssl->s3->buf, &ssl->s3->buf[ssl->s3->offset], newb);
            ssl->s3->offset = 0;
        }
        ssl->s3->left = 0;
    } else {
        newb = 0;
    }

    ssl->packet = ssl->s3->buf;

    while (newb < count) {
        *func_0011A6E0() = 0;
        if (ssl->rbio != 0) {
            ssl->rwstate = 3;
            received = func_L39_004DAB90(ssl->rbio, &ssl->s3->buf[offset + newb], limit - newb);
        } else {
            func_L39_004BC6C8(0x14, 0x96, 0xD3, 0, 0);
            received = -1;
        }
        if (received <= 0) {
            ssl->s3->left += newb;
            return received;
        }
        newb += received;
    }

    if (newb > count) {
        ssl->s3->offset = count + offset;
        ssl->s3->left = newb - count;
    } else {
        ssl->s3->offset = 0;
        ssl->s3->left = 0;
    }

    if (extend)
        ssl->packet_length += count;
    else
        ssl->packet_length += count;
    ssl->rwstate = 1;
    return count;
}
/* localdecomp:end func_L39_004C8C10 */

/* localdecomp:start func_L39_004C8E30 */
/* OpenSSL ssl3_get_record (s3_pkt.c), 0.9.6 layout */
typedef struct Ssl3GetRecordView_004C8E30 { s32 (*enc)(void *, s32); s32 (*mac)(void *, u8 *, s32); } Ssl3GetRecordView_004C8E30;
typedef struct Ssl3GetRecordView2_004C8E30 { char pad[0x54]; Ssl3GetRecordView_004C8E30 *ssl3_enc; } Ssl3GetRecordView2_004C8E30;
typedef struct Ssl3GetRecordView3_004C8E30 { s32 type; u32 length; u32 off; u8 *data; u8 *input; } Ssl3GetRecordView3_004C8E30;
typedef struct Ssl3GetRecordView4_004C8E30 { char pad[0x98]; u32 rbuf_len; char pad2[0x18]; Ssl3GetRecordView3_004C8E30 rrec; } Ssl3GetRecordView4_004C8E30;
typedef struct Ssl3GetRecordView5_004C8E30 {
    s32 version; char pad4[4]; Ssl3GetRecordView2_004C8E30 *method; char pad0C[0x2C];
    s32 rstate; char pad3C[0xC]; u8 *packet; u32 packet_length; char pad50[4];
    Ssl3GetRecordView4_004C8E30 *s3; char pad58[0x10];
    u32 mac_size; s32 expand; s32 read_hash; char pad74[0x3C];
    void *session; char padB4[0x4C]; u64 options; s32 first_packet;
} Ssl3GetRecordView5_004C8E30;
struct Ssl3GetRecordView6_004C8E30;
extern s32 func_L39_004C8C10(struct Ssl3GetRecordView6_004C8E30 *, s32, s32, s32);
extern s32 func_L39_004C22B0(void *, u32);
extern s32 func_0011D2EC(const void *, const void *, u32);

/* ssl3_get_record: Parse and authenticate the next SSLv3 record on ssl. Return 1 when available
 * or the read or alert status. */
s32 func_L39_004C8E30(Ssl3GetRecordView5_004C8E30 *ssl) {
    Ssl3GetRecordView3_004C8E30 *rr;
    void *sess;
    u8 *p;
    u8 md[0x20];
    s16 version;
    s32 n, i, ret = -1, al, clear = 0;
    u32 extra;
    u32 mac_size;
    s32 ssl_major, ssl_minor;

    rr = &ssl->s3->rrec;
    sess = ssl->session;
    if (ssl->options & 0x20) extra = 0x4000; else extra = 0;
again:
    if (ssl->rstate != 0xF1 || ssl->packet_length < 5) {
        n = func_L39_004C8C10((struct Ssl3GetRecordView6_004C8E30 *)ssl, 5, 0x4805, 0);
        if (n <= 0) return n;
        ssl->rstate = 0xF1;
        p = ssl->packet;
        rr->type = *(p++);
        ssl_major = *(p++);
        ssl_minor = *(p++);
        version = (ssl_major << 8) | ssl_minor;
        rr->length = (p[0] << 8) | p[1];
        if (ssl->first_packet) {
            ssl->first_packet = 0;
        } else if (version != ssl->version) {
            func_L39_004BC6C8(0x14, 0x8F, 0x10B, 0, 0);
            ssl->version = version;
            al = 0x46;
            goto f_err;
        }
        if ((version >> 8) != 3) {
            func_L39_004BC6C8(0x14, 0x8F, 0x10B, 0, 0);
            goto err;
        }
        if (rr->length > 0x4800 + extra) {
            al = 0x16;
            func_L39_004BC6C8(0x14, 0x8F, 0xC6, 0, 0);
            goto f_err;
        }
        if (rr->length > ssl->s3->rbuf_len - 5) {
            if (!func_L39_004C22B0(ssl, rr->length + 5)) {
                func_L39_004BC6C8(0x14, 0x8F, 0x21, 0, 0);
                al = 0x50;
                goto f_err;
            }
        }
        ssl->rstate = 0xF1;
    }
    if (ssl->rstate == 0xF1) {
        if (rr->length > ssl->packet_length - 5) {
            i = rr->length;
            n = func_L39_004C8C10((struct Ssl3GetRecordView6_004C8E30 *)ssl, i, i, 1);
            if (n <= 0) return n;
        }
        ssl->rstate = 0xF0;
    }
    rr->input = ssl->packet + 5;
    ssl->rstate = 0xF0;
    if (rr->length > 0x4800 + extra) {
        al = 0x16;
        func_L39_004BC6C8(0x14, 0x8F, 0x96, 0, 0);
        goto f_err;
    }
    rr->data = rr->input;
    if (!ssl->method->ssl3_enc->enc(ssl, 0)) {
        al = 0x33;
        goto f_err;
    }
    if (sess == 0 || ssl->read_hash == 0 || ssl->expand == 0) clear = 1;
    if (!clear) {
        mac_size = ssl->mac_size;
        if (rr->length > 0x4400 + extra + mac_size) {
            al = 0x16;
            func_L39_004BC6C8(0x14, 0x8F, 0xCD, 0, 0);
            goto f_err;
        }
        if (rr->length < mac_size) {
            al = 0x32;
            func_L39_004BC6C8(0x14, 0x8F, 0xA0, 0, 0);
            goto f_err;
        }
        rr->length -= mac_size;
        i = ssl->method->ssl3_enc->mac(ssl, md, 0);
        if (func_0011D2EC(md, rr->data + rr->length, mac_size) != 0) {
            al = 0x14;
            func_L39_004BC6C8(0x14, 0x8F, 0x71, 0, 0);
            ret = -1;
            goto f_err;
        }
    }
    if (rr->length > 0x4000 + extra) {
        al = 0x16;
        func_L39_004BC6C8(0x14, 0x8F, 0x92, 0, 0);
        goto f_err;
    }
    rr->off = 0;
    ssl->packet_length = 0;
    if (rr->length == 0) goto again;
    return 1;
f_err:
    func_L39_004C9F50((void *)ssl, 2, al);
err:
    return ret;
}
/* localdecomp:end func_L39_004C8E30 */
