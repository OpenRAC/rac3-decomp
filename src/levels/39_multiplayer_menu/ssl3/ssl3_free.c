#include "common.h"

/* localdecomp:start func_L39_004C2588 */
/* best: 27 diff (3 wordings, all modes same). Retail frame 0x20 with $ra at 0x10 and ld $ra before $s0; body uses $a0 as base and $v0 for field, then move $a0,$v0. Ours: frame 0x10, $v0 base. Looks like a different compiler/flags (@ee29 rejects -fopt-stack). */
typedef struct {
    u8 pad0[0x94];
    void *read_buffer;
    u8 pad98[0x14];
    void *write_buffer;
    u8 padB0[0x18];
    void *expanded_data;
    u8 padCC[0x2C];
    void *md5_ctx;
    void *sha1_ctx;
} Ssl3FreeView_004C2588;
typedef struct { u8 pad0[0x54]; Ssl3FreeView_004C2588 *ssl3; } Ssl3FreeView2_004C2588;
extern void func_L39_004DE9B8(void *);
extern void func_L39_004BEF28(void *);
extern void func_L39_004C2778(void *);
extern void func_0011D534(void *, s32, s32);

/* ssl3_free: Release the SSLv3 digests, record buffers and handshake state of ssl. */
void func_L39_004C2588(Ssl3FreeView2_004C2588 *ssl) {
    if (ssl->ssl3->md5_ctx != 0) {
        func_L39_004DE9B8(ssl->ssl3->md5_ctx);
    }
    if (ssl->ssl3->sha1_ctx != 0) {
        func_L39_004DE9B8(ssl->ssl3->sha1_ctx);
    }
    if (ssl->ssl3->read_buffer != 0) {
        func_L39_004BEF28(ssl->ssl3->read_buffer);
    }
    if (ssl->ssl3->write_buffer != 0) {
        func_L39_004BEF28(ssl->ssl3->write_buffer);
    }
    if (ssl->ssl3->expanded_data != 0) {
        func_L39_004BEF28(ssl->ssl3->expanded_data);
    }
    func_L39_004C2778(ssl);
    func_0011D534(ssl->ssl3, 0, 0x198);
    func_L39_004BEF28(ssl->ssl3);
    ssl->ssl3 = 0;
}
/* localdecomp:end func_L39_004C2588 */

/* localdecomp:start func_L39_004C2648 */
typedef struct Ssl3ClearView_004C2648 {
    u8 pad0[0x94];
    u8 *rbuf_buf;
    s32 rbuf_len;
    u8 pad9C[0x10];
    u8 *wbuf_buf;
    s32 wbuf_len;
    u8 padB4[4];
    s32 remaining;
    s32 offset;
    u8 padC0[8];
    void *expanded_data;
    u8 padCC[0x2C];
    void *md5_ctx;
    void *sha1_ctx;
    u8 pad100[0x14];
    s32 renegotiate;
    s32 num_renegotiations;
    s32 total_renegotiations;
    s32 flags_reset;
    u8 pad124[0x198 - 0x124];
} Ssl3ClearView_004C2648;

typedef struct Ssl3ClearView2_004C2648 {
    s32 version;
    u8 pad4[0x48];
    s32 packet_length;
    u8 pad50[4];
    Ssl3ClearView_004C2648 *s3;
} Ssl3ClearView2_004C2648;

extern void func_L39_004BEF28(void *);
extern void func_L39_004C2778(void *);
extern void func_L39_004C4E68(void *);
extern void *func_0011D534_004C2648(void *, s32, s32);

