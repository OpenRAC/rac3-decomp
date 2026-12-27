#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004C8568 */
typedef struct CertVerifyEncMethod {
    /* 0x00 */ char pad[0x1C];
    /* 0x1C */ s32 (*cert_verify_mac)(void *, s32, u8 *);
} CertVerifyEncMethod;
typedef struct CertVerifyMethod {
    /* 0x00 */ char pad[0x54];
    /* 0x54 */ CertVerifyEncMethod *enc;
} CertVerifyMethod;
typedef struct CertVerifyKey {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 key_type;
    /* 0x08 */ char pad[4];
    /* 0x0C */ s32 key;
} CertVerifyKey;
typedef struct CertVerifySsl {
    char pad0[8]; CertVerifyMethod *meth;
    char pad1[0x24]; s32 state;
    char pad2[8]; struct { s32 f0; u8 *data; } *buf;
    s32 init_num; s32 init_off;
    char pad3[0xC]; char *s3;
    char pad4[0x2C]; struct { s32 f0; struct { s32 f0; CertVerifyKey *key; } *active_key; } *cert;
} CertVerifySsl;
extern s32 rsa_private_encrypt(s32, u8 *, u8 *, s32 *, s32);
extern s32 dsa_method_sign(s32, u8 *, s32, u8 *, s32 *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_do_write(CertVerifySsl *, s32);
/*
 * Sign the handshake transcript with the client key of ssl. Return the CertificateVerify write
 * status or -1.
 */
s32 ssl3_send_cert_verify(CertVerifySsl *ssl) {
    u8 hashes[0x30];
    s32 dsa_len;
    u8 *cursor;
    u8 *header;
    CertVerifyKey *pkey;
    s32 rsa_len;
    u64 payload_len;

    if (ssl->state == 0x1190) {
        header = ssl->buf->data;
        cursor = header + 4;
        pkey = ssl->cert->active_key->key;
        if (ssl->meth->enc->cert_verify_mac(ssl, ((struct Ssl3SendCertVerifyRecord *)ssl->s3)->unk_FC, &hashes[0x10]) == 0) goto err;
        if (pkey->type == 6) {
            if (ssl->meth->enc->cert_verify_mac(ssl, ((struct Ssl3SendCertVerifyRecord *)ssl->s3)->unk_F8, hashes) == 0) goto err;
            rsa_len = rsa_private_encrypt(0x24, hashes, header + 6, (s32 *)pkey->key, 1);
            if (rsa_len <= 0) {
                ERR_put_error(0x14, 0x9A, 0x804, 0, 0);
                goto err;
            }
            header[4] = rsa_len >> 8;
            cursor[1] = rsa_len;
            payload_len = rsa_len + 2;
        } else if (pkey->type == 0x74) {
            if (!dsa_method_sign(pkey->key_type, &hashes[0x10], 0x14, header + 6, &dsa_len, pkey->key)) {
                ERR_put_error(0x14, 0x9A, 0x80A, 0, 0);
                goto err;
            }
            header[4] = dsa_len >> 8;
            cursor[1] = dsa_len;
            payload_len = dsa_len + 2;
        } else {
            ERR_put_error(0x14, 0x9A, 0x9D, 0, 0);
            goto err;
        }
        *header++ = 0xF;
        header[0] = (u8)((payload_len >> 16) & 0xFF);
        header[1] = (u8)((payload_len >> 8) & 0xFF);
        header[2] = (u8)(payload_len & 0xFF);
        ssl->init_num = (s32)payload_len + 4;
        ssl->init_off = 0;
    }
    return ssl3_do_write(ssl, 0x16);
err:
    return -1;
}
/* localdecomp:end func_L39_004C8568 */

/* localdecomp:start func_L39_004C8748 */
typedef struct ClientCertKeyPair {
    void *x509;
    void *privatekey;
} ClientCertKeyPair;

typedef struct ClientCertRecord {
    s32 unk_00;
    ClientCertKeyPair *key;
} ClientCertRecord;

typedef struct ClientCertState {
    char _p0[0x16C];
    s32 cert_req;
} ClientCertState;

struct ClientCertSsl;

typedef struct ClientCertCtx {
    char _p0[0xDC];
    s32 (*client_cert_cb)(struct ClientCertSsl *, void **, void **);
} ClientCertCtx;

typedef struct ClientCertSsl {
    s32 version;
    char _p4[0x18 - 0x4];
    s32 rwstate;
    char _p1C[0x30 - 0x1C];
    s32 state;
    char _p34[0x40 - 0x34];
    s32 init_num;
    s32 init_off;
    char _p48[0x54 - 0x48];
    ClientCertState *s3;
    char _p58[0x84 - 0x58];
    ClientCertRecord *cert;
    char _p88[0xDC - 0x88];
    ClientCertCtx *ctx;
} ClientCertSsl;

extern s32 ssl_use_certificate(ClientCertSsl *, void *);
extern s32 ssl_use_private_key(ClientCertSsl *, void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern unsigned long ssl3_output_cert_chain(ClientCertSsl *, void *);

/*
 * Select client credentials for ssl and send their chain or the appropriate empty response. Return
 * the handshake status.
 */
s32 ssl3_send_client_certificate(ClientCertSsl *ssl) {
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
            if (!ssl_use_certificate(ssl, x509) || !ssl_use_private_key(ssl, pkey)) {
                i = 0;
            }
        } else if (i == 1) {
            i = 0;
            ERR_put_error(0x14, 0x98, 0x6A, 0, 0);
        }
        if (x509 != 0) {
            ssl_dispatch_cert_free(x509);
        }
        if (pkey != 0) {
            ssl_dispatch_key_free(pkey);
        }
        if (i == 0) {
            if (ssl->version == 0x300) {
                ssl->s3->cert_req = 0;
                ssl3_send_alert(ssl, 1, 0x29);
                return 1;
            } else {
                ssl->s3->cert_req = 2;
            }
        }
        ssl->state = 0x1172;
    }
    if (ssl->state == 0x1172) {
        ssl->state = 0x1173;
        l = ssl3_output_cert_chain(ssl, (ssl->s3->cert_req == 2) ? 0 : ssl->cert->key->x509);
        ssl->init_num = l;
        ssl->init_off = 0;
    }
    return ssl3_do_write((CertVerifySsl *)ssl, 0x16);
}
/* localdecomp:end func_L39_004C8748 */

