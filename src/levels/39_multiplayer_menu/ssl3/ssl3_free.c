#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ssl3/ssl3_free.h"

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
} Ssl3FreeState;
typedef struct { u8 pad0[0x54]; Ssl3FreeState *ssl3; } Ssl3FreeSsl;
extern void evp_md_ctx_free(void *);
extern void CRYPTO_free(void *);
extern void ssl3_cleanup_handshake(void *);
extern void mp_memset(void *, s32, s32);

/* ssl3_free: Release the SSLv3 digests, record buffers and handshake state of ssl. */
void ssl3_free(Ssl3FreeSsl *ssl) {
    if (ssl->ssl3->md5_ctx != 0) {
        evp_md_ctx_free(ssl->ssl3->md5_ctx);
    }
    if (ssl->ssl3->sha1_ctx != 0) {
        evp_md_ctx_free(ssl->ssl3->sha1_ctx);
    }
    if (ssl->ssl3->read_buffer != 0) {
        CRYPTO_free(ssl->ssl3->read_buffer);
    }
    if (ssl->ssl3->write_buffer != 0) {
        CRYPTO_free(ssl->ssl3->write_buffer);
    }
    if (ssl->ssl3->expanded_data != 0) {
        CRYPTO_free(ssl->ssl3->expanded_data);
    }
    ssl3_cleanup_handshake(ssl);
    mp_memset(ssl->ssl3, 0, 0x198);
    CRYPTO_free(ssl->ssl3);
    ssl->ssl3 = 0;
}
/* localdecomp:end func_L39_004C2588 */

/* localdecomp:start func_L39_004C2648 */
typedef struct Ssl3StateRecord {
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
} Ssl3StateRecord;

typedef struct Ssl3ClearSsl {
    s32 version;
    u8 pad4[0x48];
    s32 packet_length;
    u8 pad50[4];
    Ssl3StateRecord *s3;
} Ssl3ClearSsl;

extern void CRYPTO_free(void *);
extern void ssl3_cleanup_handshake(void *);
extern void ssl_free_buffering(void *);
extern void *mp_memset_004C2648(void *, s32, s32);

/* ssl3_clear: Reset ssl to SSLv3 while retaining the record buffers and digest contexts. */
void ssl3_clear(Ssl3ClearSsl *ssl) {
    u8 *read_buf = ssl->s3->rbuf_buf;
    u8 *write_buf = ssl->s3->wbuf_buf;
    s32 rlen = ssl->s3->rbuf_len;
    s32 wlen = ssl->s3->wbuf_len;
    void *md5_ctx = ssl->s3->md5_ctx;
    void *sha1_ctx = ssl->s3->sha1_ctx;

    if (ssl->s3->expanded_data != 0) {
        CRYPTO_free(ssl->s3->expanded_data);
        ssl->s3->expanded_data = 0;
    }
    ssl3_cleanup_handshake(ssl);
    mp_memset_004C2648(ssl->s3, 0, sizeof(Ssl3StateRecord));
    ssl->s3->rbuf_len = rlen;
    ssl->s3->wbuf_len = wlen;
    ssl->s3->rbuf_buf = read_buf;
    ssl->s3->wbuf_buf = write_buf;
    ssl->s3->md5_ctx = md5_ctx;
    ssl->s3->sha1_ctx = sha1_ctx;
    if (ssl->s3->rbuf_buf != 0) {
        mp_memset_004C2648(ssl->s3->rbuf_buf, 0, ssl->s3->rbuf_len);
    }
    ssl_free_buffering(ssl);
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
} Ssl3CleanupState;
typedef struct {
    u8 pad0[0x54];
    Ssl3CleanupState *s3;
} Ssl3CleanupSsl;

extern void ssl3_cleanup_key_block(void *);
extern void dh_free(s32);
extern void ssl_dispatch_name_free(void *);
extern void sk_pop_free(void *, void (*)(void *));

