#include "common.h"

/* localdecomp:start func_L39_004D98F8 */
typedef struct DnasReceiveReplyView_004D98F8 {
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
} DnasReceiveReplyView_004D98F8;

extern DnasReceiveReplyView_004D98F8 D_L39_00453FB0;
extern s32 func_L39_004D8660(s32, s32 *);
extern s32 func_L39_004D5B40(void);
extern s32 func_L39_004D0C78(void);
extern void func_00126280(s32);
extern s32 func_001262B0(s32);
extern s32 func_L39_004D9650(s32, s32, s32, s32, s32 *);

/* wipe_004D98F8: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D98F8(void *buf) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < 0x8033; i++) {
        q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_receive_reply: Receive the HTTP and binary reply of type with request_flag, fill reply
 * and close the connection. Return total bytes or a negative status. */
s32 func_L39_004D98F8(s32 type, s32 reply, s32 request_flag) {
    s32 len;
    s32 error;
    s32 ret;
    s32 i;
    u8 *bytes;

    error = 0;
    ret = func_L39_004D8660(D_L39_00453FB0.http, &len);
    if (ret < 0) goto wipe;
    D_L39_00453FB0.http_size = ret;
    ret = -0x259;
    if (func_L39_004D5B40() > 0) goto wipe;
    bytes = (u8 *)D_L39_00453FB0.http;
    for (i = 0; i < 0x400; i++) {
        bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    func_00126280(D_L39_00453FB0.sema);
    ret = D_L39_00453FB0.send(D_L39_00453FB0.message, len);
    func_001262B0(D_L39_00453FB0.sema);
    if (ret < 0) goto wipe;
    if (ret != len) {
        ret = -0x6B;
        goto wipe;
    }
    D_L39_00453FB0.message_size = ret;
    ret = func_L39_004D9650(type, ret, reply, request_flag, &error);
    if (ret < 0) goto wipe;
    wipe_004D98F8(D_L39_00453FB0.message);
    func_00126280(D_L39_00453FB0.sema);
    ret = D_L39_00453FB0.reset();
    func_001262B0(D_L39_00453FB0.sema);
    if (ret < 0) return ret;
    if (func_L39_004D5B40() > 0) return -0x259;
    if (error != 0) return error;
    return D_L39_00453FB0.http_size + D_L39_00453FB0.message_size;
wipe:
    wipe_004D98F8(D_L39_00453FB0.message);
    func_00126280(D_L39_00453FB0.sema);
    D_L39_00453FB0.reset();
    func_001262B0(D_L39_00453FB0.sema);
    return ret;
}
/* localdecomp:end func_L39_004D98F8 */
