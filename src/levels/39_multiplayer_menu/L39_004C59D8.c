#include "common.h"

/* localdecomp:start func_L39_004C59D8 */
typedef struct Ssl2WriteView_004C59D8 {
    u8 pad0[0x10];
    s32 written;
} Ssl2WriteView_004C59D8;

typedef struct Ssl2WriteView2_004C59D8 Ssl2WriteView2_004C59D8;
typedef void (*Cb_004C59D8)(Ssl2WriteView2_004C59D8 *, s32, s32);

typedef struct SDC_004C59D8 {
    u8 pad0[0x88];
    Cb_004C59D8 io_callback;
    s32 io_arg;
} SDC_004C59D8;

struct Ssl2WriteView2_004C59D8 {
    u8 pad0[0x18];
    s32 rwstate;
    s32 in_handshake;
    s32 (*handshake)(Ssl2WriteView2_004C59D8 *);
    u8 pad24[0x50 - 0x24];
    Ssl2WriteView_004C59D8 *ssl2;
    u8 pad54[0xCC - 0x54];
    Cb_004C59D8 io_callback;
    s32 io_arg;
    s32 error_pending;
    u8 padD8[0xDC - 0xD8];
    SDC_004C59D8 *ctx;
};

extern s32 func_L39_004C4EE0(Ssl2WriteView2_004C59D8 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004C6120(Ssl2WriteView2_004C59D8 *);
extern s32 *func_11A6E0(void);
extern s32 func_L39_004C5C88(Ssl2WriteView2_004C59D8 *, s32, s32);

/* ssl2_write: Write len bytes from buf through ssl after completing pending handshake and error
 * output. Return the byte count or I/O status. */
s32 func_L39_004C59D8(Ssl2WriteView2_004C59D8 *ssl, s32 buf, s32 len)
{
    Cb_004C59D8 cb = 0;
    s32 cbarg = 0;
    s32 done;
    s32 written;

    if ((func_L39_004C4EE0(ssl) & 0x3000) && ssl->in_handshake == 0) {
        if (ssl->handshake == 0) {
            func_L39_004BC6C8(0x14, 0x7F, 0x44D, 0, 0);
            return -1;
        }
        written = ssl->handshake(ssl);
        if (written < 0) {
            return written;
        }
        if (written == 0) {
            func_L39_004BC6C8(0x14, 0x7F, 0xE5, 0, 0);
            return -1;
        }
    }
    if (ssl->error_pending != 0) {
        func_L39_004C6120(ssl);
        if (ssl->error_pending != 0) {
            return -1;
        }
    }
    *func_11A6E0() = 0;
    ssl->rwstate = 1;
    if (len <= 0) {
        return len;
    }
    done = ssl->ssl2->written;
    ssl->ssl2->written = 0;
    len -= done;
    for (;;) {
        written = func_L39_004C5C88(ssl, buf + done, len);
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
            ssl->ssl2->written = done;
            return written;
        }
        if (written == len) {
            return done + written;
        }
        len -= written;
        done += written;
    }
}
/* localdecomp:end func_L39_004C59D8 */

/* localdecomp:start func_L39_004C5B80 */
typedef struct Ssl2WritePendingView_004C5B80 {
    u8 pad0[0x14];
    s32 pending_len;
    s32 pending_buf;
    s32 offset;
    s32 remaining;
    s32 result;
    u8 pad28[0x10];
    s32 write_buffer;
} Ssl2WritePendingView_004C5B80;

typedef struct Ssl2WritePendingView2_004C5B80 {
    u8 pad0[0x10];
    s32 write_bio;
    u8 pad14[4];
    s32 rwstate;
    u8 pad1C[0x34];
    Ssl2WritePendingView_004C5B80 *ssl2;
} Ssl2WritePendingView2_004C5B80;

extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 *func_0011A6E0(void);
extern s32 func_L39_004DACB0(s32, s32, s32);

/* ssl2_write_pending: Flush pending SSLv2 bytes on ssl. Check buf and length against the
 * previous call. Return its saved count or an I/O error. */
s32 func_L39_004C5B80(Ssl2WritePendingView2_004C5B80 *ssl, s32 buf, s32 length) {
    s32 written;
    if (length < ssl->ssl2->pending_len || ssl->ssl2->pending_buf != buf) {
        func_L39_004BC6C8(0x14, 0xD5, 0x7F, 0, 0);
        return -1;
    }
    for (;;) {
        *func_0011A6E0() = 0;
        if (ssl->write_bio != 0) {
            ssl->rwstate = 2;
            written = func_L39_004DACB0(ssl->write_bio, ssl->ssl2->write_buffer + ssl->ssl2->offset, ssl->ssl2->remaining);
        } else {
            func_L39_004BC6C8(0x14, 0xD5, 0x104, 0, 0);
            written = -1;
        }
        if (written == ssl->ssl2->remaining) {
            ssl->ssl2->remaining = 0;
            ssl->rwstate = 1;
            return ssl->ssl2->result;
        }
        if (written <= 0) {
            return written;
        }
        ssl->ssl2->offset += written;
        ssl->ssl2->remaining -= written;
    }
}
/* localdecomp:end func_L39_004C5B80 */