/* ssl3_cleanup_handshake: Release temporary key material and requested CA names from connection. */
void ssl3_cleanup_handshake(void *connection) {
    Ssl3CleanupSsl *ssl = connection;

    ssl3_cleanup_key_block(ssl);
    if (ssl->s3->temporary_dh != 0) {
        dh_free((s32)ssl->s3->temporary_dh);
        ssl->s3->temporary_dh = 0;
    }
    if (ssl->s3->ca_names != 0) {
        sk_pop_free(ssl->s3->ca_names, ssl_dispatch_name_free);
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
} Ssl3CtrlState;
typedef struct {
    u8 pad0[0x54];
    Ssl3CtrlState *s3;
    u8 pad58[0x88 - 0x58];
    void *certs;
} Ssl3CtrlSsl;

extern void *sk_new(void *);
extern s32 sk_push(void *, void *);
extern void ssl_dispatch_cert_retain(void *);
extern void ssl_dispatch_cert_free(void *);
extern void sk_pop_free(void *, void (*)(void *));

/* ssl3_ctrl: Apply cmd to ssl using larg and parg. Return the requested counter, flags or
 * command result. */
s32 ssl3_ctrl(Ssl3CtrlSsl *ssl, s32 cmd, s32 larg, void *parg) {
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
        if (ssl->certs == 0 && (ssl->certs = sk_new(0)) == 0) {
            return 0;
        }
        if (sk_push(ssl->certs, parg) > 0) {
            ssl_dispatch_cert_retain(parg);
            ret = 1;
        }
        break;
    case 18:
        if (ssl->certs != 0) {
            sk_pop_free(ssl->certs, ssl_dispatch_cert_free);
            ssl->certs = 0;
        }
        ret = 1;
        break;
    }
    return ret;
}
/* localdecomp:end func_L39_004C27E0 */

