#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004C91C0 */
typedef struct WriteBytesState {
    u8 pad0[0xE4];
    s32 written;
} WriteBytesState;

typedef struct WriteBytesSsl WriteBytesSsl;
typedef void (*Cb_004C91C0)(WriteBytesSsl *, s32, s32);

typedef struct WriteBytesCtx {
    u8 pad0[0x88];
    Cb_004C91C0 io_callback;
    s32 io_arg;
} WriteBytesCtx;

struct WriteBytesSsl {
    u8 pad0[0x18];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake)(WriteBytesSsl *);
    u8 pad24[0x54 - 0x24];
    WriteBytesState *ssl3;
    u8 pad58[0xCC - 0x58];
    Cb_004C91C0 io_callback;
    s32 io_arg;
    u8 padD4[0xDC - 0xD4];
    WriteBytesCtx *ctx;
    u8 padE0[0x110 - 0xE0];
    u32 max_write;
};

extern s32 SSL_state(WriteBytesSsl *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl3_write_record(WriteBytesSsl *, s32, s32, s32);
extern void ssl3_update_finished_hashes(WriteBytesSsl *, s32, s32);

/* ssl3_write_bytes: Split len bytes from buf into records of type on ssl. Preserve progress for
 * retries and return the byte count or I/O status. */
s32 ssl3_write_bytes(WriteBytesSsl *ssl, s32 type, s32 buf, s32 len)
{
    Cb_004C91C0 cb = 0;
    s32 cbarg = 0;
    s32 done;
    s32 written;
    s32 cursor;

    ssl->rwstate = 1;
    done = ssl->ssl3->written;
    ssl->ssl3->written = 0;
    if ((SSL_state(ssl) & 0x3000) && ssl->in_handshake == 0) {
        if (ssl->handshake == 0) {
            ERR_put_error(0x14, 0x9F, 0x44D, 0, 0);
            return -1;
        }
        written = ssl->handshake(ssl);
        if (written < 0) {
            return written;
        }
        if (written == 0) {
            ERR_put_error(0x14, 0x9F, 0xE5, 0, 0);
            return -1;
        }
    }
    len -= done;
    for (;;) {
        cursor = buf + done;
        written = ssl3_write_record(ssl, type, cursor, ssl->max_write < len ? ssl->max_write : len);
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
            ssl3_update_finished_hashes(ssl, cursor, written);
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
struct WriteRecordSsl;
struct WriteRecordState;

typedef struct WriteRecordEncMethod {
    s32 (*enc)(struct WriteRecordSsl *, s32);
    s32 (*mac)(struct WriteRecordSsl *, u8 *, s32);
} WriteRecordEncMethod;

typedef struct WriteRecordMethod {
    char _p0[0x54];
    WriteRecordEncMethod *enc;
} WriteRecordMethod;

typedef struct WriteRecordSsl {
    s32 version;
    s32 f4;
    WriteRecordMethod *method;
    char _pC[0x54 - 0xC];
    struct WriteRecordState *s3;
    char _p58[0x74 - 0x58];
    s32 mac_size;
    void *write_hash;
    void *enc_write_ctx;
    char _p80[0xB0 - 0x80];
    void *session;
} WriteRecordSsl;

typedef struct WriteRecordBuffer {
    char _p0[8];
    s32 left;
    s32 offset;
    u8 *buf;
} WriteRecordBuffer;

typedef struct WriteRecordData {
    s32 type;
    u32 length;
    s32 f8;
    u8 *data;
    u8 *input;
} WriteRecordData;

typedef struct WriteRecordState {
    char _p0[0x9C];
    WriteRecordBuffer wbuf;
    char _pB0[0xCC - 0xB0];
    WriteRecordData wrec;
    char _pE0[0xE8 - 0xE0];
    u32 wpend_tot;
    s32 wpend_type;
    s32 wpend_ret;
    u8 *wpend_buf;
    char _pF8[0x10C - 0xF8];
    s32 alert_dispatch;
} WriteRecordState;

struct WritePendingSsl;
extern s32 ssl3_write_pending(struct WritePendingSsl *, s32, s32, s32);
extern s32 ssl3_dispatch_alert(void *);
extern void *mp_memcpy(void *, const void *, unsigned int);

/* ssl3_write_record: Build a record of type from len bytes at input and send it on connection.
 * Return the count or I/O status. */
s32 ssl3_write_record(WriteBytesSsl *connection, s32 type, s32 input, s32 len) {
    WriteRecordSsl *ssl = (WriteRecordSsl *)connection;
    u8 *buf = (u8 *)input;
    u8 *p;
    u8 *plen;
    s32 i;
    s32 mac_size;
    s32 clear = 0;
    WriteRecordData *wr;
    WriteRecordBuffer *wb;
    void *sess;

    if (ssl->s3->wbuf.left != 0) {
        return ssl3_write_pending((struct WritePendingSsl *)ssl, type, (s32)buf, len);
    }
    if (ssl->s3->alert_dispatch) {
        i = ssl3_dispatch_alert(ssl);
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
    mp_memcpy(wr->data, wr->input, wr->length);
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
    return ssl3_write_pending((struct WritePendingSsl *)ssl, type, (s32)buf, len);
err:
    return -1;
}
/* localdecomp:end func_L39_004C9368 */

/* localdecomp:start func_L39_004C9568 */
typedef struct WritePendingState {
    u8 pad0[0xA4];
    s32 remaining;
    s32 offset;
    s32 buffer;
    u8 padB0[0x38];
    s32 pending_len;
    s32 pending_type;
    s32 result;
    s32 pending_buf;
} WritePendingState;

typedef struct WritePendingSsl {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x38];
    WritePendingState *ssl3;
} WritePendingSsl;

extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 *libc_context_slot(void);
extern s32 BIO_write(s32, s32, s32);

/* ssl3_write_pending: Resume the write on ssl after checking type, buf and length. Return the
 * saved plaintext count or an I/O status. */
s32 ssl3_write_pending(WritePendingSsl *ssl, s32 type, s32 buf, s32 length) {
    s32 written;
    /* Retries must describe the record that owns the pending ciphertext. */
    if (length < ssl->ssl3->pending_len || ssl->ssl3->pending_buf != buf || ssl->ssl3->pending_type != type) {
        ERR_put_error(0x14, 0xA0, 0x7F, 0, 0);
        return -1;
    }
    for (;;) {
        *libc_context_slot() = 0;
        if (ssl->write_bio != 0) {
            ssl->rwstate = 2;
            written = BIO_write(ssl->write_bio, ssl->ssl3->buffer + ssl->ssl3->offset, ssl->ssl3->remaining);
        } else {
            ERR_put_error(0x14, 0xA0, 0x80, 0, 0);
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
typedef struct ReadBytesRecord {
    s32 type;
    u32 length;
    s32 off;
    u8 *data;
} ReadBytesRecord;

typedef struct ReadBytesState {
    u64 flags;
    u8 pad8[0x94 - 8];
    s32 read_buffer;
    u8 pad98[0xB4 - 0x98];
    ReadBytesRecord rrec;
    u8 padC4[0x100 - 0xC4];
    s32 change_cipher_spec;
    s32 warning_alert;
    s32 fatal_alert;
    u8 pad10C[0x114 - 0x10C];
    s32 renegotiate;
    s32 num_renegotiations;
    u8 pad11C[0x120 - 0x11C];
    s32 in_read_app_data;
} ReadBytesState;

typedef struct ReadBytesSession {
    u8 pad0[0xAC];
    s32 cipher;
} ReadBytesSession;

typedef struct ReadBytesSsl ReadBytesSsl;
typedef void (*Cb3_004C9678)(ReadBytesSsl *, s32, s32);
typedef void (*Cb4_004C9678)(ReadBytesSsl *, s32, s32, s32);

typedef struct ReadBytesCtx {
    u8 pad0[0x7C];
    Cb3_004C9678 info_callback;
    Cb4_004C9678 message_callback;
    s32 message_arg;
    Cb3_004C9678 io_callback;
    s32 io_arg;
} ReadBytesCtx;

struct ReadBytesSsl {
    s32 version;
    u8 pad4[0x18 - 4];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake)(ReadBytesSsl *);
    u8 pad24[4];
    s32 new_session;
    s32 shutdown;
    s32 state;
    u8 pad34[4];
    s32 read_state;
    u8 pad3C[0x54 - 0x3C];
    ReadBytesState *ssl3;
    u8 pad58[0x70 - 0x58];
    s32 read_cipher;
    u8 pad74[0xB0 - 0x74];
    ReadBytesSession *session;
    u8 padB4[0xC0 - 0xB4];
    Cb3_004C9678 info_callback;
    Cb4_004C9678 message_callback;
    s32 message_arg;
    Cb3_004C9678 io_callback;
    s32 io_arg;
    u8 padD4[0xDC - 0xD4];
    ReadBytesCtx *ctx;
};

extern s32 ssl3_setup_buffers(void *);
extern s32 ssl3_get_record(void *);
extern void ssl3_request_renegotiation(void *);
extern s32 ssl3_check_renegotiation(void *);
extern s32 ssl3_finish_mac(void *);
extern void ssl_ctx_remove_session(void *, void *);
extern void *ssl_get_rbio(void *);
extern void bio_reset_retry_flags(void *);
extern void bio_mark_read_retry(void *);
extern void ERR_add_error_data(s32, ...);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern void *mp_memcpy(void *, const void *, unsigned int);
extern u8 ssl_fatal_alert_format[];
extern u8 ssl_fatal_alert_prefix[];
extern s32 ssl3_send_alert(void *, s32, s32);

/* ssl3_read_bytes: Read up to len bytes of type into buf on ssl. Handle alerts, cipher changes
 * and renegotiation between records. Return the count or I/O status. */
s32 ssl3_read_bytes(ReadBytesSsl *ssl, s32 type, s32 buf, s32 len)
{
    ReadBytesRecord *record;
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
        if (ssl3_setup_buffers(ssl) == 0) {
            return -1;
        }
    }
    if (ssl->in_handshake == 0 && (SSL_state((WriteBytesSsl *)ssl) & 0x3000)) {
        if (ssl->handshake == 0) {
            ERR_put_error(0x14, 0x95, 0x44D, 0, 0);
            goto err;
        }
        i = ssl->handshake(ssl);
        if (i < 0) {
            return i;
        }
        if (i == 0) {
            ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
            goto err;
        }
    }
start:
    ssl->rwstate = 1;
    record = &ssl->ssl3->rrec;
    if (record->length == 0 || ssl->read_state == 0xF1) {
        ret = ssl3_get_record(ssl);
        if (ret <= 0) {
            return ret;
        }
    }
    if ((ssl->ssl3->change_cipher_spec != 0 && record->type != 0x16) ||
        ((ssl->ssl3->flags & 0x800000) && record->type != 0x14)) {
        ERR_put_error(0x14, 0x95, 0x91, 0, 0);
        goto err;
    }
    if (ssl->shutdown & 2) {
        record->length = 0;
        ssl->rwstate = 1;
        return 0;
    }
    if (record->type == 0x16 && record->length == 4 && record->data[0] == 0 && ssl->session != 0 && ssl->session->cipher != 0) {
        if (record->data[1] != 0 || record->data[2] != 0 || record->data[3] != 0) {
            ERR_put_error(0x14, 0x95, 0x69, 0, 0);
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
        if (SSL_state((WriteBytesSsl *)ssl) == 3 && !(ssl->ssl3->flags & 1) && ssl->ssl3->renegotiate == 0) {
            ssl3_request_renegotiation(ssl);
            if (ssl3_check_renegotiation(ssl) != 0) {
                j = ssl->handshake(ssl);
                if (j < 0) {
                    return j;
                }
                if (j == 0) {
                    ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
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
                ERR_put_error(0x14, 0x95, 0x65, 0, 0);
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
                ERR_put_error(0x14, 0x95, j + 0x3E8, 0, 0);
                mp_sprintf(tmp, ssl_fatal_alert_format, j);
                ERR_add_error_data(2, ssl_fatal_alert_prefix, tmp);
                ssl->shutdown |= 2;
                ssl_ctx_remove_session(ssl->ctx, ssl->session);
                return 0;
            }
            al = 0x2F;
            ERR_put_error(0x14, 0x95, 0xF6, 0, 0);
            goto f_err;
        }
        if (ssl->shutdown & 1) {
            ssl->rwstate = 1;
            record->length = 0;
            return 0;
        }
        if (record->type == 0x14) {
            if (record->length != 1 || record->off != 0 || record->data[0] != 1) {
                ERR_put_error(0x14, 0x95, 0x67, 0, 0);
                goto err;
            }
            record->length = 0;
            ssl->ssl3->change_cipher_spec = 1;
            if (ssl3_finish_mac(ssl) == 0) {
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
                ERR_put_error(0x14, 0x95, 0xE5, 0, 0);
                return -1;
            }
            ssl->rwstate = 3;
            {
                void *bio = ssl_get_rbio(ssl);
                bio_reset_retry_flags(bio);
                bio_mark_read_retry(bio);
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
            ERR_put_error(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        case 0x17:
            if (ssl->ssl3->in_read_app_data != 0 && ssl->ssl3->num_renegotiations != 0 &&
                (((ssl->state & 0x1000) && ssl->state >= 0x1110 && ssl->state < 0x1121) ||
                 ((ssl->state & 0x2000) && ssl->state < 0x2121 && ssl->state >= 0x2110))) {
                ssl->ssl3->in_read_app_data = 0;
                return -1;
            }
            al = 0xA;
            ERR_put_error(0x14, 0x95, 0xF5, 0, 0);
            goto f_err;
        }
    } else {
        if ((SSL_state((WriteBytesSsl *)ssl) & 0x3000) && type == 0x17 && ssl->read_cipher == 0) {
            al = 0xA;
            ERR_put_error(0x14, 0x95, 0x64, 0, 0);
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
        mp_memcpy((void *)buf, record->data + record->off, n);
        record->length -= n;
        record->off += n;
        if (record->length == 0) {
            ssl->read_state = 0xF0;
            record->off = 0;
        }
        if (type == 0x16) {
            ssl3_update_finished_hashes((WriteBytesSsl *)ssl, buf, n);
        }
        return n;
    }
f_err:
    ssl3_send_alert(ssl, 2, al);
err:
    return -1;
}
/* localdecomp:end func_L39_004C9678 */

/* localdecomp:start func_L39_004C9E08 */
typedef struct FinishMacEncMethod {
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
} FinishMacEncMethod;

typedef struct FinishMacMethod {
    u8 pad0[0x54];
    FinishMacEncMethod *enc;
} FinishMacMethod;

typedef struct FinishMacState {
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
} FinishMacState;

typedef struct FinishMacSession {
    u8 pad0[0xAC];
    s32 cipher;
} FinishMacSession;

typedef struct FinishMacCtx {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
} FinishMacCtx;

typedef struct FinishMacSsl {
    u8 pad0[8];
    FinishMacMethod *method;
    u8 padC[0x24];
    s32 state;
    u8 pad34[0x20];
    FinishMacState *s3;
    u8 pad58[0x58];
    FinishMacSession *session;
    u8 padB4[0xC];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0x18];
    FinishMacCtx *ctx;
} FinishMacSsl;

/* ssl3_finish_mac: Notify the progress callback and return the peer Finished digest length
 * computed for connection. */
s32 ssl3_finish_mac(void *connection) {
    FinishMacSsl *ssl = connection;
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
extern void ssl_ctx_remove_session(void *, void *);
extern s32 ssl3_dispatch_alert(void *);

typedef struct SendAlertEncMethod {
    u8 pad0[0x50];
    s32 (*alert_code)(s32);
} SendAlertEncMethod;

typedef struct SendAlertMethod {
    u8 pad0[0x54];
    SendAlertEncMethod *enc;
} SendAlertMethod;

typedef struct SendAlertState {
    u8 pad0[0xA4];
    s32 write_left;
    u8 padA8[0x10C - 0xA8];
    s32 alert_pending;
    u8 alert_level;
    u8 alert_description;
} SendAlertState;

typedef struct SendAlertSsl {
    u8 pad0[8];
    SendAlertMethod *method;
    u8 padC[0x54 - 0xC];
    SendAlertState *ssl3;
    u8 pad58[0xB0 - 0x58];
    void *session;
    u8 padB4[0xDC - 0xB4];
    void *ctx;
} SendAlertSsl;

/* ssl3_send_alert: Map description to a protocol alert on connection. Drop the session on a
 * fatal level. Return the send status or -1 when queued. */
s32 ssl3_send_alert(void *connection, s32 level, s32 description) {
    SendAlertSsl *ssl = connection;
    s32 code = ssl->method->enc->alert_code(description);
    if (code < 0) {
        return 1;
    }
    if (level == 2 && ssl->session != 0) {
        ssl_ctx_remove_session(ssl->ctx, ssl->session);
    }
    ssl->ssl3->alert_pending = 1;
    ssl->ssl3->alert_level = level;
    ssl->ssl3->alert_description = code;
    if (ssl->ssl3->write_left == 0) {
        return ssl3_dispatch_alert(ssl);
    }
    return -1;
}
/* localdecomp:end func_L39_004C9F50 */

/* localdecomp:start func_L39_004CA000 */
typedef void (*Fn_004CA000)();
typedef struct DispatchAlertState {
    char p0[0x10C];
    s32 alert_pending;
    s8 alert_level;
    s8 alert_description;
} DispatchAlertState;
typedef struct DispatchAlertCtx {
    char p0[0x7C];
    Fn_004CA000 info_callback;
    Fn_004CA000 message_callback;
    s32 message_arg;
} DispatchAlertCtx;
typedef struct DispatchAlertSsl {
    char p0[0x10];
    s32 write_bio;
    char p14[4];
    s32 rwstate;
    char p1C[0x38];
    DispatchAlertState *ssl3;
    char p58[0x68];
    Fn_004CA000 info_callback;
    Fn_004CA000 message_callback;
    s32 message_arg;
    char pCC[0x10];
    DispatchAlertCtx *ctx;
    s32 flush;
} DispatchAlertSsl;
extern s64 bio_ctrl(s32, s32, s32, s32);
extern s32 bio_write_flag(s32);

/* ssl3_dispatch_alert: Send the pending alert on connection and notify the callbacks. Return the
 * write result. */
s32 ssl3_dispatch_alert(void *connection) {
    DispatchAlertSsl *ssl = connection;
    s32 ret;
    Fn_004CA000 fn;
    s32 arg = 0;

    ssl->ssl3->alert_pending = 0;
    ret = ssl3_write_record(connection, 0x15, (s32)&ssl->ssl3->alert_level, 2);
    if (ret <= 0) {
        ssl->ssl3->alert_pending = 1;
    } else {
        if (ssl->ssl3->alert_level == 2) {
            bio_ctrl(ssl->write_bio, 0xB, 0, 0);
        }
        if (ssl->flush != 0) {
            ssl->rwstate = 2;
            if ((s32)bio_ctrl(ssl->write_bio, 0xB, 0, 0) < 0) {
                if (bio_write_flag(ssl->write_bio) != 0) {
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
typedef struct DoWriteBuffer {
    s32 length;
    s32 data;
} DoWriteBuffer;

typedef struct DoWriteSsl {
    u8 pad0[0x3C];
    DoWriteBuffer *init_buf;
    s32 init_num;
    s32 init_off;
} DoWriteSsl;

/* ssl3_do_write: Send the pending handshake bytes as records of type on connection. Return 1
 * when complete, zero if partial or -1. */
s32 ssl3_do_write(void *connection, s32 type) {
    DoWriteSsl *ssl = connection;
    s32 written;

    written = ssl3_write_bytes(connection, type, ssl->init_buf->data + ssl->init_off, ssl->init_num);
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
