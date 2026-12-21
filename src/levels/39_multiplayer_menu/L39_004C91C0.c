#include "common.h"

/* localdecomp:start func_L39_004C91C0 */
typedef struct Ssl3WriteBytesView_004C91C0 {
    u8 pad0[0xE4];
    s32 written;
} Ssl3WriteBytesView_004C91C0;

typedef struct Ssl3WriteBytesView2_004C91C0 Ssl3WriteBytesView2_004C91C0;
typedef void (*Cb_004C91C0)(Ssl3WriteBytesView2_004C91C0 *, s32, s32);

typedef struct SDC_004C91C0 {
    u8 pad0[0x88];
    Cb_004C91C0 io_callback;
    s32 io_arg;
} SDC_004C91C0;

struct Ssl3WriteBytesView2_004C91C0 {
    u8 pad0[0x18];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake)(Ssl3WriteBytesView2_004C91C0 *);
    u8 pad24[0x54 - 0x24];
    Ssl3WriteBytesView_004C91C0 *ssl3;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 io_callback;
    s32 io_arg;
    u8 padD4[0xDC - 0xD4];
    SDC_004C91C0 *ctx;
    u8 padE0[0x110 - 0xE0];
    u32 max_write;
};

extern s32 func_L39_004C4EE0(Ssl3WriteBytesView2_004C91C0 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004C9368(Ssl3WriteBytesView2_004C91C0 *, s32, s32, s32);
extern void func_L39_004C23F8(Ssl3WriteBytesView2_004C91C0 *, s32, s32);

/* ssl3_write_bytes: Split len bytes from buf into records of type on ssl. Preserve progress for
 * retries and return the byte count or I/O status. */
s32 func_L39_004C91C0(Ssl3WriteBytesView2_004C91C0 *ssl, s32 type, s32 buf, s32 len)
{
    Cb_004C91C0 cb = 0;
    s32 cbarg = 0;
    s32 done;
    s32 written;
    s32 cursor;

    ssl->rwstate = 1;
    done = ssl->ssl3->written;
    ssl->ssl3->written = 0;
    if ((func_L39_004C4EE0(ssl) & 0x3000) && ssl->in_handshake == 0) {
        if (ssl->handshake == 0) {
            func_L39_004BC6C8(0x14, 0x9F, 0x44D, 0, 0);
            return -1;
        }
        written = ssl->handshake(ssl);
        if (written < 0) {
            return written;
        }
        if (written == 0) {
            func_L39_004BC6C8(0x14, 0x9F, 0xE5, 0, 0);
            return -1;
        }
    }
    len -= done;
    for (;;) {
        cursor = buf + done;
        written = func_L39_004C9368(ssl, type, cursor, ssl->max_write < len ? ssl->max_write : len);
        if (ssl->in_handshake == 0) {
            if (ssl->io_callback != 0) {
                cb = ssl->io_callback;
                cbarg = ssl->io_arg;
            } else if (ssl->ctx->io_callback != 0) {
                cbarg = ssl->ctx->io_arg;
                cb = ssl->ctx->io_callback;
            }
            if (cb != 0) {
                cb(ssl, 8, cbarg);
            }
        }
        if (written <= 0) {
            ssl->ssl3->written = done;
            return written;
        }
        if (type == 0x16) {
            func_L39_004C23F8(ssl, cursor, written);
        }
        if (written == len) {
            return done + written;
        }
        len -= written;
        done += written;
    }
}
/* localdecomp:end func_L39_004C91C0 */

/* localdecomp:start func_L39_004C9368 */
struct Ssl3WriteRecordView_004C9368;
struct Ssl3WriteRecordView2_004C9368;

typedef struct Ssl3WriteRecordView3_004C9368 {
    s32 (*enc)(struct Ssl3WriteRecordView_004C9368 *, s32);
    s32 (*mac)(struct Ssl3WriteRecordView_004C9368 *, u8 *, s32);
} Ssl3WriteRecordView3_004C9368;

typedef struct Ssl3WriteRecordView4_004C9368 {
    char _p0[0x54];
    Ssl3WriteRecordView3_004C9368 *enc;
} Ssl3WriteRecordView4_004C9368;

typedef struct Ssl3WriteRecordView_004C9368 {
    s32 version;
    s32 f4;
    Ssl3WriteRecordView4_004C9368 *method;
    char _pC[0x54 - 0xC];
    struct Ssl3WriteRecordView2_004C9368 *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} Ssl3WriteRecordView_004C9368;

typedef struct Ssl3WriteRecordView5_004C9368 {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} Ssl3WriteRecordView5_004C9368;

typedef struct Ssl3WriteRecordView6_004C9368 {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} Ssl3WriteRecordView6_004C9368;

typedef struct Ssl3WriteRecordView2_004C9368 {
    char _p0[0x9C];
    Ssl3WriteRecordView5_004C9368 wbuf;
    char _pB0[0xCC - 0xB0];
    Ssl3WriteRecordView6_004C9368 wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} Ssl3WriteRecordView2_004C9368;

struct Ssl3WritePendingView2_004C9568;
extern s32 func_L39_004C9568(struct Ssl3WritePendingView2_004C9568 *, s32, s32, s32);
extern s32 func_L39_004CA000(void *);
extern void *func_0011D380(void *, const void *, unsigned int);

/* ssl3_write_record: Build a record of type from len bytes at input and send it on connection.
 * Return the count or I/O status. */
s32 func_L39_004C9368(Ssl3WriteBytesView2_004C91C0 *connection, s32 type, s32 input, s32 len) {
    Ssl3WriteRecordView_004C9368 *ssl = (Ssl3WriteRecordView_004C9368 *)connection;
    u8 *buf = (u8 *)input;
    u8 *p;
    u8 *plen;
    s32 i;
    s32 mac_size;
    s32 clear = 0;
    Ssl3WriteRecordView6_004C9368 *wr;
    Ssl3WriteRecordView5_004C9368 *wb;
    void *sess;

    if (ssl->s3->wbuf.left != 0) {
        return func_L39_004C9568((struct Ssl3WritePendingView2_004C9568 *)ssl, type, (s32)buf, len);
    }
    if (ssl->s3->alert_dispatch) {
        i = func_L39_004CA000(ssl);
        if (i <= 0) {
            return i;
        }
    }
    if (len == 0) {
        return len;
    }
    wr = &ssl->s3->wrec;
    wb = &ssl->s3->wbuf;
    sess = ssl->session;
    if (sess == 0 || ssl->enc_write_ctx == 0 || ssl->write_hash == 0) {
        clear = 1;
    }
    if (clear) {
        mac_size = 0;
    } else {
        mac_size = ssl->mac_size;
    }
    p = wb->buf;
    *(p++) = type & 0xFF;
    wr->type = type;
    *(p++) = ssl->version >> 8;
    *(p++) = ssl->version & 0xFF;
    plen = p;
    p += 2;
    wr->data = p;
    wr->length = len;
    wr->input = buf;
    func_0011D380(wr->data, wr->input, wr->length);
    wr->input = wr->data;
    if (mac_size != 0) {
        if (ssl->method->enc->mac(ssl, &p[wr->length], 1) <= 0) {
            goto err;
        }
        wr->length += mac_size;
        wr->input = p;
        wr->data = p;
    }
    ssl->method->enc->enc(ssl, 1);
    plen[0] = wr->length >> 8;
    plen[1] = wr->length & 0xFF;
    wr->type = type;
    wr->length += 5;
    wb->left = wr->length;
    wb->offset = 0;
    ssl->s3->wpend_tot = len;
    ssl->s3->wpend_buf = buf;
    ssl->s3->wpend_type = type;
    ssl->s3->wpend_ret = len;
    return func_L39_004C9568((struct Ssl3WritePendingView2_004C9568 *)ssl, type, (s32)buf, len);
err:
    return -1;
}
/* localdecomp:end func_L39_004C9368 */

/* localdecomp:start func_L39_004C9568 */
typedef struct Ssl3WritePendingView_004C9568 {
    u8 pad0[0xA4];
    s32 remaining;
    s32 offset;
    s32 buffer;
    u8 padB0[0x38];
    s32 pending_len;
    s32 pending_type;
    s32 result;
    s32 pending_buf;
} Ssl3WritePendingView_004C9568;

typedef struct Ssl3WritePendingView2_004C9568 {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x38];
    Ssl3WritePendingView_004C9568 *ssl3;
} Ssl3WritePendingView2_004C9568;

extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004DACB0(s32, s32, s32);

/* ssl3_write_pending: Resume the write on ssl after checking type, buf and length. Return the
 * saved plaintext count or an I/O status. */
s32 func_L39_004C9568(Ssl3WritePendingView2_004C9568 *ssl, s32 type, s32 buf, s32 length) {
    s32 written;
    /* Retries must describe the record that owns the pending ciphertext. */
    if (length < ssl->ssl3->pending_len || ssl->ssl3->pending_buf != buf || ssl->ssl3->pending_type != type) {
        func_L39_004BC6C8(0x14, 0xA0, 0x7F, 0, 0);
        return -1;
    }
    for (;;) {
        *func_0011A6E0() = 0;
        if (ssl->write_bio != 0) {
            ssl->rwstate = 2;
            written = func_L39_004DACB0(ssl->write_bio, ssl->ssl3->buffer + ssl->ssl3->offset, ssl->ssl3->remaining);
        } else {
            func_L39_004BC6C8(0x14, 0xA0, 0x80, 0, 0);
            written = -1;
        }
        if (written == ssl->ssl3->remaining) {
            ssl->ssl3->remaining = 0;
            ssl->rwstate = 1;
            return ssl->ssl3->result;
        }
        if (written <= 0) {
            return written;
        }
        ssl->ssl3->offset += written;
        ssl->ssl3->remaining -= written;
    }
}
/* localdecomp:end func_L39_004C9568 */

