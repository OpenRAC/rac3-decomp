#include "common.h"

/* localdecomp:start func_L39_004EAED8 */
/* log: v1 ssl3_send_finished shape */
typedef struct {
    u8 _p0[0x14];
    s32 (*final_finish_mac)(void *, s32, s32, s32, s32, u8 *);
} ENC_004EAED8;

typedef struct {
    u8 _p0[0x54];
    ENC_004EAED8 *ssl3_enc;
} METH_004EAED8;

typedef struct {
    u8 _p0[0xF8];
    s32 finish_dgst1;
    s32 finish_dgst2;
} Ssl3SendFinishedView_004EAED8;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004EAED8;

typedef struct {
    u8 _p0[8];
    METH_004EAED8 *method;
    u8 _pC[0x30 - 0xC];
    s32 state;
    u8 _p34[0x3C - 0x34];
    BUF_004EAED8 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _p48[0x54 - 0x48];
    Ssl3SendFinishedView_004EAED8 *s3;
} SSL_004EAED8;

extern s32 func_L39_004CA180(void *, s32);

/* ssl3_send_finished: Build the Finished message in build_state from the transcript and sender
 * of sender_len bytes. Resume in write_state and return the handshake write result. */
s32 func_L39_004EAED8(SSL_004EAED8 *ssl, s32 build_state, s32 write_state, s32 sender, s32 sender_len) {
    u8 *payload, *header;
    s32 digest_len;
    unsigned long length;

    if (ssl->state == build_state) {
        header = ssl->init_buf->data;
        payload = &header[4];

        digest_len = ssl->method->ssl3_enc->final_finish_mac(ssl, ssl->s3->finish_dgst1, ssl->s3->finish_dgst2, sender, sender_len, payload);
        if (digest_len == 0) {
            return -1;
        }
        length = digest_len;
        /* Handshake type 0x14 is Finished. Its payload length uses three bytes. */
        *(header++) = 0x14;
        header[0] = (u8)((length >> 16) & 0xff);
        header[1] = (u8)((length >> 8) & 0xff);
        header[2] = (u8)(length & 0xff);
        ssl->init_num = (s32)length + 4;
        ssl->init_off = 0;
        ssl->state = write_state;
    }
    return func_L39_004CA180(ssl, 0x16);
}
/* localdecomp:end func_L39_004EAED8 */

/* localdecomp:start func_L39_004EAFA8 */
/* log: v1 ssl3_get_finished shape */
typedef struct {
    u8 _p0[0x18];
    s32 finish_mac_length;
} ENC_004EAFA8;

typedef struct {
    u8 _p0[0x54];
    ENC_004EAFA8 *ssl3_enc;
} METH_004EAFA8;

typedef struct {
    u8 _p0[0x100];
    s32 change_cipher_spec;
    u8 _p104[0x128 - 0x104];
    u8 finish_md[1];
} Ssl3GetFinishedView_004EAFA8;

typedef struct {
    s32 length;
    u8 *data;
} BUF_004EAFA8;

typedef struct {
    u8 _p0[8];
    METH_004EAFA8 *method;
    u8 _pC[0x3C - 0xC];
    BUF_004EAFA8 *init_buf;
    u8 _p40[0x54 - 0x40];
    Ssl3GetFinishedView_004EAFA8 *s3;
} SSL_004EAFA8;

extern long func_L39_004EB540(void *, s32, s32, s32, long, s32 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_0011D2EC(void *, void *, s32);
extern void func_L39_004C9F50(void *, s32, s32);

/* ssl3_get_finished: Read Finished across the header and body states. Require ChangeCipherSpec
 * and the expected digest. Return 1 on success, a read status or -1 with an alert. */
s32 func_L39_004EAFA8(SSL_004EAFA8 *ssl, s32 header_state, s32 body_state) {
    s32 alert, expected_len, complete;
    long length;
    u8 *payload;

    length = func_L39_004EB540(ssl, header_state, body_state, 0x14, 0x40, &complete);
    if (!complete) {
        return (s32)length;
    }

    /* Finished must follow the peer's switch to the negotiated cipher. */
    if (!ssl->s3->change_cipher_spec) {
        alert = 10;
        func_L39_004BC6C8(20, 140, 154, 0, 0);
        goto f_err;
    }
    ssl->s3->change_cipher_spec = 0;

    payload = ssl->init_buf->data;
    expected_len = ssl->method->ssl3_enc->finish_mac_length;

    if (expected_len != length) {
        alert = 50;
        func_L39_004BC6C8(20, 140, 111, 0, 0);
        goto f_err;
    }

    if (func_0011D2EC(payload, ssl->s3->finish_md, expected_len) != 0) {
        alert = 51;
        func_L39_004BC6C8(20, 140, 149, 0, 0);
        goto f_err;
    }

    return 1;
f_err:
    func_L39_004C9F50(ssl, 2, alert);
    return -1;
}
/* localdecomp:end func_L39_004EAFA8 */
