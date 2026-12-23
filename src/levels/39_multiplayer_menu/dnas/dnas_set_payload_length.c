#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/dnas/dnas_set_payload_length.h"

/* localdecomp:start func_L39_004D7740 */
u32 dnas_swap_u32(u32);

typedef struct DnasPayloadLengthHeader { char pad[0x24]; u32 length; } DnasPayloadLengthHeader;

/* dnas_set_payload_length: Store size in the header length field in network order. */
void dnas_set_payload_length(DnasPayloadLengthHeader *header, u32 size) {
    header->length = dnas_swap_u32(size);
}
/* localdecomp:end func_L39_004D7740 */

/* localdecomp:start func_L39_004D7770 */
typedef struct DnasBuildRequestSession {
    /* 0x00000 */ u8 pad0[0x1069C];
    /* 0x1069C */ s32 http;
    /* 0x106A0 */ s32 http_size;
    /* 0x106A4 */ s32 message;
    /* 0x106A8 */ s32 message_size;
} DnasBuildRequestSession;

extern DnasBuildRequestSession dnas_session;
extern s32 dnas_write_message_header(s32, s32, s32);
extern s32 dnas_write_initial_request(s32);
extern s32 dnas_write_challenge_reply(s32);
extern s32 dnas_write_tagged_request(s32, s32);
extern s32 func_L39_004D7700(s32, s32);
extern s32 func_L39_004D7720(s32, s32);
extern s32 dnas_format_http_request(s32, s32, s32);
extern s32 dnas_random(void);

/* wipe_004D7770: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D7770(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_build_request: Build the binary request for op, request and flag and its HTTP headers.
 * Return their combined size or a negative status. */
s32 dnas_build_request(s32 op, s32 request, s32 flag) {
    s32 header_size;
    s32 ret;
    s32 size;
    s32 cursor;
    s32 result;
    DnasBuildRequestSession *session;

    ret = 0;
    cursor = dnas_session.message;
    size = 0;
    header_size = dnas_write_message_header(op, flag, cursor);
    cursor += header_size;
    size += header_size;
    /* The binary header is common to all request types. */
    switch (op) {
    case 0:
        ret = dnas_write_initial_request(cursor);
        if (ret < 0) {
            result = ret;
            goto wipe;
        }
        cursor += ret;
        size += ret;
        break;
    case 1:
        ret = dnas_write_challenge_reply(cursor);
        if (ret < 0) {
            result = ret;
            goto wipe;
        }
        cursor += ret;
        size += ret;
        break;
    case 3:
        ret = dnas_write_tagged_request(cursor, request);
        if (ret < 0) {
            result = ret;
            goto wipe;
        }
        cursor += ret;
        size += ret;
        break;
    case 8:
        ret = func_L39_004D7700(cursor, request);
        if (ret < 0) {
            result = ret;
            goto wipe;
        }
        cursor += ret;
        size += ret;
        break;
    case 2:
        ret = func_L39_004D7720(cursor, request);
        if (ret < 0) {
            result = ret;
            goto wipe;
        }
        cursor += ret;
        size += ret;
        break;
    default:
        result = -0x6B;
        goto wipe;
    }
    session = &dnas_session;
    cursor = session->message;
    dnas_set_payload_length((DnasPayloadLengthHeader *)cursor, ret);
    session->message_size = header_size + ret;
    ret = dnas_format_http_request(op, size, session->http);
    if (ret < 0) {
        result = ret;
        goto wipe;
    }
    session->http_size = ret;
    result = ret + size;
wipe:
    wipe_004D7770(&header_size, sizeof(header_size));
    wipe_004D7770(&ret, sizeof(ret));
    wipe_004D7770(&size, sizeof(size));
    wipe_004D7770(&cursor, sizeof(cursor));
    return result;
}
/* localdecomp:end func_L39_004D7770 */

/* localdecomp:start func_L39_004D7B38 */
typedef struct DnasSendRequestSession {
    u8 pad0[0x1069C];
    u8 *http;       /* 1069C */
    s32 http_size;      /* 106A0 */
    u8 *message;      /* 106A4 */
    s32 message_size;      /* 106A8 */
    u8 *packet;       /* 106AC */
    s32 off;       /* 106B0 */
    u8 pad1[0x106D0 - 0x106B4];
    s32 io_gate;      /* 106D0 */
    u8 pad2[0x1070C - 0x106D4];
    s32 arg;       /* 1070C */
    u8 pad3[4];
    s32 (*connect)(void);   /* 10714 */
    s32 (*write)(u8 *, s32, s32);   /* 10718 */
    u8 pad4[4];
    s32 (*close)(void);   /* 10720 */
} DnasSendRequestSession;

