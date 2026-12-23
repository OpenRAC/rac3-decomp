#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004D98F8 */
typedef struct DnasSessionReceiveView {
    /* 0x00000 */ u8 pad0[0x1069C];
    /* 0x1069C */ s32 http;
    /* 0x106A0 */ s32 http_size;
    /* 0x106A4 */ u8 *message;
    /* 0x106A8 */ s32 message_size;
    /* 0x106AC */ u8 pad1[0x106D0 - 0x106AC];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad2[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*send)(u8 *, s32);
    /* 0x10720 */ s32 (*reset)(void);
} DnasSessionReceiveView;

extern DnasSessionReceiveView dnas_session;
extern s32 dnas_read_http_response(s32, s32 *);
extern s32 dnas_abort_pending(void);
extern s32 dnas_random(void);
extern void mp_signal_sema(s32);
extern s32 mp_poll_sema(s32);
extern s32 dnas_parse_reply(s32, s32, s32, s32, s32 *);

/* wipe_004D98F8: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D98F8(void *buf) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < 0x8033; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_receive_reply: Receive the HTTP and binary reply of type with request_flag, fill reply
 * and close the connection. Return total bytes or a negative status. */
s32 dnas_receive_reply(s32 type, s32 reply, s32 request_flag) {
    s32 len;
    s32 error;
    s32 ret;
    s32 i;
    u8 *bytes;

    error = 0;
    ret = dnas_read_http_response(dnas_session.http, &len);
    if (ret < 0) goto wipe;
    dnas_session.http_size = ret;
    ret = -0x259;
    if (dnas_abort_pending() > 0) goto wipe;
    bytes = (u8 *)dnas_session.http;
    for (i = 0; i < 0x400; i++) {
        bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    mp_signal_sema(dnas_session.sema);
    ret = dnas_session.send(dnas_session.message, len);
    mp_poll_sema(dnas_session.sema);
    if (ret < 0) goto wipe;
    if (ret != len) {
        ret = -0x6B;
        goto wipe;
    }
    dnas_session.message_size = ret;
    ret = dnas_parse_reply(type, ret, reply, request_flag, &error);
    if (ret < 0) goto wipe;
    wipe_004D98F8(dnas_session.message);
    mp_signal_sema(dnas_session.sema);
    ret = dnas_session.reset();
    mp_poll_sema(dnas_session.sema);
    if (ret < 0) return ret;
    if (dnas_abort_pending() > 0) return -0x259;
    if (error != 0) return error;
    return dnas_session.http_size + dnas_session.message_size;
wipe:
    wipe_004D98F8(dnas_session.message);
    mp_signal_sema(dnas_session.sema);
    dnas_session.reset();
    mp_poll_sema(dnas_session.sema);
    return ret;
}
/* localdecomp:end func_L39_004D98F8 */