/* localdecomp:start func_L39_004C9678 */
typedef struct REC_004C9678 {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} REC_004C9678;

typedef struct Ssl3ReadBytesView_004C9678 {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 read_buffer;
    u8 pad98[0xB4 - 0x98];
    REC_004C9678 rrec;
    u8 padC4[0x100 - 0xC4];
    s32 change_cipher_spec;
    s32 warning_alert;
    s32 fatal_alert;
    u8 pad10C[0x114 - 0x10C];
    s32 renegotiate;
    s32 num_renegotiations;
    u8 pad11C[0x120 - 0x11C];
    s32 in_read_app_data;
} Ssl3ReadBytesView_004C9678;

typedef struct SESS_004C9678 {
    u8 pad0[0xAC];
    s32 cipher;
} SESS_004C9678;

typedef struct Ssl3ReadBytesView2_004C9678 Ssl3ReadBytesView2_004C9678;
typedef void (*Cb3_004C9678)(Ssl3ReadBytesView2_004C9678 *, s32, s32);
typedef void (*Cb4_004C9678)(Ssl3ReadBytesView2_004C9678 *, s32, s32, s32);

typedef struct CTX_004C9678 {
    u8 pad0[0x7C];
    Cb3_004C9678 info_callback;
    Cb4_004C9678 message_callback;
    s32 message_arg;
    Cb3_004C9678 io_callback;
    s32 io_arg;
} CTX_004C9678;