/* localdecomp:start func_L39_004C5C88 */
typedef struct DoSslWriteView_004C5C88 {
    /* 0x00 */ s32 three_byte_header;
    /* 0x04 */ s32 clear_text;
    /* 0x08 */ s32 escape;
    /* 0x0C */ u8 pad0C[0x8];
    /* 0x14 */ u32 wpend_tot;
    /* 0x18 */ const u8 *wpend_buf;
    /* 0x1C */ s32 wpend_off;
    /* 0x20 */ s32 wpend_len;
    /* 0x24 */ s32 wpend_ret;
    /* 0x28 */ u8 pad28[0xC];
    /* 0x34 */ u8 *wbuf;
    /* 0x38 */ u8 *write_ptr;
    /* 0x3C */ u8 pad3C[0x4];
    /* 0x40 */ u32 padding;
    /* 0x44 */ u8 pad44[0x8];
    /* 0x4C */ u32 wlength;
    /* 0x50 */ u32 wact_data_length;
    /* 0x54 */ u8 pad54[0x4];
    /* 0x58 */ u8 *wact_data;
    /* 0x5C */ u8 *mac_data;
    /* 0x60 */ u8 pad60[0x80];
    /* 0xE0 */ unsigned long write_sequence;
} DoSslWriteView_004C5C88;

typedef struct SSL_004C5C88 {
    /* 0x00 */ u8 pad0[0x50];
    /* 0x50 */ DoSslWriteView_004C5C88 *s2;
    /* 0x54 */ u8 pad54[0x1C];
    /* 0x70 */ void *enc_ctx;
    /* 0x74 */ u32 mac_size;
    /* 0x78 */ u8 pad78[0x98];
    /* 0x110 */ u32 max_record;
} SSL_004C5C88;

extern void *func_11D380(void *, const void *, u32);
extern u32 func_L39_004DE908(void *);
extern void func_L39_004EADC0(SSL_004C5C88 *, u8 *, s32);
extern void func_L39_004EAD18(SSL_004C5C88 *, s32);

/* OpenSSL's do_ssl_write (s2_pkt.c) */
/* do_ssl_write: Frame and protect the next SSLv2 record from input and length on connection.
 * Return bytes accepted or an I/O error. */
s32 func_L39_004C5C88(Ssl2WriteView2_004C59D8 *connection, s32 input, s32 length) {
    SSL_004C5C88 *ssl = (SSL_004C5C88 *)connection;
    const u8 *buf = (const u8 *)input;
    u32 len = length;
    u32 j, k, olen, p, mac_size, bs, hdr;
    u8 *pp;

    olen = len;
    if (ssl->s2->wpend_len != 0) {
        return func_L39_004C5B80((Ssl2WritePendingView2_004C5B80 *)ssl, (s32)buf, len);
    }
    if (ssl->s2->clear_text) {
        mac_size = 0;
    } else {
        mac_size = ssl->mac_size;
    }
    if (ssl->s2->clear_text) {
        if (len > ssl->max_record - 2) {
            len = ssl->max_record - 2;
        }
        p = 0;
        ssl->s2->three_byte_header = 0;
    } else {
        bs = func_L39_004DE908(ssl->enc_ctx);
        j = len + mac_size;
        if (j > ssl->max_record - 3 && !ssl->s2->escape) {
            if (j > ssl->max_record - 2) {
                j = ssl->max_record - 2;
            }
            k = j - (j % bs);
            len = k - mac_size;
            ssl->s2->three_byte_header = 0;
            p = 0;
        } else if (bs <= 1 && !ssl->s2->escape) {
            ssl->s2->three_byte_header = 0;
            p = 0;
        } else {
            p = j % bs;
            p = (p == 0) ? 0 : (bs - p);
            if (ssl->s2->escape) {
                ssl->s2->three_byte_header = 1;
                if (j > ssl->max_record - 3) {
                    j = ssl->max_record - 3;
                }
            } else {
                ssl->s2->three_byte_header = (p == 0) ? 0 : 1;
            }
        }
    }
    hdr = (ssl->s2->three_byte_header == 1) ? 3 : 2;
    ssl->s2->wlength = len;
    ssl->s2->padding = p;
    ssl->s2->mac_data = &ssl->s2->wbuf[hdr];
    ssl->s2->wact_data = &ssl->s2->wbuf[hdr + mac_size];
    func_11D380(ssl->s2->wact_data, buf, len);
    if (!ssl->s2->clear_text) {
        ssl->s2->wact_data_length = len + p;
        func_L39_004EADC0(ssl, ssl->s2->mac_data, 1);
        ssl->s2->wlength += p + mac_size;
        func_L39_004EAD18(ssl, 1);
    }
    ssl->s2->wpend_len = ssl->s2->wlength;
    if (ssl->s2->three_byte_header) {
        pp = ssl->s2->mac_data;
        pp -= 3;
        pp[0] = (ssl->s2->wlength >> 8) & 0x3F;
        if (ssl->s2->escape) {
            pp[0] |= 0x40;
        }
        pp[1] = ssl->s2->wlength & 0xFF;
        pp[2] = ssl->s2->padding;
        ssl->s2->wpend_len += 3;
    } else {
        pp = ssl->s2->mac_data;
        pp -= 2;
        pp[0] = ((ssl->s2->wlength >> 8) & 0x7F) | 0x80;
        pp[1] = ssl->s2->wlength & 0xFF;
        ssl->s2->wpend_len += 2;
    }
    ssl->s2->write_ptr = pp;
    ssl->s2->write_sequence = (ssl->s2->write_sequence + 1) & 0xFFFFFFFF;
    ssl->s2->wpend_tot = olen;
    ssl->s2->wpend_buf = buf;
    ssl->s2->wpend_ret = len;
    ssl->s2->wpend_off = 0;
    return func_L39_004C5B80((Ssl2WritePendingView2_004C5B80 *)ssl, (s32)buf, olen);
}
/* localdecomp:end func_L39_004C5C88 */