/* localdecomp:start func_L39_004C8950 */
/* OpenSSL ssl3_check_cert_and_algorithm (s3_clnt.c), older layout */
typedef struct {
    void *x509;
    void *privatekey;
} CheckCertKeyPair;

typedef struct {
    s32 peer_cert_type;
    u8 pad4[0x1C];
    void *rsa_a;
    void *rsa_b;
    void *rsa_c;
    void *dh_a;
    void *dh_b;
    u8 pad34[0xC];
    CheckCertKeyPair peer_pkeys[1];
} CheckCertSessCert;

typedef struct {
    u8 pad0[0x90];
    CheckCertSessCert *sess_cert;
} CheckCertSession;

typedef struct {
    u8 pad0[0x10];
    long algorithms;
    long algo_strength;
} CheckCertCipher;

typedef struct {
    u8 pad0[0x15C];
    CheckCertCipher *new_cipher;
} CheckCertState;

typedef struct {
    u8 pad0[0x54];
    CheckCertState *s3;
    u8 pad58[0x58];
    CheckCertSession *session;
} CheckCertSsl;

extern void *ssl_dispatch_signature_type(void *);
extern void *ssl_dispatch_public_key(void *);
extern s32 ssl_key_capabilities(void *, void *);
extern u32 rsa_size(void *);
extern u32 dh_size(void *);
extern void ssl3_send_alert(CheckCertSsl *, s32, s32);

/*
 * Check whether the peer certificates and temporary keys suit the cipher of ssl. Return 1 on
 * success or zero.
 */