/* ssl3_clear: Reset ssl to SSLv3 while retaining the record buffers and digest contexts. */
void func_L39_004C2648(Ssl3ClearView2_004C2648 *ssl) {
    u8 *read_buf = ssl->s3->rbuf_buf;
    u8 *write_buf = ssl->s3->wbuf_buf;
    s32 rlen = ssl->s3->rbuf_len;
    s32 wlen = ssl->s3->wbuf_len;
    void *md5_ctx = ssl->s3->md5_ctx;
    void *sha1_ctx = ssl->s3->sha1_ctx;

    if (ssl->s3->expanded_data != 0) {
        func_L39_004BEF28(ssl->s3->expanded_data);
        ssl->s3->expanded_data = 0;
    }
    func_L39_004C2778(ssl);
    func_0011D534_004C2648(ssl->s3, 0, sizeof(Ssl3ClearView_004C2648));
    ssl->s3->rbuf_len = rlen;
    ssl->s3->wbuf_len = wlen;
    ssl->s3->rbuf_buf = read_buf;
    ssl->s3->wbuf_buf = write_buf;
    ssl->s3->md5_ctx = md5_ctx;
    ssl->s3->sha1_ctx = sha1_ctx;
    if (ssl->s3->rbuf_buf != 0) {
        func_0011D534_004C2648(ssl->s3->rbuf_buf, 0, ssl->s3->rbuf_len);
    }
    func_L39_004C4E68(ssl);
    ssl->packet_length = 0;
    ssl->s3->renegotiate = 0;
    ssl->s3->num_renegotiations = 0;
    ssl->s3->total_renegotiations = 0;
    ssl->s3->flags_reset = 0;
    ssl->version = 0x300;
    ssl->s3->remaining = 0;
    ssl->s3->offset = 0;
}
/* localdecomp:end func_L39_004C2648 */

/* localdecomp:start func_L39_004C2778 */
typedef struct {
    u8 pad0[0x160];
    void *temporary_dh;
    u8 pad164[0x17C - 0x164];
    void *ca_names;
} Ssl3CleanupHandshakeView_004C2778;
typedef struct {
    u8 pad0[0x54];
    Ssl3CleanupHandshakeView_004C2778 *s3;
} Ssl3CleanupHandshakeView2_004C2778;

extern void func_L39_004EBF88(void *);
extern void func_L39_004DD250(s32);
extern void func_L39_004BBE28(void *);
extern void func_L39_004CC510(void *, void (*)(void *));

/* ssl3_cleanup_handshake: Release temporary key material and requested CA names from connection. */
void func_L39_004C2778(void *connection) {
    Ssl3CleanupHandshakeView2_004C2778 *ssl = connection;

    func_L39_004EBF88(ssl);
    if (ssl->s3->temporary_dh != 0) {
        func_L39_004DD250((s32)ssl->s3->temporary_dh);
        ssl->s3->temporary_dh = 0;
    }
    if (ssl->s3->ca_names != 0) {
        func_L39_004CC510(ssl->s3->ca_names, func_L39_004BBE28);
        ssl->s3->ca_names = 0;
    }
}
/* localdecomp:end func_L39_004C2778 */

/* localdecomp:start func_L39_004C27E0 */
/* ssl3_ctrl (OpenSSL 0.9.x s3_lib.c), as DNAS trimmed it */
typedef struct {
    s64 flags;
    u8 pad8[0x118 - 0x8];
    s32 total_renegotiations;
    s32 num_renegotiations;
} Ssl3CtrlView_004C27E0;
typedef struct {
    u8 pad0[0x54];
    Ssl3CtrlView_004C27E0 *s3;
    u8 pad58[0x88 - 0x58];
    void *certs;
} Ssl3CtrlView2_004C27E0;

extern void *func_L39_004CC228(void *);
extern s32 func_L39_004CC3E0(void *, void *);
extern void func_L39_004BBCC0(void *);
extern void func_L39_004BBBA0(void *);
extern void func_L39_004CC510(void *, void (*)(void *));

/* ssl3_ctrl: Apply cmd to ssl using larg and parg. Return the requested counter, flags or
 * command result. */
