#include "common.h"

/* localdecomp:start func_L39_004C4F48 */
extern void *func_L39_004C3428(void);
extern void func_L39_004C3498(void *);
extern s32 func_L39_004C50B8(void *, void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct SslUseCertificateView_004C4F48 { s32 pad[0x28]; void *cert; } SslUseCertificateView_004C4F48;
typedef struct SslUseCertificateView2_004C4F48 {
    s32 pad0[0x21];
    void *cert;
    s32 pad1[0x15];
    SslUseCertificateView_004C4F48 *ctx;
} SslUseCertificateView2_004C4F48;

/* ssl_use_certificate: Give ssl a private certificate container if needed. Return 1 if
 * certificate was installed or zero. */
s32 func_L39_004C4F48(SslUseCertificateView2_004C4F48 *ssl, void *certificate) {
    void *private_cert;
    if (certificate == 0) {
        func_L39_004BC6C8(0x14, 0xC7, 0x23, 0, 0);
        return 0;
    }
    if (ssl->cert == 0 || ssl->cert == ssl->ctx->cert) {
        private_cert = func_L39_004C3428();
        if (private_cert == 0) {
            func_L39_004BC6C8(0x14, 0xC7, 0x21, 0, 0);
            return 0;
        }
        if (ssl->cert != 0) {
            func_L39_004C3498(ssl->cert);
        }
        ssl->cert = private_cert;
        return func_L39_004C50B8(private_cert, certificate);
    }
    return func_L39_004C50B8(ssl->cert, certificate);
}
/* localdecomp:end func_L39_004C4F48 */

/* localdecomp:start func_L39_004C5000 */
extern s32 func_L39_004EC870(void *, void *);

/* ssl_use_private_key: Give ssl a private certificate container if needed. Return 1 if key was
 * installed or zero. */
s32 func_L39_004C5000(SslUseCertificateView2_004C4F48 *ssl, void *key) {
    void *private_cert;
    if (key == 0) {
        func_L39_004BC6C8(0x14, 0xCA, 0x23, 0, 0);
        return 0;
    }
    if (ssl->cert == 0 || ssl->cert == ssl->ctx->cert) {
        private_cert = func_L39_004C3428();
        if (private_cert == 0) {
            func_L39_004BC6C8(0x14, 0xCA, 0x21, 0, 0);
            return 0;
        }
        if (ssl->cert != 0) {
            func_L39_004C3498(ssl->cert);
        }
        ssl->cert = private_cert;
        return func_L39_004EC870(private_cert, key);
    }
    return func_L39_004EC870(ssl->cert, key);
}
/* localdecomp:end func_L39_004C5000 */

/* localdecomp:start func_L39_004C50B8 */
/* OpenSSL ssl_set_cert(CERT *c, X509 *x) */
typedef struct {
    s32 type;
    char _p4[0x8];
    void *rsa;
} PKEY_004C50B8;
typedef struct {
    void *x509;
    PKEY_004C50B8 *privatekey;
} CPK_004C50B8;
typedef struct {
    char _p0[0x4];
    CPK_004C50B8 *key;
    s32 valid;
    char _pC[0x40 - 0xC];
    CPK_004C50B8 pkeys[5];
} CERT_004C50B8;

extern void *func_L39_004BBDE0(void *);
extern s32 func_L39_004EB798(void *, void *);
extern void func_L39_004CBFC8(void *, void *);
extern void func_L39_004DE0C8(void);
extern s32 func_L39_004EABF0(void *);
extern s32 func_L39_004BC3D8(void *, void *);
extern void func_L39_004BC420(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004BBCC0(void *);

/* ssl_set_cert: Check certificate against its key slot in container and retain it. Return 1 on
 * success or zero. */
s32 func_L39_004C50B8(void *container, void *certificate) {
    CERT_004C50B8 *cert = container;
    void *pkey;
    s32 i, ok = 0, bad = 0;

    pkey = func_L39_004BBDE0(certificate);
    if (pkey == 0) {
        func_L39_004BC6C8(0x14, 0xBF, 0x10C, 0, 0);
        return 0;
    }
    i = func_L39_004EB798(certificate, pkey);
    if (i < 0) {
        func_L39_004BC6C8(0x14, 0xBF, 0xF7, 0, 0);
        return 0;
    }
    if (cert->pkeys[i].privatekey != 0) {
        func_L39_004CBFC8(pkey, cert->pkeys[i].privatekey);
        func_L39_004DE0C8();
        if (cert->pkeys[i].privatekey->type == 6 &&
            (func_L39_004EABF0(cert->pkeys[i].privatekey->rsa) & 1)) {
            ok = 1;
        } else if (!func_L39_004BC3D8(certificate, cert->pkeys[i].privatekey)) {
            if (i == 3 || i == 4) {
                i = (i == 3) ? 4 : 3;
                if (cert->pkeys[i].privatekey == 0) {
                    ok = 1;
                } else {
                    if (!func_L39_004BC3D8(certificate, cert->pkeys[i].privatekey))
                        bad = 1;
                    else
                        ok = 1;
                }
            } else {
                bad = 1;
            }
        } else {
            ok = 1;
        }
    } else {
        ok = 1;
    }
    if (bad) {
        func_L39_004BC420(cert->pkeys[i].privatekey);
        cert->pkeys[i].privatekey = 0;
    }
    if (cert->pkeys[i].x509 != 0)
        func_L39_004BBBA0(cert->pkeys[i].x509);
    func_L39_004BBCC0(certificate);
    cert->pkeys[i].x509 = certificate;
    cert->key = &cert->pkeys[i];
    cert->valid = 0;
    return 1;
}
/* localdecomp:end func_L39_004C50B8 */

/* localdecomp:start func_L39_004C5260 */
typedef struct {
    char _p0[0x48];
    s32 remaining;
    char _p4C[0x54 - 0x4C];
    s32 offset;
} Ssl2PeekView2_004C5260;
typedef struct {
    char _p0[0x50];
    Ssl2PeekView2_004C5260 *ssl2;
} Ssl2PeekView3_004C5260;

struct Ssl2ReadView_004C52B0;
extern s32 func_L39_004C52B0(struct Ssl2ReadView_004C52B0 *, u8 *, s32);

/* ssl2_peek: Read up to length bytes into buf and restore the SSLv2 cursor on ssl. Return the
 * read result. */
s32 func_L39_004C5260(Ssl2PeekView3_004C5260 *ssl, u8 *buf, s32 length) {
    s32 read_count = func_L39_004C52B0((struct Ssl2ReadView_004C52B0 *)ssl, buf, length);

    if (read_count > 0) {
        ssl->ssl2->remaining += read_count;
        ssl->ssl2->offset -= read_count;
    }
    return read_count;
}
/* localdecomp:end func_L39_004C5260 */

/* localdecomp:start func_L39_004C52B0 */
typedef struct {
    s32 three_byte_header;  /* 0x00 */
    s32 clear_text;         /* 0x04 */
    s32 escape;             /* 0x08 */
    u8 pad0C[0x24];
    u8 *rbuf;               /* 0x30 */
    u8 pad34[0xC];
    s32 padding;            /* 0x40 */
    u32 rlength;            /* 0x44 */
    s32 ract_data_length;   /* 0x48 */
    u8 pad4C[0x8];
    u8 *ract_data;          /* 0x54 */
    u8 pad58[0x4];
    u8 *mac_data;           /* 0x5C */
    u8 *pad_data;           /* 0x60 */
    u8 pad64[0x74];
    u64 read_sequence;      /* 0xD8 */
} Ssl2ReadView2_004C52B0;

typedef struct {
    u8 pad0[0x88];
    void (*cb)(void *, s32, void *);  /* 0x88 */
    void *cb_arg;                     /* 0x8C */
} CTX_004C52B0;

typedef struct Ssl2ReadView_004C52B0 {
    u8 pad0[0x18];
    s32 rwstate;                    /* 0x18 */
    s32 in_handshake;               /* 0x1C */
    s32 (*handshake_func)(struct Ssl2ReadView_004C52B0 *); /* 0x20 */
    u8 pad24[0x14];
    s32 rstate;                     /* 0x38 */
    u8 pad3C[0xC];
    u8 *packet;                     /* 0x48 */
    s32 packet_length;              /* 0x4C */
    Ssl2ReadView2_004C52B0 *s2;                /* 0x50 */
    u8 pad54[0x14];
    s32 mac_size;                   /* 0x68 */
    u8 pad6C[0x4];
    void *read_ctx;                 /* 0x70 */
    u8 pad74[0x58];
    void (*msg_cb)(struct Ssl2ReadView_004C52B0 *, s32, void *); /* 0xCC */
    void *msg_cb_arg;               /* 0xD0 */
    u8 padD4[0x8];
    CTX_004C52B0 *ctx;              /* 0xDC */
    u8 padE0[0x28];
    s32 first_packet;               /* 0x108 */
    u8 pad10C[0x8];
    s32 max_len;                    /* 0x114 */
} Ssl2ReadView_004C52B0;

extern s32 func_L39_004C2068(Ssl2ReadView_004C52B0 *);
extern s32 func_L39_004C4EE0(Ssl2ReadView_004C52B0 *);
extern int func_L39_004C2118(void *, int);
extern s32 func_L39_004C57B0(Ssl2ReadView_004C52B0 *, s32, u32, s32);
extern void func_L39_004EAD18(Ssl2ReadView_004C52B0 *, s32);
extern void func_L39_004EADC0(Ssl2ReadView_004C52B0 *, u8 *, s32);
extern u32 func_L39_004DE908(void *);
extern s32 func_0011D2EC(void *, void *, s32);
extern s32 *func_0011A6E0(void);
extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004C52B0(Ssl2ReadView_004C52B0 *, u8 *, s32);

/* ssl2_read: Process SSLv2 records on ssl and copy up to len bytes to buf. Return the byte count
 * or I/O status. */
s32 func_L39_004C52B0(Ssl2ReadView_004C52B0 *ssl, u8 *buf, s32 len) {
    s32 n, i;
    u32 mac_size = 0;
    u8 *p;
    u8 mac[32];
    void (*cb)(Ssl2ReadView_004C52B0 *, s32, void *) = 0;
    void *cb_arg = 0;

    if (ssl->s2->rbuf == 0) {
        if (!func_L39_004C2068(ssl))
            return -1;
    }
    if (func_L39_004C4EE0(ssl) & 0x3000) {
        if (!ssl->in_handshake) {
            if (ssl->handshake_func == 0) {
                func_L39_004BC6C8(0x14, 0x7D, 0x44D, 0, 0);
                return -1;
            }
            n = ssl->handshake_func(ssl);
            if (n < 0)
                return n;
            if (n == 0) {
                func_L39_004BC6C8(0x14, 0x7D, 0xE5, 0, 0);
                return -1;
            }
        }
    }
    *func_0011A6E0() = 0;
    ssl->rwstate = 1;
    if (len <= 0)
        return len;

    if (ssl->s2->ract_data_length != 0) {
        if (len > ssl->s2->ract_data_length)
            n = ssl->s2->ract_data_length;
        else
            n = len;
        func_0011D380(buf, ssl->s2->ract_data, n);
        ssl->s2->ract_data_length -= n;
        ssl->s2->ract_data += n;
        if (ssl->s2->ract_data_length == 0)
            ssl->rstate = 0xF0;
        return n;
    }

    if (ssl->rstate == 0xF0) {
        if (ssl->first_packet) {
            if (ssl->s2->rbuf == 0) {
                if (!func_L39_004C2118(ssl, ssl->max_len))
                    return -1;
            }
            n = func_L39_004C57B0(ssl, 5, ssl->max_len, 0);
            if (n <= 0)
                return n;
            p = ssl->packet;
            ssl->first_packet = 0;
            if (!((p[0] & 0x80) && (p[2] == 1 || p[2] == 4))) {
                func_L39_004BC6C8(0x14, 0x7D, 0xAF, 0, 0);
                return -1;
            }
        } else {
            n = func_L39_004C57B0(ssl, 2, ssl->max_len, 0);
            if (n <= 0)
                return n;
        }
        ssl->rstate = 0xF1;
        p = ssl->packet;
        ssl->s2->escape = 0;
        ssl->s2->rlength = (p[0] << 8) | p[1];
        if (p[0] & 0x80) {
            ssl->s2->three_byte_header = 0;
            ssl->s2->rlength &= 0x7FFF;
        } else {
            ssl->s2->three_byte_header = 1;
            ssl->s2->rlength &= 0x3FFF;
            ssl->s2->escape = (p[0] & 0x40) ? 1 : 0;
        }
    }

    if (ssl->rstate == 0xF1) {
        n = ssl->s2->rlength + 2 + ssl->s2->three_byte_header;
        if (n > ssl->max_len) {
            if (!func_L39_004C2118(ssl, n))
                return -1;
        }
        if (n > ssl->packet_length) {
            n -= ssl->packet_length;
            i = func_L39_004C57B0(ssl, n, n, 1);
            if (i <= 0)
                return i;
        }
        ssl->rstate = 0xF0;
        p = ssl->packet + 2;
        if (ssl->s2->three_byte_header) {
            ssl->s2->padding = *(p++);
        } else {
            ssl->s2->padding = 0;
        }
        if (ssl->s2->clear_text) {
            ssl->s2->mac_data = p;
            ssl->s2->ract_data = p;
            ssl->s2->pad_data = 0;
        } else {
            mac_size = ssl->mac_size;
            ssl->s2->mac_data = p;
            ssl->s2->ract_data = p + mac_size;
            ssl->s2->pad_data = &p[mac_size + ssl->s2->rlength - ssl->s2->padding];
        }
        ssl->s2->ract_data_length = ssl->s2->rlength;
        if (!ssl->s2->clear_text && ssl->s2->rlength >= mac_size) {
            func_L39_004EAD18(ssl, 0);
            ssl->s2->ract_data_length -= mac_size;
            func_L39_004EADC0(ssl, mac, 0);
            ssl->s2->ract_data_length -= ssl->s2->padding;
            if (func_0011D2EC(mac, ssl->s2->mac_data, mac_size) != 0
                || ssl->s2->rlength % func_L39_004DE908(ssl->read_ctx) != 0) {
                func_L39_004BC6C8(0x14, 0x7D, 0x71, 0, 0);
                return -1;
            }
        }
        ssl->s2->read_sequence = (ssl->s2->read_sequence + 1) & 0xFFFFFFFF;
        if (ssl->s2->ract_data_length == 0)
            return 0;
        n = func_L39_004C52B0(ssl, buf, len);
        if (!ssl->in_handshake) {
            if (ssl->msg_cb != 0) {
                cb = ssl->msg_cb;
                cb_arg = ssl->msg_cb_arg;
            } else if (ssl->ctx->cb != 0) {
                cb = ssl->ctx->cb;
                cb_arg = ssl->ctx->cb_arg;
            }
            if (cb != 0)
                cb(ssl, 4, cb_arg);
        }
        return n;
    }
    func_L39_004BC6C8(0x14, 0x7D, 0x7E, 0, 0);
    return -1;
}
/* localdecomp:end func_L39_004C52B0 */

/* localdecomp:start func_L39_004C57B0 */
typedef struct {
    u8 pad0[0x28];
    s32 left;
    s32 offset;
    u8 *buf;
} Ssl2ReadNView_004C57B0;

typedef struct {
    u8 pad0[0xC];
    void *rbio;
    u8 pad10[0x8];
    s32 rwstate;
    u8 pad1C[0x2C];
    u8 *packet;
    s32 packet_length;
    Ssl2ReadNView_004C57B0 *s3;
    u8 pad54[0x4];
    s32 read_ahead;
    u8 pad5C[0xB8];
    u32 limit;
} Ssl2ReadNView2_004C57B0;

extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004DAB90(void *, char *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl2_read_n: Collect count packet bytes from ssl, reading ahead to limit when allowed. Extend
 * the previous packet if requested. Return count or the I/O status. */
s32 func_L39_004C57B0(Ssl2ReadView_004C52B0 *ssl, s32 count, u32 limit, s32 extend) {
    s32 received, offset, left;
    Ssl2ReadNView_004C57B0 *buffer;

    left = ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left;
    if (left >= count) {
        if (extend) {
            ((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length += count;
        } else {
            ((Ssl2ReadNView2_004C57B0 *)ssl)->packet = ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf + ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->offset;
            ((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length = count;
        }
        ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left -= count;
        ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->offset += count;
        return count;
    }
    offset = 0;
    if (!((Ssl2ReadNView2_004C57B0 *)ssl)->read_ahead)
        limit = count;
    if (((Ssl2ReadNView2_004C57B0 *)ssl)->limit < limit)
        limit = ((Ssl2ReadNView2_004C57B0 *)ssl)->limit;
    if (left != 0 || (((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length != 0 && extend)) {
        received = left;
        if (extend) {
            offset = ((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length;
            if (((Ssl2ReadNView2_004C57B0 *)ssl)->packet != ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf)
                func_0011D380(((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf, ((Ssl2ReadNView2_004C57B0 *)ssl)->packet, received + offset);
        } else {
            if (((Ssl2ReadNView2_004C57B0 *)ssl)->s3->offset != 0) {
                func_0011D380(((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf, ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf + ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->offset, received);
                ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->offset = 0;
            }
        }
        ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left = 0;
    } else {
        received = 0;
    }
    ((Ssl2ReadNView2_004C57B0 *)ssl)->packet = ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf;
    while (received < count) {
        s32 r;
        *func_0011A6E0() = 0;
        if (((Ssl2ReadNView2_004C57B0 *)ssl)->rbio != 0) {
            ((Ssl2ReadNView2_004C57B0 *)ssl)->rwstate = 3;
            r = func_L39_004DAB90(((Ssl2ReadNView2_004C57B0 *)ssl)->rbio, (char *)((Ssl2ReadNView2_004C57B0 *)ssl)->s3->buf + (offset + received), limit - received);
        } else {
            func_L39_004BC6C8(0x14, 0x70, 0xD3, 0, 0);
            r = -1;
        }
        if (r <= 0) {
            ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left += received;
            return r;
        }
        received += r;
    }
    buffer = ((Ssl2ReadNView2_004C57B0 *)ssl)->s3;
    if (count < received) {
        buffer->offset = count + offset;
        ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left = received - count;
    } else {
        buffer->offset = 0;
        ((Ssl2ReadNView2_004C57B0 *)ssl)->s3->left = 0;
    }
    if (extend) {
        ((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length += count;
    } else {
        ((Ssl2ReadNView2_004C57B0 *)ssl)->packet_length = count;
    }
    ((Ssl2ReadNView2_004C57B0 *)ssl)->rwstate = 1;
    return count;
}
/* localdecomp:end func_L39_004C57B0 */
