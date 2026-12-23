#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004D6488 */
#include "dnas.h"

typedef struct DnasSessionPathView {
    /* 0x00000 */ u8 pad0[0x10688];
    /* 0x10688 */ u64 f10688;
    /* 0x10690 */ u8 pad10690[0xA8];
    /* 0x10738 */ s32 f10738;
} DnasSessionPathView;

extern DnasSessionPathView dnas_session;
extern char dnas_debug_error_suffix_format[];
extern void dnas_block_driver(s32, s32, s32, u32);
extern s32 dnas_mode_is(s32);
extern s32 dnas_random(void);
extern char *mp_strcpy(char *, char *);
extern s32 mp_strlen(char *);
extern s32 debug_snprintf(char *, s32, char *, s32);

/* wipe_004D6488: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D6488(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
}

/* dnas_format_path: Select the gateway path for mode or a configured test response. Write it to
 * buf and return the character count. */
s32 dnas_format_path(s32 mode, char *buf) {
    char *path;
    s32 err = 0;

    DNAS_BEGIN(func_L39_004D6488, 0, func_L39_004BD350);
    /* The test error selects a debug path. The flags at 0x10688 identify the request family. */
    switch (dnas_session.f10738) {
    case -101:
        path = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -102:
        path = DNAS_STRING("debug_fermat/ng/before_dnas_service");
        break;
    case -103:
        path = DNAS_STRING("debug_fermat/ng/after_dnas_service");
        break;
    case -104:
        path = DNAS_STRING("debug_fermat/ng/dnas_service_finished");
        break;
    case -105:
        path = DNAS_STRING("debug_fermat/ng/timeout");
        break;
    case -108:
        path = DNAS_STRING("debug_fermat/ng/external_error");
        break;
    case -109:
        path = DNAS_STRING("debug_fermat/ng/different_hdd");
        break;
    case -110:
        path = DNAS_STRING("debug_fermat/ng/all_ok");
        break;
    case -106:
    case -107:
        path = DNAS_STRING("debug_fermat/ng/busy");
        break;
    case -201:
    case -202:
    case -203:
    case -204:
        if ((dnas_session.f10688 & 0x3F00) != 0x2200) {
            goto connect;
        }
        switch (dnas_session.f10738) {
        case -201:
            path = DNAS_STRING("debug_fermat/down_result/not_exist");
            goto print;
        case -202:
            path = DNAS_STRING("debug_fermat/down_result/before_service");
            goto print;
        case -203:
            path = DNAS_STRING("debug_fermat/down_result/service_finished");
            goto print;
        case -204:
            path = DNAS_STRING("debug_fermat/down_result/not_modified");
            goto print;
        }
    case -701:
    case -702:
    case -703:
        if ((dnas_session.f10688 & 0x3800) != 0x800) {
            goto connect;
        }
        switch (dnas_session.f10738) {
        case -701:
            path = DNAS_STRING("debug_fermat/id_result/not_registered");
            goto print;
        case -702:
            path = DNAS_STRING("debug_fermat/id_result/invalid_category");
            goto print;
        case -703:
            path = DNAS_STRING("debug_fermat/id_result/not_join_in_this_category");
            goto print;
        }
    default:
        if (dnas_session.f10738 < -805 && dnas_session.f10738 != -896) {
            path = DNAS_STRING("debug_fermat/ng/unknown_ng/");
            err = 1;
            break;
        }
        dnas_session.f10738 = 0;
    case 0:
    connect:
        if (mode == 0) {
            if (dnas_mode_is(4) == 0) {
                path = DNAS_STRING("eu-gw/v2.5_i-connect");
            } else {
                path = DNAS_STRING("eu-gw/v2.5_d-connect");
            }
        } else {
            path = DNAS_STRING("eu-gw/v2.5_others");
        }
        break;
    }
print:
    mp_strcpy(buf, path);
    if (err > 0) {
        s32 len = mp_strlen(buf);
        s32 code = -800 - dnas_session.f10738;
        debug_snprintf(buf + len, 3, dnas_debug_error_suffix_format, code);
    }
    DNAS_END(func_L39_004D6488, 0, func_L39_004BD350);
    wipe_004D6488(&path, 4);
    wipe_004D6488(&err, 4);
    return mp_strlen(buf);
}
/* localdecomp:end func_L39_004D6488 */

/* localdecomp:start func_L39_004D6E78 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);
extern char *mp_strcpy(char *, char *);
extern s32 mp_strlen(char *);
extern s32 debug_snprintf(char *, s32, char *, s32);
extern s32 dnas_format_path(s32, char *);
extern s32 dnas_random(void);
extern char dnas_content_length_format[];

/* dnas_format_http_request: Build the HTTP POST headers for mode and content_length at output.
 * Return their length or a negative error. */
s32 dnas_format_http_request(s32 mode, s32 content_length, s32 output) {
    char *base = (char *)output;
    char decimal[16];
    s32 n;
    char *part;
    char *cursor;

    DNAS_BEGIN(func_L39_004D6E78, 0, func_L39_004BD350);
    part = DNAS_STRING("POST /");
    mp_strcpy(base, part);
    cursor = base + mp_strlen(part);
    DNAS_END(func_L39_004D6E78, 0, func_L39_004BD350);
    n = dnas_format_path(mode, cursor);
    if (n < 0) {
        return n;
    }
    cursor += n;
    DNAS_BEGIN(func_L39_004D6E78, 1, func_L39_004BD350);
    part = DNAS_STRING(" HTTP/1.0\r\n");
    mp_strcpy(cursor, part);
    cursor += mp_strlen(part);
    part = DNAS_STRING("User-Agent: open sesame asdfjkl\r\n");
    mp_strcpy(cursor, part);
    cursor += mp_strlen(part);
    part = DNAS_STRING("Content-Type: image/gif\r\n");
    mp_strcpy(cursor, part);
    cursor += mp_strlen(part);
    part = DNAS_STRING("Content-Length: ");
    mp_strcpy(cursor, part);
    cursor += mp_strlen(part);
    part = DNAS_STRING("\r\n");
    ((s32 (*)(char *, s32, char *, s32, char *))debug_snprintf)(decimal, 16, dnas_content_length_format, content_length, part);
    mp_strcpy(cursor, decimal);
    n = mp_strlen(decimal);
    cursor += n;
    mp_strcpy(cursor, part);
    cursor += mp_strlen(part);
    DNAS_END(func_L39_004D6E78, 1, func_L39_004BD350);
    {
        u8 *d = (u8 *)&n;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)decimal;
        u32 i;
        for (i = 0; i < 16; i++) {
            d[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)&part;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    return cursor - base;
}
/* localdecomp:end func_L39_004D6E78 */

/* localdecomp:start func_L39_004D73E0 */
#include "dnas.h"

extern void dnas_block_driver(s32, s32, s32, u32);

/* dnas_set_message_type: Set the four-bit message type and request flag in header bytes two and
 * three. */
void dnas_set_message_type(void *type, void *flag, void *header) {
    u8 *bytes = (u8 *)header;
    u16 *word = (u16 *)(bytes + 2);

    DNAS_BEGIN(func_L39_004D73E0, 0, func_L39_004BD350);
    bytes[2] = 0;
    bytes[3] = 0;
    if (flag != 0) {
        *word |= 0x80;
    }
    *word = (*word & 0xF0FF) | (((s32)type & 0xF) << 8);
    do { DNAS_END(func_L39_004D73E0, 0, func_L39_004BD350); } while (0);
}
/* localdecomp:end func_L39_004D73E0 */