extern DnasSendRequestSession dnas_session_004D7B38;
s32 dnas_build_request(s32 op, s32 arg1, s32 arg2);
extern s32 dnas_abort_pending(void);
extern s32 dnas_random(void);
extern void mp_signal_sema(s32);
extern s32 mp_poll_sema(s32);

/* dnas_send_request: Connect and send the HTTP and binary request for op with the given request
 * and flag. Return the transport result or a negative status. */
s32 dnas_send_request(s32 op, s32 request, s32 flag) {
    s32 ret;
    s32 k;
    u8 *header;
    u8 *packet;
    u8 *body;
    u8 *payload;

    ret = dnas_build_request(op, request, flag);
    if (ret < 0) {
        return ret;
    }
    if (dnas_abort_pending() > 0) {
        return -0x259;
    }
    mp_signal_sema(dnas_session_004D7B38.io_gate);
    ret = dnas_session_004D7B38.connect();
    mp_poll_sema(dnas_session_004D7B38.io_gate);
    if (ret >= 0) {
        packet = dnas_session_004D7B38.packet;
        header = dnas_session_004D7B38.http;
        for (k = 0; k < dnas_session_004D7B38.http_size; k++) {
            packet[k] = header[k];
        }
        dnas_session_004D7B38.off = dnas_session_004D7B38.http_size;
        payload = dnas_session_004D7B38.packet + dnas_session_004D7B38.off;
        body = dnas_session_004D7B38.message;
        for (k = 0; k < dnas_session_004D7B38.message_size; k++) {
            payload[k] = body[k];
        }
        dnas_session_004D7B38.off = dnas_session_004D7B38.off + dnas_session_004D7B38.message_size;
        {
            u8 *q = dnas_session_004D7B38.http;
            s32 n;
            for (n = 0; n < 0x400; n++) {
                q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
            }
        }
        {
            u8 *q = dnas_session_004D7B38.message;
            u32 n;
            for (n = 0; n < 0x8033; n++) {
                q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
            }
        }
        mp_signal_sema(dnas_session_004D7B38.io_gate);
        ret = dnas_session_004D7B38.write(dnas_session_004D7B38.packet, dnas_session_004D7B38.off, dnas_session_004D7B38.arg);
        mp_poll_sema(dnas_session_004D7B38.io_gate);
        if (ret >= 0) {
            if (ret != dnas_session_004D7B38.off) {
                ret = -0x6B;
            } else {
                {
                    u8 *q = dnas_session_004D7B38.packet;
                    u32 n;
                    for (n = 0; n < 0x8433; n++) {
                        q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
                    }
                }
                return ret;
            }
        }
    }
    {
        u8 *q = dnas_session_004D7B38.http;
        s32 n;
        for (n = 0; n < 0x400; n++) {
            q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = dnas_session_004D7B38.message;
        u32 n;
        for (n = 0; n < 0x8033; n++) {
            q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = dnas_session_004D7B38.packet;
        u32 n;
        for (n = 0; n < 0x8433; n++) {
            q[n] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    mp_signal_sema(dnas_session_004D7B38.io_gate);
    dnas_session_004D7B38.close();
    mp_poll_sema(dnas_session_004D7B38.io_gate);
    return ret;
}
/* localdecomp:end func_L39_004D7B38 */

/* localdecomp:start func_L39_004D8110 */
/* dnas_header_compare: Compare length header bytes in order. Return -1, zero or 1. */
s32 dnas_header_compare(u8 *left, u8 *right, u32 length) {
    u32 i;

    for (i = 0; i < length; i++) {
        if (left[i] < right[i]) {
            return -1;
        }
        if (right[i] < left[i]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004D8110 */

/* localdecomp:start func_L39_004D8168 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern void mp_signal_sema(s32);
extern s32 mp_poll_sema(s32);

typedef struct DnasHttpMatchSession {
    /* 0x00000 */ u8 pad0[0x106D0];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad1[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*recv)(char *, s32);
} DnasHttpMatchSession;

extern DnasHttpMatchSession dnas_session_004D8168;

/* overwrites a local with random bytes before returning (as wipe_004D7770 does) */
/* wipe_004D8168: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D8168(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_match_http_text: Read into buf while matching text, optionally reusing the first byte.
 * Update count and return the matched length or a negative status. */
s32 dnas_match_http_text(u8 *buf, char *text, s32 have_first, s32 *count) {
    s32 ret = 0;
    char *cursor;
    s32 received;
    s32 len;

    DNAS_BEGIN(func_L39_004D8168, 0, func_L39_004BD350);
    cursor = (char *)buf;
    len = 1;
    if (have_first) {
        if (*cursor != *text) {
            ret = cursor - (char *)buf;
            goto out;
        }
        text += len;
        cursor += len;
    }
    do {
        if (*count + 1 > 0x400) {
            ret = -0x6A;
            goto out;
        }
        mp_signal_sema(dnas_session_004D8168.sema);
        received = dnas_session_004D8168.recv(cursor, len);
        mp_poll_sema(dnas_session_004D8168.sema);
        ret = received;
        if (received < 0) goto out;
        if (received != len) {
            ret = -0x6B;
            goto out;
        }
        *count += received;
        if (*cursor != *text) {
            ret = cursor - (char *)buf;
            goto out;
        }
        text += received;
        cursor += received;
    } while (*text != 0);
    ret = cursor - (char *)buf;
out:
    wipe_004D8168(&cursor, sizeof(cursor));
    DNAS_END(func_L39_004D8168, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004D8168 */

/* localdecomp:start func_L39_004D83E0 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern void mp_signal_sema(s32);
extern s32 mp_poll_sema(s32);

typedef struct DnasHttpFieldSession {
    /* 0x00000 */ u8 pad0[0x106D0];
    /* 0x106D0 */ s32 sema;
    /* 0x106D4 */ u8 pad1[0x1071C - 0x106D4];
    /* 0x1071C */ s32 (*recv)(s8 *, s32);
} DnasHttpFieldSession;

extern DnasHttpFieldSession dnas_session_004D83E0;

/* overwrites a local with random bytes before returning (as wipe_004D7770 does) */
/* wipe_004D83E0: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D83E0(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_http_field: Read into buf through a delimiter in delim, updating the header byte
 * count. Return the cursor or an error. */
u8 *dnas_read_http_field(u8 *buf, void *delim, s32 *count) {
    s32 ret;
    s8 *cursor;
    s32 received;
    s32 i;

    DNAS_BEGIN(func_L39_004D83E0, 0, func_L39_004BD350);
    cursor = (s8 *)buf;
    for (;;) {
        if (*count + 1 > 0x400) {
            ret = -0x6A;
            goto out;
        }
        mp_signal_sema(dnas_session_004D83E0.sema);
        received = dnas_session_004D83E0.recv(cursor, 1);
        mp_poll_sema(dnas_session_004D83E0.sema);
        ret = received;
        if (received < 0) goto out;
        (*count)++;
        for (i = 0; ((s8 *)delim)[i] != 0 && *cursor != ((s8 *)delim)[i]; i++) {
        }
        if (((s8 *)delim)[i] == 0) {
            ret = (s32)cursor;
            goto out;
        }
        cursor++;
    }
out:
    wipe_004D83E0(&cursor, sizeof(cursor));
    DNAS_END(func_L39_004D83E0, 0, func_L39_004BD350);
    return (u8 *)ret;
}
/* localdecomp:end func_L39_004D83E0 */

/* localdecomp:start func_L39_004D8660 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern void mp_strncpy(void *, void *, s32);
extern s32 mp_strlen(void *);
extern void mp_strncat(void *, void *, s32);
extern long mp_strtol(void *, void *, s32);
extern s32 dnas_match_http_text(u8 *, char *, s32, s32 *);
extern u8 *dnas_read_http_field(u8 *, void *, s32 *);
extern s32 dnas_random(void);
extern u8 dnas_content_length_chars[];

/* wipe_004D8660: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D8660(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_read_http_response: Read the HTTP success line and headers into header. Set body_size
 * from Content-Length. Return header length or a negative status. */
s32 dnas_read_http_response(u8 *header, s32 *body_size) {
    char expected[0x100];
    s32 count = 0;
    char *cursor;
    char *part;
    u8 *end;
    s32 len;
    s32 n;
    s32 flag;

    DNAS_BEGIN(func_L39_004D8660, 0, func_L39_004BD350);
    mp_strncpy(expected, DNAS_STRING("HTTP/1.0 200 OK\r\n"), 0x100);
    len = mp_strlen(expected);
    DNAS_END(func_L39_004D8660, 0, func_L39_004BD350);
    n = dnas_match_http_text(header, expected, 0, &count);
    if (n < 0) {
        return n;
    }
    if (n == 0) {
        return -0x6A;
    }
    if (n < len) {
        return -0x6A;
    }
    end = header + n;

    DNAS_BEGIN(func_L39_004D8660, 1, func_L39_004BD350);
    mp_strncpy(expected, DNAS_STRING("Content-Length: "), 0x100);
    cursor = expected;
    len = mp_strlen(expected);
    DNAS_END(func_L39_004D8660, 1, func_L39_004BD350);
    flag = 0;
    for (;;) {
        n = dnas_match_http_text(end, cursor, flag, &count);
        if (n < 0) {
            return n;
        }
        if (n == len) {
            end += n;
            break;
        }
        flag = 1;
        if (n == 0) {
            flag = 0;
            end++;
        } else {
            end += n;
        }
    }
    cursor = (char *)dnas_read_http_field(end, dnas_content_length_chars, &count);
    n = mp_strtol(end, 0, 10);
    *body_size = n;
    if (n > 0x8033) {
        return -0x6A;
    }
    end = (u8 *)cursor;

    DNAS_BEGIN(func_L39_004D8660, 2, func_L39_004BD350);
    part = DNAS_STRING("\r\n");
    mp_strncpy(expected, part, 0x100);
    mp_strncat(expected, part, mp_strlen(part));
    cursor = expected;
    len = mp_strlen(expected);
    DNAS_END(func_L39_004D8660, 2, func_L39_004BD350);
    flag = 1;
    for (;;) {
        n = dnas_match_http_text(end, cursor, flag, &count);
        if (n < 0) {
            return n;
        }
        if (n == len) {
            end += n;
            break;
        }
        flag = 1;
        if (n == 0) {
            flag = 0;
            end++;
        } else {
            end += n;
        }
    }
    wipe_004D8660(expected, sizeof(expected));
    wipe_004D8660(cursor, sizeof(cursor));
    return end - header;
}
/* localdecomp:end func_L39_004D8660 */

/* localdecomp:start func_L39_004D8BC0 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern u8 dnas_header_pair[];

/* dnas_check_header_pair: Compare the first two header bytes with the session pair. Return zero
 * for a match or -1. */
s32 dnas_check_header_pair(s32 header) {
    s32 ret;

    DNAS_BEGIN(func_L39_004D8BC0, 0, func_L39_004BD350);
    ret = dnas_header_compare((u8 *)header, dnas_header_pair, 2) ? -1 : 0;
    DNAS_END(func_L39_004D8BC0, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004D8BC0 */

/* localdecomp:start func_L39_004D8CB0 */
#include "dnas.h"

typedef struct {
    u16 lo : 7;
    u16 flag : 1;
    u16 type : 4;
    u16 hi : 4;
} DnasMessageTypeBits;

extern void dnas_block_driver(s32, s32, s32, u32);

/* dnas_check_message_type: Compare the reply header with expected and flag. Return 1 for a
 * match, zero for an error reply or -1. */
s32 dnas_check_message_type(s32 expected, s32 flag, s32 header) {
    DnasMessageTypeBits *fields = (DnasMessageTypeBits *)(header + 2);
    u8 wanted[2];
    s32 ret;

    DNAS_BEGIN(func_L39_004D8CB0, 0, func_L39_004BD350);
    ret = 0;
    if (fields->type != 4) {
        ret = -1;
        if ((flag & ~1) == 0) {
            wanted[0] = 0;
            wanted[1] = 0;
            ((DnasMessageTypeBits *)wanted)->type = expected;
            ((DnasMessageTypeBits *)wanted)->flag = flag;
            if (dnas_header_compare((u8 *)fields, wanted, 2) == 0) {
                ret = 1;
            }
        }
    }
    DNAS_END(func_L39_004D8CB0, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004D8CB0 */

/* localdecomp:start func_L39_004D8E10 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern u8 dnas_header_token[];

/* dnas_check_token: Compare the header token with the saved session token. Return zero for a
 * match or -1. */
s32 dnas_check_token(s32 header) {
    u8 *token = (u8 *)header + 4;
    s32 ret;

    DNAS_BEGIN(func_L39_004D8E10, 0, func_L39_004BD350);
    ret = dnas_header_compare(token, dnas_header_token, 0x20) ? -1 : 0;
    DNAS_END(func_L39_004D8E10, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004D8E10 */

/* localdecomp:start func_L39_004D8F00 */
extern s32 dnas_check_header_pair(s32);
extern s32 dnas_check_message_type(s32, s32, s32);
extern void dnas_save_token(s32);
extern s32 dnas_check_token(s32);

/* dnas_read_message_header: Validate type, flag and token in header. Set size and mark error
 * replies through is_error. Return 40 or -106. */
s32 dnas_read_message_header(s32 type, s32 flag, s32 *size, s32 header, s32 *is_error) {
    s32 match;
    if (dnas_check_header_pair(header) < 0) return -0x6A;
    match = dnas_check_message_type(type, flag, header);
    if (match < 0) return -0x6A;
    if (match == 0) *is_error = 1;
    if (type == 5) {
        dnas_save_token(header + 4);
    } else if (dnas_check_token(header) < 0) {
        return -0x6A;
    }
    *size = dnas_swap_u32(*(u32 *)(header + 0x24));
    return 0x28;
}
/* localdecomp:end func_L39_004D8F00 */

/* localdecomp:start func_L39_004D8FD0 */
extern s32 dnas_request_flags[];
s32 dnas_optional_mode(void);
s32 dnas_save_challenge_flag(u8 *);
s32 dnas_save_challenge(u8 *);
/* dnas_read_challenge: Store the optional flag and challenge from data. Return the count if it
 * matches length or a negative error. */
s32 dnas_read_challenge(u8 *data, s32 length) {
    s32 ret = dnas_optional_mode();
    u8 *cursor = data;
    s32 consumed;
    if (ret < 0) return ret;
    if (ret != 0 && !(dnas_request_flags[0] & 1)) cursor = data + dnas_save_challenge_flag(data);
    cursor += dnas_save_challenge(cursor);
    consumed = cursor - data;
    if (length != consumed) return -0x6A;
    return consumed;
}
/* localdecomp:end func_L39_004D8FD0 */

/* localdecomp:start func_L39_004D9058 */
extern u8 dnas_session_004D9058[];
extern s32 dnas_save_result_code(u8 *);
extern s32 dnas_save_result_detail(u8 *);
extern s32 dnas_optional_mode(void);
extern s32 dnas_reply_tag_size(u8 *);
extern s32 dnas_reply_size(u8 *, u8 *);

/* dnas_read_auth_result: Read the result and fixed trailer from buf and clear retry state.
 * Return expected bytes consumed or a negative error. */
s32 dnas_read_auth_result(u8 *buf, s32 expected) {
    u8 *cursor;
    u8 *tail;
    s32 total;
    s32 result;
    u8 *session;
    s32 flags;

    cursor = buf;
    cursor += dnas_save_result_code(buf);
    cursor += dnas_save_result_detail(cursor);
    tail = cursor;
    cursor += 0x80;
    total = cursor - buf;
    if (expected != total) {
        return -0x6A;
    }
    session = dnas_session_004D9058;
    if (*(s32 *)(session + 0x10738) >= 0) {
        result = dnas_optional_mode();
        if (result < 0) {
            return result;
        }
        if (result != 0) {
            result = dnas_reply_tag_size(session + 0x10534);
            if (result < 0) {
                return result;
            }
        } else {
            cursor = session + 0x10534;
            result = dnas_reply_size(tail, cursor);
            if (result < 0) {
                return result;
            }
        }
    }
    {
        u8 *b2 = dnas_session_004D9058;
        flags = *(s32 *)(b2 + 0x106B8);
        if (flags & 1) {
            *(s32 *)(b2 + 0x106B8) = flags & ~1;
        }
    }
    return total;
}
/* localdecomp:end func_L39_004D9058 */

/* localdecomp:start func_L39_004D9168 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);

typedef struct DnasTaggedReplySession {
    /* 0x00000 */ u8 pad0[0x10699];
    /* 0x10699 */ u8 status;
} DnasTaggedReplySession;

extern DnasTaggedReplySession dnas_session_004D9168;
s32 dnas_save_tagged_status(u8 *);
s32 dnas_read_tag(u8 *, s32);
s32 dnas_read_tagged_length(u8 *, s32);
s32 dnas_read_tagged_payload(u8 *, s32);

/* dnas_read_tagged_reply: Read status, tag and payload from data into reply, or set error.
 * Return length consumed or a negative status. */
s32 dnas_read_tagged_reply(u8 *data, s32 length, s32 reply, s32 *error) {
    DnasTaggedReplySession *session;
    u8 *cursor = data + dnas_save_tagged_status(data);
    s32 n;
    s32 result;

    session = &dnas_session_004D9168;
    if (session->status) {
        DNAS_BEGIN(func_L39_004D9168, 0, func_L39_004BD350);
        switch (session->status) {
        case 1:
            *error = -0xC9;
            break;
        case 2:
            *error = -0xCA;
            break;
        case 3:
            *error = -0xCB;
            break;
        case 4:
            *error = -0xCC;
            break;
        }
        DNAS_END(func_L39_004D9168, 0, func_L39_004BD350);
    } else {
        cursor += dnas_read_tag(cursor, reply);
        result = dnas_read_tagged_length(cursor, reply);
        if (result < 0) return result;
        cursor += result;
        cursor += dnas_read_tagged_payload(cursor, reply);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
/* localdecomp:end func_L39_004D9168 */

/* localdecomp:start func_L39_004D9330 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);

typedef struct DnasPayloadReplySession {
    /* 0x00000 */ u8 pad0[0x1069A];
    /* 0x1069A */ u8 status;
} DnasPayloadReplySession;

typedef struct DnasPayloadReply {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 kind;
} DnasPayloadReply;

extern DnasPayloadReplySession dnas_session_004D9330;
s32 dnas_save_payload_status(u8 *);
s32 dnas_read_payload_length(u8 *, DnasPayloadReply *);
s32 dnas_read_payload(u8 *, DnasPayloadReply *);

/* dnas_read_payload_reply: Read a typed payload from data into reply or translate its status
 * into error. Return length consumed or a negative status. */
s32 dnas_read_payload_reply(u8 *data, s32 length, DnasPayloadReply *reply, s32 *error) {
    DnasPayloadReplySession *session;
    u8 *cursor = data + dnas_save_payload_status(data);
    s32 n;
    s32 result;

    session = &dnas_session_004D9330;
    if (session->status >= 2) {
        DNAS_BEGIN(func_L39_004D9330, 0, func_L39_004BD350);
        switch (session->status) {
        case 2:
            *error = -0x2BD;
            break;
        case 3:
            *error = -0x2BE;
            break;
        case 4:
            *error = -0x2BF;
            break;
        }
        DNAS_END(func_L39_004D9330, 0, func_L39_004BD350);
    } else {
        switch (session->status) {
        case 0:
            reply->kind = 1;
            break;
        case 1:
            reply->kind = 2;
            break;
        }
        result = dnas_read_payload_length(cursor, reply);
        if (result < 0) return result;
        cursor += result;
        cursor += dnas_read_payload(cursor, reply);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
/* localdecomp:end func_L39_004D9330 */

/* localdecomp:start func_L39_004D9508 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern u8 dnas_ack_byte;
s32 dnas_save_ack(u8 *);

/* dnas_read_ack: Read the acknowledgement from data and check length. Return one byte or -106. */
s32 dnas_read_ack(u8 *data, s32 length) {
    u8 *cursor = data + dnas_save_ack(data);
    s32 n;

    if (dnas_ack_byte) {
        DNAS_BEGIN(func_L39_004D9508, 0, func_L39_004BD350);
        DNAS_END(func_L39_004D9508, 0, func_L39_004BD350);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
/* localdecomp:end func_L39_004D9508 */