s32 func_L39_004C27E0(Ssl3CtrlView2_004C27E0 *ssl, s32 cmd, s32 larg, void *parg) {
    s32 ret = 0;

    switch (cmd) {
    case 7:
        break;
    case 8:
        ret = ssl->s3->num_renegotiations;
        break;
    case 9:
        ret = ssl->s3->num_renegotiations;
        ssl->s3->num_renegotiations = 0;
        break;
    case 10:
        ret = ssl->s3->total_renegotiations;
        break;
    case 11:
        ret = (s32)ssl->s3->flags;
        break;
    case 17:
        if (ssl->certs == 0 && (ssl->certs = func_L39_004CC228(0)) == 0) {
            return 0;
        }
        if (func_L39_004CC3E0(ssl->certs, parg) > 0) {
            func_L39_004BBCC0(parg);
            ret = 1;
        }
        break;
    case 18:
        if (ssl->certs != 0) {
            func_L39_004CC510(ssl->certs, func_L39_004BBBA0);
            ssl->certs = 0;
        }
        ret = 1;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004C27E0 */

/* localdecomp:start func_L39_004C28F0 */
extern s32 func_L39_004DD5E0(s32);
extern s32 func_L39_004DD4C0(s32);
extern void func_L39_004DD250(s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl3_replace_temp_dh: Duplicate params and generate a temporary DH key. Replace slot and
 * return 1 on success or zero. */
s32 func_L39_004C28F0(s32 *slot, s32 params) {
    s32 key = func_L39_004DD5E0(params);
    if (key == 0 || func_L39_004DD4C0(key) == 0) {
        func_L39_004BC6C8(0x14, 0xD6, 0x805, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        func_L39_004DD250(*slot);
    }
    *slot = key;
    return 1;
}
/* localdecomp:end func_L39_004C28F0 */

/* localdecomp:start func_L39_004C2978 */
extern s32 func_L39_004EAB38(s32);
extern void func_L39_004EA410(s32);

/* ssl3_replace_temp_rsa: Duplicate the RSA key from source into slot. Return 1 on success or
 * zero. */
s32 func_L39_004C2978(s32 *slot, s32 source) {
    s32 key = func_L39_004EAB38(source);
    if (key == 0) {
        func_L39_004BC6C8(0x14, 0xD7, 0x804, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        func_L39_004EA410(*slot);
    }
    *slot = key;
    return 1;
}
/* localdecomp:end func_L39_004C2978 */

/* localdecomp:start func_L39_004C29F0 */
/* ssl3_ctx_ctrl (SSLeay 0.9.x s3_lib.c), as DNAS trimmed it */
typedef struct {
    u8 pad0[0x20];
    s32 rsa_tmp;
    s32 rsa_tmp_export;
    s32 rsa_tmp_1024;
    s32 dh_tmp;
    s32 dh_tmp_export;
    u8 pad34[4];
    void *rsa_tmp_cb;
    void *dh_tmp_cb;
    u8 pad40[4];
    s32 *rsa_enc_key;
} CERT_004C29F0;
typedef struct {
    u8 pad0[0xA0];
    CERT_004C29F0 *cert;
    u8 padA4[0x110 - 0xA4];
    void *extra_certs;
} CTX_004C29F0;

extern s32 func_L39_004CBF70(s32 *);
extern s32 func_L39_004EA5A8(void *);
extern s32 func_L39_004DD2D8(void *);

/* ssl3_ctx_ctrl: Process certificate and temporary key controls on ctx using cmd, larg and parg.
 * Return the command result. */
long func_L39_004C29F0(CTX_004C29F0 *ctx, s32 cmd, long larg, void *parg) {
    CERT_004C29F0 *cert;
    long i;

    cert = ctx->cert;
    switch (cmd) {
    case 1:
    case 13:
        if (cert->rsa_tmp_export == 0 &&
            (cert->rsa_enc_key == 0 || func_L39_004CBF70(cert->rsa_enc_key) > 512 / 8)) {
            return 1;
        } else {
            return 0;
        }
    case 14:
        if (cert->rsa_tmp_1024 == 0 &&
            (cert->rsa_enc_key == 0 || func_L39_004CBF70(cert->rsa_enc_key) > 1024 / 8)) {
            return 1;
        } else {
            return 0;
        }
    case 2:
    case 15:
        if (parg == 0) {
            func_L39_004BC6C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L39_004EA5A8(parg) * 8 <= 512) {
            if (!func_L39_004C2978(&cert->rsa_tmp_export, (s32)parg)) {
                return 0;
            }
            if (cert->rsa_tmp != 0) {
                break;
            }
            if (func_L39_004C2978(&cert->rsa_tmp, (s32)parg)) {
                break;
            }
            return 0;
        }
        i = func_L39_004C2978(&cert->rsa_tmp, (s32)parg);
        goto check;
    case 16:
        if (parg == 0) {
            func_L39_004BC6C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L39_004C2978(&cert->rsa_tmp_1024, (s32)parg)) {
            return 1;
        }
        return 0;
    case 4:
        cert->rsa_tmp_cb = parg;
        break;
    case 3:
        if (parg == 0) {
            func_L39_004BC6C8(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (func_L39_004DD2D8(parg) * 8 <= 512) {
            if (!func_L39_004C28F0(&cert->dh_tmp_export, (s32)parg)) {
                return 0;
            }
            if (cert->dh_tmp != 0) {
                break;
            }
            if (func_L39_004C28F0(&cert->dh_tmp, (s32)parg)) {
                goto ok;
            }
            return 0;
        }
        i = func_L39_004C28F0(&cert->dh_tmp, (s32)parg);
    check:
        if (!i) {
            return 0;
        }
    ok:
        return 1;
    case 5:
        cert->dh_tmp_cb = parg;
        break;
    case 12:
        if (ctx->extra_certs == 0) {
            if ((ctx->extra_certs = func_L39_004CC228(0)) == 0) {
                return 0;
            }
        }
        func_L39_004CC3E0(ctx->extra_certs, parg);
        break;
    default:
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004C29F0 */

/* localdecomp:start func_L39_004C2C10 */
/* ssl3_get_cipher_by_char (OpenSSL 0.9.x s3_lib.c) */
typedef struct {
    s32 valid;
    char *name;
    u64 id;
    u8 pad10[0x28 - 0x10];
} SSL_CIPHER_004C2C10;

extern s32 D_L39_004650FC __attribute__((section(".data")));
extern SSL_CIPHER_004C2C10 *D_L39_00443710[];
extern SSL_CIPHER_004C2C10 D_L39_00464AD0[];
extern s32 D_L39_004C4130[];
extern void func_0011E788(void *, s32, s32, void *);
extern void *func_L39_004E0D60(void *, void *, s32, s32, void *);

/* ssl3_get_cipher_by_char: Look up the two bytes at bytes in the sorted SSLv3 cipher index.
 * Return a valid match or null. */
SSL_CIPHER_004C2C10 *func_L39_004C2C10(const u8 *bytes) {
    SSL_CIPHER_004C2C10 lookup, *probe = &lookup, **cpp;
    u64 id;
    s32 i;

    if (D_L39_004650FC) {
        D_L39_004650FC = 0;
        for (i = 0; i < 0x23; i++) {
            D_L39_00443710[i] = &D_L39_00464AD0[i];
        }
        func_0011E788(D_L39_00443710, 0x23, 4, D_L39_004C4130);
    }
    id = 0x03000000L | ((u64)bytes[0] << 8) | (u64)bytes[1];
    lookup.id = id;
    cpp = func_L39_004E0D60(&probe, D_L39_00443710, 0x23, 4, D_L39_004C4130);
    if (cpp == 0 || !(*cpp)->valid) {
        return 0;
    }
    return *cpp;
}
/* localdecomp:end func_L39_004C2C10 */

/* localdecomp:start func_L39_004C2D18 */
typedef struct {
    u8 pad0[8];
    s64 id;
} Ssl3PutCipherView_004C2D18;

/* ssl3_put_cipher: Encode cipher into out if supplied. Return 2 or zero for a non-SSLv3 ID. */
s32 func_L39_004C2D18(Ssl3PutCipherView_004C2D18 *cipher, u8 *out) {
    if (out != 0) {
        s64 id = cipher->id;
        if ((id & 0xFF000000) != 0x3000000) {
            return 0;
        }
        out[1] = id;
        out[0] = id >> 8;
    }
    return 2;
}
/* localdecomp:end func_L39_004C2D18 */

LINKER_REMNANT("asm/levels", func_L39_004C2D58);

/* localdecomp:start func_L39_004C2D60 */
typedef struct {
    u8 pad0[0x10C];
    s32 alert_dispatch;
} Ssl3ShutdownView_004C2D60;
typedef struct {
    u8 pad0[0x2C];
    s32 shutdown;
    s32 state;
    u8 pad34[0x20];
    Ssl3ShutdownView_004C2D60 *s3;
} Ssl3ShutdownView2_004C2D60;

extern s32 func_L39_004C3E28(void *, s32, s32, s32);
extern s32 func_L39_004C9F50(void *, s32, s32);
extern s32 func_L39_004CA000(void *);
extern s32 func_L39_004C9678(void *, s32, void *, s32);

/* ssl3_shutdown: Send and receive close notifications for ssl as configured. Return 1 when done,
 * zero while incomplete or an I/O error. */
s32 func_L39_004C2D60(Ssl3ShutdownView2_004C2D60 *ssl) {
    s32 ret;

    if ((func_L39_004C3E28(ssl, 0x20, 0, 0) & 0x20000)
        || (ssl->state == 0x4000 && (func_L39_004C3E28(ssl, 0x20, 0, 0) & 0x40000))) {
        ssl->shutdown = 3;
        return 1;
    }
    if (!(ssl->shutdown & 1)) {
        ssl->shutdown |= 1;
        ret = func_L39_004C9F50(ssl, 1, 0);
        if (ret <= 0) {
            return ret;
        }
    } else if (ssl->s3->alert_dispatch) {
        ret = func_L39_004CA000(ssl);
        if (ret <= 0) {
            return ret;
        }
    }
    if ((ssl->shutdown & 1) && (func_L39_004C3E28(ssl, 0x20, 0, 0) & 0x40000)) {
        return 1;
    }
    if (!(ssl->shutdown & 2)) {
        ret = func_L39_004C9678(ssl, 0, 0, 0);
        if (ret <= 0) {
            return ret;
        }
    }
    if (ssl->shutdown == 3 && !ssl->s3->alert_dispatch) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_004C2D60 */

/* localdecomp:start func_L39_004C2EA8 */
typedef struct {
    s64 flags;
    s32 delay_buf_pop_ret;
    u8 padC[0x114 - 0xC];
    s32 renegotiate;
} Ssl3WriteView_004C2EA8;
typedef struct {
    u8 pad0[0x10];
    void *wbio;
    void *bbio;
    s32 rwstate;
    u8 pad1C[0x54 - 0x1C];
    Ssl3WriteView_004C2EA8 *s3;
} Ssl3WriteView2_004C2EA8;

extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C31D8(void *);
extern s32 func_L39_004C91C0(void *, s32, const void *, s32);
extern s64 func_L39_004DAE48(void *, s32, s32, void *);

/* ssl3_write: Write len bytes of application data from buf through ssl, flushing delayed
 * handshake output. Return bytes written or an I/O status. */
s32 func_L39_004C2EA8(Ssl3WriteView2_004C2EA8 *ssl, const void *buf, s32 len) {
    s32 ret, n;

    *func_0011A6E0() = 0;
    if (ssl->s3->renegotiate) {
        func_L39_004C31D8(ssl);
    }
    if ((ssl->s3->flags & 4) && ssl->wbio == ssl->bbio) {
        if (ssl->s3->delay_buf_pop_ret == 0) {
            ret = func_L39_004C91C0(ssl, 0x17, buf, len);
            if (ret <= 0) {
                return ret;
            }
            ssl->s3->delay_buf_pop_ret = ret;
        }
    flush:
        ssl->rwstate = 2;
        n = func_L39_004DAE48(ssl->wbio, 0xB, 0, 0);
        if (n <= 0) {
            return n;
        }
        ssl->rwstate = 1;
        func_L39_004C4E68(ssl);
        ssl->s3->flags &= ~4;
        ret = ssl->s3->delay_buf_pop_ret;
        ssl->s3->delay_buf_pop_ret = 0;
    } else {
        ret = func_L39_004C91C0(ssl, 0x17, buf, len);
        if (ret <= 0) {
            return ret;
        }
        if ((ssl->s3->flags & 4) && ssl->wbio == ssl->bbio) {
            ssl->s3->delay_buf_pop_ret = ret;
            goto flush;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004C2EA8 */

/* localdecomp:start func_L39_004C3000 */
typedef struct {
    u8 pad0[0x114];
    s32 renegotiate;
    u8 pad118[8];
    s32 in_read_app_data;
} Ssl3ReadView_004C3000;
typedef struct {
    u8 pad0[0x1C];
    s32 in_handshake;
    u8 pad20[0x54 - 0x20];
    Ssl3ReadView_004C3000 *s3;
} Ssl3ReadView2_004C3000;

extern s32 *func_0011A6E0(void);
extern s32 func_L39_004C31D8(void *);
extern s32 func_L39_004C9678(void *, s32, void *, s32);
extern long func_L39_004DE0F0(void);

/* ssl3_read: Read up to len application bytes into buf from ssl. Retry across renegotiation and
 * return the count or I/O status. */
s32 func_L39_004C3000(Ssl3ReadView2_004C3000 *ssl, void *buf, s32 len) {
    s32 ret;

    *func_0011A6E0() = 0;
    if (ssl->s3->renegotiate) {
        func_L39_004C31D8(ssl);
    }
    ssl->s3->in_read_app_data = 1;
    ret = func_L39_004C9678(ssl, 0x17, buf, len);
    if (ret == -1 && ssl->s3->in_read_app_data == 0) {
        func_L39_004DE0F0();
        ssl->s3->in_read_app_data = 0;
        ssl->in_handshake++;
        ret = func_L39_004C9678(ssl, 0x17, buf, len);
        ssl->in_handshake--;
    } else {
        ssl->s3->in_read_app_data = 0;
    }
    return ret;
}
/* localdecomp:end func_L39_004C3000 */

/* localdecomp:start func_L39_004C30E0 */
typedef struct {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} Ssl3PeekView_004C30E0;
typedef struct {
    u8 pad0[0xB4];
    Ssl3PeekView_004C30E0 rrec;
} Ssl3PeekView2_004C30E0;
typedef struct {
    u8 pad0[0x54];
    Ssl3PeekView2_004C30E0 *s3;
} Ssl3PeekView3_004C30E0;

extern void *func_0011D380(void *, const void *, unsigned int);

/* ssl3_peek: Copy up to len application bytes from ssl to buf without consuming them. Return the
 * count or read status. */
s32 func_L39_004C30E0(Ssl3PeekView3_004C30E0 *ssl, u8 *buf, u32 len) {
    Ssl3PeekView_004C30E0 *record = &ssl->s3->rrec;
    u32 n;

    if (record->length == 0 || record->type != 0x17) {
        n = func_L39_004C3000((void *)ssl, buf, 1);
        if ((s32)n <= 0) {
            return n;
        }
        record->length++;
        record->off--;
    }
    n = len;
    if (record->length < n) {
        n = record->length;
    }
    func_0011D380(buf, record->data + record->off, n);
    return n;
}
/* localdecomp:end func_L39_004C30E0 */