/* localdecomp:start func_L39_004C28F0 */
extern s32 dhparams_dup(s32);
extern s32 dh_generate_key(s32);
extern void dh_free(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl3_replace_temp_dh: Duplicate params and generate a temporary DH key. Replace slot and
 * return 1 on success or zero. */
s32 ssl3_replace_temp_dh(s32 *slot, s32 params) {
    s32 key = dhparams_dup(params);
    if (key == 0 || dh_generate_key(key) == 0) {
        ERR_put_error(0x14, 0xD6, 0x805, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        dh_free(*slot);
    }
    *slot = key;
    return 1;
}
/* localdecomp:end func_L39_004C28F0 */

/* localdecomp:start func_L39_004C2978 */
extern s32 rsa_dup(s32);
extern void rsa_free(s32);

/* ssl3_replace_temp_rsa: Duplicate the RSA key from source into slot. Return 1 on success or
 * zero. */
s32 ssl3_replace_temp_rsa(s32 *slot, s32 source) {
    s32 key = rsa_dup(source);
    if (key == 0) {
        ERR_put_error(0x14, 0xD7, 0x804, 0, 0);
        return 0;
    }
    if (*slot != 0) {
        rsa_free(*slot);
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
} Ssl3CertSettings;
typedef struct {
    u8 pad0[0xA0];
    Ssl3CertSettings *cert;
    u8 padA4[0x110 - 0xA4];
    void *extra_certs;
} Ssl3CtrlContext;

extern s32 ssl_key_size(s32 *);
extern s32 rsa_size(void *);
extern s32 dh_size(void *);

/* ssl3_ctx_ctrl: Process certificate and temporary key controls on ctx using cmd, larg and parg.
 * Return the command result. */
long ssl3_ctx_ctrl(Ssl3CtrlContext *ctx, s32 cmd, long larg, void *parg) {
    Ssl3CertSettings *cert;
    long i;

    cert = ctx->cert;
    switch (cmd) {
    case 1:
    case 13:
        if (cert->rsa_tmp_export == 0 &&
            (cert->rsa_enc_key == 0 || ssl_key_size(cert->rsa_enc_key) > 512 / 8)) {
            return 1;
        } else {
            return 0;
        }
    case 14:
        if (cert->rsa_tmp_1024 == 0 &&
            (cert->rsa_enc_key == 0 || ssl_key_size(cert->rsa_enc_key) > 1024 / 8)) {
            return 1;
        } else {
            return 0;
        }
    case 2:
    case 15:
        if (parg == 0) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (rsa_size(parg) * 8 <= 512) {
            if (!ssl3_replace_temp_rsa(&cert->rsa_tmp_export, (s32)parg)) {
                return 0;
            }
            if (cert->rsa_tmp != 0) {
                break;
            }
            if (ssl3_replace_temp_rsa(&cert->rsa_tmp, (s32)parg)) {
                break;
            }
            return 0;
        }
        i = ssl3_replace_temp_rsa(&cert->rsa_tmp, (s32)parg);
        goto check;
    case 16:
        if (parg == 0) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (ssl3_replace_temp_rsa(&cert->rsa_tmp_1024, (s32)parg)) {
            return 1;
        }
        return 0;
    case 4:
        cert->rsa_tmp_cb = parg;
        break;
    case 3:
        if (parg == 0) {
            ERR_put_error(0x14, 0xD9, 0x23, 0, 0);
            return 0;
        }
        if (dh_size(parg) * 8 <= 512) {
            if (!ssl3_replace_temp_dh(&cert->dh_tmp_export, (s32)parg)) {
                return 0;
            }
            if (cert->dh_tmp != 0) {
                break;
            }
            if (ssl3_replace_temp_dh(&cert->dh_tmp, (s32)parg)) {
                goto ok;
            }
            return 0;
        }
        i = ssl3_replace_temp_dh(&cert->dh_tmp, (s32)parg);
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
            if ((ctx->extra_certs = sk_new(0)) == 0) {
                return 0;
            }
        }
        sk_push(ctx->extra_certs, parg);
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
} Ssl3CipherEntry;

extern s32 ssl3_sort_ciphers_once __attribute__((section(".data")));
extern Ssl3CipherEntry *ssl3_sorted_ciphers[];
extern Ssl3CipherEntry ssl3_cipher_table[];
extern s32 D_L39_004C4130[];
extern void mp_qsort(void *, s32, s32, void *);
extern void *obj_bsearch(void *, void *, s32, s32, void *);

/* ssl3_get_cipher_by_char: Look up the two bytes at bytes in the sorted SSLv3 cipher index.
 * Return a valid match or null. */
Ssl3CipherEntry *ssl3_get_cipher_by_char(const u8 *bytes) {
    Ssl3CipherEntry lookup, *probe = &lookup, **cpp;
    u64 id;
    s32 i;

    if (ssl3_sort_ciphers_once) {
        ssl3_sort_ciphers_once = 0;
        for (i = 0; i < 0x23; i++) {
            ssl3_sorted_ciphers[i] = &ssl3_cipher_table[i];
        }
        mp_qsort(ssl3_sorted_ciphers, 0x23, 4, D_L39_004C4130);
    }
    id = 0x03000000L | ((u64)bytes[0] << 8) | (u64)bytes[1];
    lookup.id = id;
    cpp = obj_bsearch(&probe, ssl3_sorted_ciphers, 0x23, 4, D_L39_004C4130);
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
} Ssl3PutCipherRecord;

/* ssl3_put_cipher: Encode cipher into out if supplied. Return 2 or zero for a non-SSLv3 ID. */
s32 ssl3_put_cipher(Ssl3PutCipherRecord *cipher, u8 *out) {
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
} Ssl3ShutdownState;
typedef struct {
    u8 pad0[0x2C];
    s32 shutdown;
    s32 state;
    u8 pad34[0x20];
    Ssl3ShutdownState *s3;
} Ssl3ShutdownSsl;

extern s32 SSL_ctrl(void *, s32, s32, s32);
extern s32 ssl3_send_alert(void *, s32, s32);
extern s32 ssl3_dispatch_alert(void *);
extern s32 ssl3_read_bytes(void *, s32, void *, s32);

/* ssl3_shutdown: Send and receive close notifications for ssl as configured. Return 1 when done,
 * zero while incomplete or an I/O error. */
s32 ssl3_shutdown(Ssl3ShutdownSsl *ssl) {
    s32 ret;

    if ((SSL_ctrl(ssl, 0x20, 0, 0) & 0x20000)
        || (ssl->state == 0x4000 && (SSL_ctrl(ssl, 0x20, 0, 0) & 0x40000))) {
        ssl->shutdown = 3;
        return 1;
    }
    if (!(ssl->shutdown & 1)) {
        ssl->shutdown |= 1;
        ret = ssl3_send_alert(ssl, 1, 0);
        if (ret <= 0) {
            return ret;
        }
    } else if (ssl->s3->alert_dispatch) {
        ret = ssl3_dispatch_alert(ssl);
        if (ret <= 0) {
            return ret;
        }
    }
    if ((ssl->shutdown & 1) && (SSL_ctrl(ssl, 0x20, 0, 0) & 0x40000)) {
        return 1;
    }
    if (!(ssl->shutdown & 2)) {
        ret = ssl3_read_bytes(ssl, 0, 0, 0);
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
} Ssl3WriteState;
typedef struct {
    u8 pad0[0x10];
    void *wbio;
    void *bbio;
    s32 rwstate;
    u8 pad1C[0x54 - 0x1C];
    Ssl3WriteState *s3;
} Ssl3WriteSsl;

extern s32 *libc_context_slot(void);
extern s32 ssl3_check_renegotiation(void *);
extern s32 ssl3_write_bytes(void *, s32, const void *, s32);
extern s64 bio_ctrl(void *, s32, s32, void *);

/* ssl3_write: Write len bytes of application data from buf through ssl, flushing delayed
 * handshake output. Return bytes written or an I/O status. */
s32 ssl3_write(Ssl3WriteSsl *ssl, const void *buf, s32 len) {
    s32 ret, n;

    *libc_context_slot() = 0;
    if (ssl->s3->renegotiate) {
        ssl3_check_renegotiation(ssl);
    }
    if ((ssl->s3->flags & 4) && ssl->wbio == ssl->bbio) {
        if (ssl->s3->delay_buf_pop_ret == 0) {
            ret = ssl3_write_bytes(ssl, 0x17, buf, len);
            if (ret <= 0) {
                return ret;
            }
            ssl->s3->delay_buf_pop_ret = ret;
        }
    flush:
        ssl->rwstate = 2;
        n = bio_ctrl(ssl->wbio, 0xB, 0, 0);
        if (n <= 0) {
            return n;
        }
        ssl->rwstate = 1;
        ssl_free_buffering(ssl);
        ssl->s3->flags &= ~4;
        ret = ssl->s3->delay_buf_pop_ret;
        ssl->s3->delay_buf_pop_ret = 0;
    } else {
        ret = ssl3_write_bytes(ssl, 0x17, buf, len);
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
} Ssl3ReadState;
typedef struct {
    u8 pad0[0x1C];
    s32 in_handshake;
    u8 pad20[0x54 - 0x20];
    Ssl3ReadState *s3;
} Ssl3ReadSsl;

extern s32 *libc_context_slot(void);
extern s32 ssl3_check_renegotiation(void *);
extern s32 ssl3_read_bytes(void *, s32, void *, s32);
extern long err_get_error(void);

/* ssl3_read: Read up to len application bytes into buf from ssl. Retry across renegotiation and
 * return the count or I/O status. */
s32 ssl3_read(Ssl3ReadSsl *ssl, void *buf, s32 len) {
    s32 ret;

    *libc_context_slot() = 0;
    if (ssl->s3->renegotiate) {
        ssl3_check_renegotiation(ssl);
    }
    ssl->s3->in_read_app_data = 1;
    ret = ssl3_read_bytes(ssl, 0x17, buf, len);
    if (ret == -1 && ssl->s3->in_read_app_data == 0) {
        err_get_error();
        ssl->s3->in_read_app_data = 0;
        ssl->in_handshake++;
        ret = ssl3_read_bytes(ssl, 0x17, buf, len);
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
} Ssl3PeekRecord;
typedef struct {
    u8 pad0[0xB4];
    Ssl3PeekRecord rrec;
} Ssl3PeekState;
typedef struct {
    u8 pad0[0x54];
    Ssl3PeekState *s3;
} Ssl3PeekSsl;

extern void *mp_memcpy(void *, const void *, unsigned int);

/* ssl3_peek: Copy up to len application bytes from ssl to buf without consuming them. Return the
 * count or read status. */
s32 ssl3_peek(Ssl3PeekSsl *ssl, u8 *buf, u32 len) {
    Ssl3PeekRecord *record = &ssl->s3->rrec;
    u32 n;

    if (record->length == 0 || record->type != 0x17) {
        n = ssl3_read((void *)ssl, buf, 1);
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
    mp_memcpy(buf, record->data + record->off, n);
    return n;
}
/* localdecomp:end func_L39_004C30E0 */