s32 ssl3_check_cert_and_algorithm(CheckCertSsl *ssl) {
    s32 i;
    s32 idx;
    long algs;
    long strength;
    CheckCertSessCert *sc;
    void *rsa = 0;
    void *dh;

    sc = ssl->session->sess_cert;
    if (sc == 0) {
        ERR_put_error(0x14, 0x82, 0x9D, 0, 0);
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
    i = ssl_key_capabilities(ssl_dispatch_signature_type(sc->peer_pkeys[idx].x509),
                          ssl_dispatch_public_key(sc->peer_pkeys[idx].x509));

    if ((algs & 0x20) && (i & 0x11) != 0x11) {
        ERR_put_error(0x14, 0x82, 0xAA, 0, 0);
        goto f_err;
    } else if ((algs & 0x40) && (i & 0x12) != 0x12) {
        ERR_put_error(0x14, 0x82, 0xA5, 0, 0);
        goto f_err;
    }
    if ((algs & 0x1) && !((i & 0x21) == 0x21 || rsa != 0)) {
        ERR_put_error(0x14, 0x82, 0xA9, 0, 0);
        goto f_err;
    }
    if ((algs & 0x10) && !((i & 0x44) == 0x44 || dh != 0)) {
        ERR_put_error(0x14, 0x82, 0xA3, 0, 0);
        goto f_err;
    } else if ((algs & 0x2) && (i & 0x104) != 0x104) {
        ERR_put_error(0x14, 0x82, 0xA4, 0, 0);
        goto f_err;
    } else if ((algs & 0x4) && (i & 0x204) != 0x204) {
        ERR_put_error(0x14, 0x82, 0xA2, 0, 0);
        goto f_err;
    }

    if ((algs & 0x100000) && !(i & 0x1000)) {
        if (algs & 0x1) {
            if (rsa == 0 || rsa_size(rsa) > (s32)(strength & 0xFF00)) {
                ERR_put_error(0x14, 0x82, 0xA7, 0, 0);
                goto f_err;
            }
        } else if (algs & 0x16) {
            if (dh == 0 || dh_size(dh) > (s32)(strength & 0xFF00)) {
                ERR_put_error(0x14, 0x82, 0xA6, 0, 0);
                goto f_err;
            }
        } else {
            ERR_put_error(0x14, 0x82, 0xFA, 0, 0);
            goto f_err;
        }
    }
    return 1;
f_err:
    ssl3_send_alert(ssl, 2, 0x28);
    return 0;
}
/* localdecomp:end func_L39_004C8950 */

/* localdecomp:start func_L39_004C8C10 */
typedef struct ReadNBuffer {
    char pad[0x8C];
    s32 left;
    s32 offset;
    u8 *buf;
    s32 len;
} ReadNBuffer;
typedef struct ReadNSsl {
    char pad0[0xC];
    void *rbio;
    char pad10[8];
    s32 rwstate;
    char pad1C[0x2C];
    u8 *packet;
    u32 packet_length;
    char pad50[4];
    ReadNBuffer *s3;
    s32 read_ahead;
} ReadNSsl;
extern void *mp_memcpy(void *, const void *, unsigned int);
extern s32 *libc_context_slot(void);
extern s32 BIO_read(void *, u8 *, s32);

/*
 * Collect count packet bytes from ssl, extending the packet if requested and reading ahead up to
 * limit. Return count or the I/O status.
 */
s32 ssl3_read_n(ReadNSsl *ssl, s32 count, s32 limit, s32 extend) {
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
                mp_memcpy(ssl->s3->buf, ssl->packet, newb + offset);
        } else if (ssl->s3->offset != 0) {
            mp_memcpy(ssl->s3->buf, &ssl->s3->buf[ssl->s3->offset], newb);
            ssl->s3->offset = 0;
        }
        ssl->s3->left = 0;
    } else {
        newb = 0;
    }

    ssl->packet = ssl->s3->buf;

    while (newb < count) {
        *libc_context_slot() = 0;
        if (ssl->rbio != 0) {
            ssl->rwstate = 3;
            received = BIO_read(ssl->rbio, &ssl->s3->buf[offset + newb], limit - newb);
        } else {
            ERR_put_error(0x14, 0x96, 0xD3, 0, 0);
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
typedef struct GetRecordEncMethod {
    /* 0x00 */ s32 (*enc)(void *, s32);
    /* 0x04 */ s32 (*mac)(void *, u8 *, s32);
} GetRecordEncMethod;
typedef struct GetRecordMethod {
    /* 0x00 */ char pad[0x54];
    /* 0x54 */ GetRecordEncMethod *ssl3_enc;
} GetRecordMethod;
typedef struct GetRecordData {
    /* 0x00 */ s32 type;
    /* 0x04 */ u32 length;
    /* 0x08 */ u32 off;
    /* 0x0C */ u8 *data;
    /* 0x10 */ u8 *input;
} GetRecordData;
typedef struct GetRecordState {
    /* 0x00 */ char pad[0x98];
    /* 0x98 */ u32 rbuf_len;
    /* 0x9C */ char pad2[0x18];
    /* 0xB4 */ GetRecordData rrec;
} GetRecordState;
typedef struct GetRecordSsl {
    /* 0x000 */ s32 version;
    /* 0x004 */ char pad4[4];
    /* 0x008 */ GetRecordMethod *method;
    /* 0x00C */ char pad0C[0x2C];
    /* 0x038 */ s32 rstate;
    /* 0x03C */ char pad3C[0xC];
    /* 0x048 */ u8 *packet;
    /* 0x04C */ u32 packet_length;
    /* 0x050 */ char pad50[4];
    /* 0x054 */ GetRecordState *s3;
    /* 0x058 */ char pad58[0x10];
    /* 0x068 */ u32 mac_size;
    /* 0x06C */ s32 expand;
    /* 0x070 */ s32 read_hash;
    /* 0x074 */ char pad74[0x3C];
    /* 0x0B0 */ void *session;
    /* 0x0B4 */ char padB4[0x4C];
    /* 0x100 */ u64 options;
    /* 0x108 */ s32 first_packet;
} GetRecordSsl;
struct ReadNSsl;
extern s32 ssl3_read_n(struct ReadNSsl *, s32, s32, s32);
extern s32 ssl3_grow_read_buffer(void *, u32);
extern s32 mp_memcmp(const void *, const void *, u32);

/*
 * Parse and authenticate the next SSLv3 record on ssl. Return 1 when available or the read or
 * alert status.
 */
s32 ssl3_get_record(GetRecordSsl *ssl) {
    GetRecordData *rr;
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
        n = ssl3_read_n((struct ReadNSsl *)ssl, 5, 0x4805, 0);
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
            ERR_put_error(0x14, 0x8F, 0x10B, 0, 0);
            ssl->version = version;
            al = 0x46;
            goto f_err;
        }
        if ((version >> 8) != 3) {
            ERR_put_error(0x14, 0x8F, 0x10B, 0, 0);
            goto err;
        }
        if (rr->length > 0x4800 + extra) {
            al = 0x16;
            ERR_put_error(0x14, 0x8F, 0xC6, 0, 0);
            goto f_err;
        }
        if (rr->length > ssl->s3->rbuf_len - 5) {
            if (!ssl3_grow_read_buffer(ssl, rr->length + 5)) {
                ERR_put_error(0x14, 0x8F, 0x21, 0, 0);
                al = 0x50;
                goto f_err;
            }
        }
        ssl->rstate = 0xF1;
    }
    if (ssl->rstate == 0xF1) {
        if (rr->length > ssl->packet_length - 5) {
            i = rr->length;
            n = ssl3_read_n((struct ReadNSsl *)ssl, i, i, 1);
            if (n <= 0) return n;
        }
        ssl->rstate = 0xF0;
    }
    rr->input = ssl->packet + 5;
    ssl->rstate = 0xF0;
    if (rr->length > 0x4800 + extra) {
        al = 0x16;
        ERR_put_error(0x14, 0x8F, 0x96, 0, 0);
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
            ERR_put_error(0x14, 0x8F, 0xCD, 0, 0);
            goto f_err;
        }
        if (rr->length < mac_size) {
            al = 0x32;
            ERR_put_error(0x14, 0x8F, 0xA0, 0, 0);
            goto f_err;
        }
        rr->length -= mac_size;
        i = ssl->method->ssl3_enc->mac(ssl, md, 0);
        if (mp_memcmp(md, rr->data + rr->length, mac_size) != 0) {
            al = 0x14;
            ERR_put_error(0x14, 0x8F, 0x71, 0, 0);
            ret = -1;
            goto f_err;
        }
    }
    if (rr->length > 0x4000 + extra) {
        al = 0x16;
        ERR_put_error(0x14, 0x8F, 0x92, 0, 0);
        goto f_err;
    }
    rr->off = 0;
    ssl->packet_length = 0;
    if (rr->length == 0) goto again;
    return 1;
f_err:
    ssl3_send_alert((void *)ssl, 2, al);
err:
    return ret;
}
/* localdecomp:end func_L39_004C8E30 */