struct Ssl3ReadBytesView2_004C9678 {
    s32 version;
    u8 pad4[0x18 - 4];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake)(Ssl3ReadBytesView2_004C9678 *);
    u8 pad24[4];
    s32 new_session;
    s32 shutdown;
    s32 state;
    u8 pad34[4];
    s32 read_state;
    u8 pad3C[0x54 - 0x3C];
    Ssl3ReadBytesView_004C9678 *ssl3;
    u8 pad58[0x70 - 0x58];
    s32 read_cipher;
    u8 pad74[0xB0 - 0x74];
    SESS_004C9678 *session;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 info_callback;
    Cb4_004C9678 message_callback;
    s32 message_arg;
    Cb3_004C9678 io_callback;
    s32 io_arg;
    u8 padD4[0xDC - 0xD4];
    CTX_004C9678 *ctx;
};

extern s32 func_L39_004C21E0(void *);
extern s32 func_L39_004C8E30(void *);
extern void func_L39_004C3198(void *);
extern s32 func_L39_004C31D8(void *);
extern s32 func_L39_004C9E08(void *);
extern void func_L39_004CBA18(void *, void *);
extern void *func_L39_004EC7B8(void *);
extern void func_L39_004BB428(void *);
extern void func_L39_004BB400(void *);
extern void func_L39_004DE348(s32, ...);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void *func_0011D380(void *, const void *, unsigned int);
extern u8 D_L39_00475C40[];
extern u8 D_L39_00475C48[];
extern s32 func_L39_004C9F50(void *, s32, s32);

/* ssl3_read_bytes: Read up to len bytes of type into buf on ssl. Handle alerts, cipher changes
 * and renegotiation between records. Return the count or I/O status. */
s32 func_L39_004C9678(Ssl3ReadBytesView2_004C9678 *ssl, s32 type, s32 buf, s32 len)
{
    REC_004C9678 *record;
    u8 tmp[16];
    Cb3_004C9678 cbh = 0;
    Cb3_004C9678 cb = 0;
    Cb4_004C9678 cb4 = 0;
    s32 cb4arg = 0;
    s32 cbarg = 0;
    s32 al;
    s32 i;
    s32 j;
    s32 ret;
    u32 n;

    if (ssl->ssl3->read_buffer == 0) {
        if (func_L39_004C21E0(ssl) == 0) {
            return -1;
        }
    }
    if (ssl->in_handshake == 0 && (func_L39_004C4EE0((Ssl3WriteBytesView2_004C91C0 *)ssl) & 0x3000)) {
        if (ssl->handshake == 0) {
            func_L39_004BC6C8(0x14, 0x95, 0x44D, 0, 0);
            goto err;
        }
        i = ssl->handshake(ssl);
        if (i < 0) {
            return i;
        }
        if (i == 0) {
            func_L39_004BC6C8(0x14, 0x95, 0xE5, 0, 0);
            goto err;
        }
    }
start:
    ssl->rwstate = 1;
    record = &ssl->ssl3->rrec;
    if (record->length == 0 || ssl->read_state == 0xF1) {
        ret = func_L39_004C8E30(ssl);
        if (ret <= 0) {
            return ret;
        }
    }
    if ((ssl->ssl3->change_cipher_spec != 0 && record->type != 0x16) ||
        ((ssl->ssl3->flags & 0x800000) && record->type != 0x14)) {
        func_L39_004BC6C8(0x14, 0x95, 0x91, 0, 0);
        goto err;
    }
    if (ssl->shutdown & 2) {
        record->length = 0;
        ssl->rwstate = 1;
        return 0;
    }
    if (record->type == 0x16 && record->length == 4 && record->data[0] == 0 && ssl->session != 0 && ssl->session->cipher != 0) {
        if (record->data[1] != 0 || record->data[2] != 0 || record->data[3] != 0) {
            func_L39_004BC6C8(0x14, 0x95, 0x69, 0, 0);
            goto err;
        }
        if (ssl->info_callback != 0) {
            cbh = ssl->info_callback;
        } else if (ssl->ctx->info_callback != 0) {
            cbh = ssl->ctx->info_callback;
        }
        if (cbh != 0) {
            s32 save = ssl->state;
            ssl->state = 0x1101;
            cbh(ssl, 0x1001, 1);
            ssl->state = save;
        }
        if (func_L39_004C4EE0((Ssl3WriteBytesView2_004C91C0 *)ssl) == 3 && !(ssl->ssl3->flags & 1) && ssl->ssl3->renegotiate == 0) {
            func_L39_004C3198(ssl);
            if (func_L39_004C31D8(ssl) != 0) {
                j = ssl->handshake(ssl);
                if (j < 0) {
                    return j;
                }
                if (j == 0) {
                    func_L39_004BC6C8(0x14, 0x95, 0xE5, 0, 0);
                    goto err;
                }
            }
        }
        record->length = 0;
        goto start;
    }
    if (record->type != type || (ssl->shutdown & 1)) {
        if (record->type == 0x15) {
            al = 0x32;
            if (record->length != 2 || record->off != 0) {
                func_L39_004BC6C8(0x14, 0x95, 0x65, 0, 0);
                goto f_err;
            }
            i = record->data[0];
            j = record->data[1];
            record->length = 0;
            if (ssl->info_callback != 0) {
                cb = ssl->info_callback;
            } else if (ssl->ctx->info_callback != 0) {
                cb = ssl->ctx->info_callback;
            }
            if (ssl->message_callback != 0) {
                cb4 = ssl->message_callback;
                cb4arg = ssl->message_arg;
            } else if (ssl->ctx->message_callback != 0) {
                cb4arg = ssl->ctx->message_arg;
                cb4 = ssl->ctx->message_callback;
            }
            if (cb != 0) {
                cb(ssl, 0x4004, (i << 8) | j);
            }
            if (cb4 != 0) {
                cb4(ssl, 0x4004, (i << 8) | j, cb4arg);
            }
            if (i == 1) {
                ssl->ssl3->warning_alert = j;
                if (j == 0) {
                    ssl->shutdown |= 2;
                    return 0;
                }
                record->length = 0;
                goto start;
            }
            if (i == 2) {
                ssl->rwstate = 1;
                ssl->ssl3->fatal_alert = j;
                func_L39_004BC6C8(0x14, 0x95, j + 0x3E8, 0, 0);
                func_00120048(tmp, D_L39_00475C40, j);
                func_L39_004DE348(2, D_L39_00475C48, tmp);
                ssl->shutdown |= 2;
                func_L39_004CBA18(ssl->ctx, ssl->session);
                return 0;
            }
            al = 0x2F;
            func_L39_004BC6C8(0x14, 0x95, 0xF6, 0, 0);
            goto f_err;
        }
        if (ssl->shutdown & 1) {
            ssl->rwstate = 1;
            record->length = 0;
            return 0;
        }
        if (record->type == 0x14) {
            if (record->length != 1 || record->off != 0 || record->data[0] != 1) {
                func_L39_004BC6C8(0x14, 0x95, 0x67, 0, 0);
                goto err;
            }
            record->length = 0;
            ssl->ssl3->change_cipher_spec = 1;
            if (func_L39_004C9E08(ssl) == 0) {
                goto err;
            }
            goto start;
        }
        if (record->type == 0x16 && ssl->in_handshake == 0) {
            if ((ssl->state & 0xFFF) == 3 && !(ssl->ssl3->flags & 1)) {
                if (ssl->ssl3->flags & 0x10) {
                    ssl->state = 0x11D0;
                    ssl->ssl3->flags &= ~0x10;
                } else {
                    ssl->state = 0x2000;
                    ssl->new_session = 1;
                }
            }
            j = ssl->handshake(ssl);
            if (j < 0) {
                return j;
            }
            if (j == 0) {
                func_L39_004BC6C8(0x14, 0x95, 0xE5, 0, 0);
                return -1;
            }
            ssl->rwstate = 3;
            {
                void *bio = func_L39_004EC7B8(ssl);
                func_L39_004BB428(bio);
                func_L39_004BB400(bio);
            }
            return -1;
        }
        switch (record->type) {
        default:
            if (ssl->version == 0x301) {
                goto start;
            }
        case 0x14:
        case 0x15:
        case 0x16:
            al = 0xA;
            func_L39_004BC6C8(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        case 0x17:
            if (ssl->ssl3->in_read_app_data != 0 && ssl->ssl3->num_renegotiations != 0 &&
                (((ssl->state & 0x1000) && ssl->state >= 0x1110 && ssl->state < 0x1121) ||
                 ((ssl->state & 0x2000) && ssl->state < 0x2121 && ssl->state >= 0x2110))) {
                ssl->ssl3->in_read_app_data = 0;
                return -1;
            }
            al = 0xA;
            func_L39_004BC6C8(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        }
    } else {
        if ((func_L39_004C4EE0((Ssl3WriteBytesView2_004C91C0 *)ssl) & 0x3000) && type == 0x17 && ssl->read_cipher == 0) {
            al = 0xA;
            func_L39_004BC6C8(0x14, 0x95, 0x64, 0, 0);
            goto f_err;
        }
        if (ssl->in_handshake == 0) {
            if (ssl->io_callback != 0) {
                cb = ssl->io_callback;
                cbarg = ssl->io_arg;
            } else if (ssl->ctx->io_callback != 0) {
                cbarg = ssl->ctx->io_arg;
                cb = ssl->ctx->io_callback;
            }
            if (cb != 0) {
                cb(ssl, 4, cbarg);
            }
        }
        if (len <= 0) {
            return len;
        }
        n = len;
        if (record->length < n) {
            n = record->length;
        }
        func_0011D380((void *)buf, record->data + record->off, n);
        record->length -= n;
        record->off += n;
        if (record->length == 0) {
            ssl->read_state = 0xF0;
            record->off = 0;
        }
        if (type == 0x16) {
            func_L39_004C23F8((Ssl3WriteBytesView2_004C91C0 *)ssl, buf, n);
        }
        return n;
    }
f_err:
    func_L39_004C9F50(ssl, 2, al);
err:
    return -1;
}
/* localdecomp:end func_L39_004C9678 */

/* localdecomp:start func_L39_004C9E08 */
typedef struct ENC_004C9E08 {
    u8 pad0[8];
    s32 (*setup_key_block)(void *);
    u8 padC[4];
    s32 (*change_cipher_state)(void *, s32);
    s32 (*final_finish_mac)(void *, s32, s32, u8 *, s32, u8 *);
    u8 pad18[8];
    u8 client_label[0x14];
    s32 client_len;
    u8 server_label[0x14];
    s32 server_len;
} ENC_004C9E08;

typedef struct METH_004C9E08 {
    u8 pad0[0x54];
    ENC_004C9E08 *enc;
} METH_004C9E08;

typedef struct Ssl3FinishMacView_004C9E08 {
    unsigned long flags;
    u8 pad8[0xF0];
    s32 md5_ctx;
    s32 sha1_ctx;
    u8 pad100[0x28];
    u8 finish_md[4];
    u8 pad12C[0x30];
    s32 new_cipher;
    u8 pad160[0x28];
    s32 key_block;
} Ssl3FinishMacView_004C9E08;

typedef struct SESS_004C9E08 {
    u8 pad0[0xAC];
    s32 cipher;
} SESS_004C9E08;

typedef struct CTX_004C9E08 {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
} CTX_004C9E08;

typedef struct Ssl3FinishMacView2_004C9E08 {
    u8 pad0[8];
    METH_004C9E08 *method;
    u8 padC[0x24];
    s32 state;
    u8 pad34[0x20];
    Ssl3FinishMacView_004C9E08 *s3;
    u8 pad58[0x58];
    SESS_004C9E08 *session;
    u8 padB4[0xC];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0x18];
    CTX_004C9E08 *ctx;
} Ssl3FinishMacView2_004C9E08;

/* ssl3_finish_mac: Notify the progress callback and return the peer Finished digest length
 * computed for connection. */
s32 func_L39_004C9E08(void *connection) {
    Ssl3FinishMacView2_004C9E08 *ssl = connection;
    s32 saved_state = ssl->state;
    s32 event;
    s32 newstate;
    void (*cb)(void *, s32, s32);
    u8 *label;
    s32 llen;

    if (saved_state & 0x2000) {
        event = 0x21;
        newstate = 0x11A0;
    } else {
        event = 0x11;
        newstate = 0x11C0;
    }
    cb = 0;
    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else if (ssl->ctx->info_callback != 0) {
        cb = ssl->ctx->info_callback;
    }
    if (cb != 0) {
        ssl->state = newstate;
        cb(ssl, 0x1001, 1);
        ssl->state = saved_state;
    }
    if (ssl->s3->key_block == 0) {
        ssl->session->cipher = ssl->s3->new_cipher;
        if (!ssl->method->enc->setup_key_block(ssl)) {
            return 0;
        }
    }
    if (!ssl->method->enc->change_cipher_state(ssl, event)) {
        return 0;
    }
    if ((ssl->state & 0x1000) || (ssl->s3->flags & 0x10)) {
        label = ssl->method->enc->server_label;
        llen = ssl->method->enc->server_len;
    } else {
        label = ssl->method->enc->client_label;
        llen = ssl->method->enc->client_len;
    }
    return ssl->method->enc->final_finish_mac(ssl, ssl->s3->md5_ctx, ssl->s3->sha1_ctx, label, llen, ssl->s3->finish_md) != 0;
}
/* localdecomp:end func_L39_004C9E08 */

/* localdecomp:start func_L39_004C9F50 */
extern void func_L39_004CBA18(void *, void *);
extern s32 func_L39_004CA000(void *);

typedef struct SV_004C9F50 {
    u8 pad0[0x50];
    s32 (*alert_code)(s32);
} SV_004C9F50;

typedef struct SW_004C9F50 {
    u8 pad0[0x54];
    SV_004C9F50 *enc;
} SW_004C9F50;

typedef struct SX_004C9F50 {
    u8 pad0[0xA4];
    s32 write_left;
    u8 padA8[0x10C - 0xA8];
    s32 alert_pending;
    u8 alert_level;
    u8 alert_description;
} SX_004C9F50;

typedef struct Ssl3SendAlertView_004C9F50 {
    u8 pad0[8];
    SW_004C9F50 *method;
    u8 padC[0x54 - 0xC];
    SX_004C9F50 *ssl3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    void *ctx;
} Ssl3SendAlertView_004C9F50;

/* ssl3_send_alert: Map description to a protocol alert on connection. Drop the session on a
 * fatal level. Return the send status or -1 when queued. */
s32 func_L39_004C9F50(void *connection, s32 level, s32 description) {
    Ssl3SendAlertView_004C9F50 *ssl = connection;
    s32 code = ssl->method->enc->alert_code(description);
    if (code < 0) {
        return 1;
    }
    if (level == 2 && ssl->session != 0) {
        func_L39_004CBA18(ssl->ctx, ssl->session);
    }
    ssl->ssl3->alert_pending = 1;
    ssl->ssl3->alert_level = level;
    ssl->ssl3->alert_description = code;
    if (ssl->ssl3->write_left == 0) {
        return func_L39_004CA000(ssl);
    }
    return -1;
}
/* localdecomp:end func_L39_004C9F50 */

/* localdecomp:start func_L39_004CA000 */
typedef void (*Fn_004CA000)();
typedef struct Ssl3DispatchAlertView_004CA000 {
    char p0[0x10C];
    s32 alert_pending;
    s8 alert_level;
    s8 alert_description;
} Ssl3DispatchAlertView_004CA000;
typedef struct Ssl3DispatchAlertView2_004CA000 {
    char p0[0x7C];
    Fn_004CA000 info_callback;
    Fn_004CA000 message_callback;
    s32 message_arg;
} Ssl3DispatchAlertView2_004CA000;
typedef struct Ssl3DispatchAlertView3_004CA000 {
    char p0[0x10];
    s32 write_bio;
    char p14[4];
    s32 rwstate;
    char p1C[0x38];
    Ssl3DispatchAlertView_004CA000 *ssl3;
    char p58[0x68];
    Fn_004CA000 info_callback;
    Fn_004CA000 message_callback;
    s32 message_arg;
    char pCC[0x10];
    Ssl3DispatchAlertView2_004CA000 *ctx;
    s32 flush;
} Ssl3DispatchAlertView3_004CA000;
extern s64 func_L39_004DAE48(s32, s32, s32, s32);
extern s32 func_L39_004BB460(s32);

/* ssl3_dispatch_alert: Send the pending alert on connection and notify the callbacks. Return the
 * write result. */
s32 func_L39_004CA000(void *connection) {
    Ssl3DispatchAlertView3_004CA000 *ssl = connection;
    s32 ret;
    Fn_004CA000 fn;
    s32 arg = 0;

    ssl->ssl3->alert_pending = 0;
    ret = func_L39_004C9368(connection, 0x15, (s32)&ssl->ssl3->alert_level, 2);
    if (ret <= 0) {
        ssl->ssl3->alert_pending = 1;
    } else {
        if (ssl->ssl3->alert_level == 2) {
            func_L39_004DAE48(ssl->write_bio, 0xB, 0, 0);
        }
        if (ssl->flush != 0) {
            ssl->rwstate = 2;
            if ((s32)func_L39_004DAE48(ssl->write_bio, 0xB, 0, 0) < 0) {
                if (func_L39_004BB460(ssl->write_bio) != 0) {
                    ssl->ssl3->alert_pending = 1;
                }
                return -1;
            }
            ssl->rwstate = 1;
        }
        if (ssl->info_callback != 0) {
            fn = ssl->info_callback;
        } else {
            fn = ssl->ctx->info_callback;
        }
        if (fn != 0) {
            fn(ssl, 0x4008, (ssl->ssl3->alert_level << 8) | ssl->ssl3->alert_description);
        }
        fn = 0;
        if (ssl->message_callback != 0) {
            fn = ssl->message_callback;
            arg = ssl->message_arg;
        } else if (ssl->ctx->message_callback != 0) {
            arg = ssl->ctx->message_arg;
            fn = ssl->ctx->message_callback;
        }
        if (fn != 0) {
            fn(ssl, 0x4008, (ssl->ssl3->alert_level << 8) | ssl->ssl3->alert_description, arg);
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004CA000 */

/* localdecomp:start func_L39_004CA180 */
typedef struct S3C_004CA180 {
    s32 length;
    s32 data;
} S3C_004CA180;

typedef struct Ssl3DoWriteView_004CA180 {
    u8 pad0[0x3C];
    S3C_004CA180 *init_buf;
    s32 init_num;
    s32 init_off;
} Ssl3DoWriteView_004CA180;

/* ssl3_do_write: Send the pending handshake bytes as records of type on connection. Return 1
 * when complete, zero if partial or -1. */
s32 func_L39_004CA180(void *connection, s32 type) {
    Ssl3DoWriteView_004CA180 *ssl = connection;
    s32 written;

    written = func_L39_004C91C0(connection, type, ssl->init_buf->data + ssl->init_off, ssl->init_num);
    if (written == ssl->init_num) {
        return 1;
    }
    if (written < 0) {
        return -1;
    }
    ssl->init_num -= written;
    ssl->init_off += written;
    return 0;
}
/* localdecomp:end func_L39_004CA180 */
