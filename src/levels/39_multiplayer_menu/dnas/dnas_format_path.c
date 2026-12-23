#include "common.h"

/* localdecomp:start func_L39_004D6488 */
#include "dnas.h"

typedef struct S_004D6488 {
    /* 0x00000 */ u8 pad0[0x10688];
    /* 0x10688 */ u64 f10688;
    /* 0x10690 */ u8 pad10690[0xA8];
    /* 0x10738 */ s32 f10738;
} S_004D6488;

extern S_004D6488 D_L39_00453FB0;
extern char D_L39_00476110[];
extern void func_L39_004BD350(s32, s32, s32, u32);
extern s32 func_L39_004D5950(s32);
extern s32 func_L39_004D0C78(void);
extern char *func_001206F4(char *, char *);
extern s32 func_00120884(char *);
extern s32 func_00128BA8(char *, s32, char *, s32);

/* wipe_004D6488: Overwrite the temporary buffer with pseudorandom bytes. */
static __inline__ void wipe_004D6488(void *buf, u32 n) {
    u8 *q = buf;
    u32 i;

    for (i = 0; i < n; i++) {
        q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
}

/* dnas_format_path: Select the gateway path for mode or a configured test response. Write it to
 * buf and return the character count. */
s32 func_L39_004D6488(s32 mode, char *buf) {
    char *path;
    s32 err = 0;

    DNAS_BEGIN(func_L39_004D6488, 0, func_L39_004BD350);
    /* The test error selects a debug path. The flags at 0x10688 identify the request family. */
    switch (D_L39_00453FB0.f10738) {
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
        if ((D_L39_00453FB0.f10688 & 0x3F00) != 0x2200) {
            goto connect;
        }
        switch (D_L39_00453FB0.f10738) {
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
        if ((D_L39_00453FB0.f10688 & 0x3800) != 0x800) {
            goto connect;
        }
        switch (D_L39_00453FB0.f10738) {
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
        if (D_L39_00453FB0.f10738 < -805 && D_L39_00453FB0.f10738 != -896) {
            path = DNAS_STRING("debug_fermat/ng/unknown_ng/");
            err = 1;
            break;
        }
        D_L39_00453FB0.f10738 = 0;
    case 0:
    connect:
        if (mode == 0) {
            if (func_L39_004D5950(4) == 0) {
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
    func_001206F4(buf, path);
    if (err > 0) {
        s32 len = func_00120884(buf);
        s32 code = -800 - D_L39_00453FB0.f10738;
        func_00128BA8(buf + len, 3, D_L39_00476110, code);
    }
    DNAS_END(func_L39_004D6488, 0, func_L39_004BD350);
    wipe_004D6488(&path, 4);
    wipe_004D6488(&err, 4);
    return func_00120884(buf);
}
/* localdecomp:end func_L39_004D6488 */

/* localdecomp:start func_L39_004D6E78 */
#include "dnas.h"

extern void func_L39_004BD350(s32, s32, s32, u32);
extern char *func_001206F4(char *, char *);
extern s32 func_00120884(char *);
extern s32 func_00128BA8(char *, s32, char *, s32);
extern s32 func_L39_004D6488(s32, char *);
extern s32 func_L39_004D0C78(void);
extern char D_L39_00476118[];

/* dnas_format_http_request: Build the HTTP POST headers for mode and content_length at output.
 * Return their length or a negative error. */
s32 func_L39_004D6E78(s32 mode, s32 content_length, s32 output) {
    char *base = (char *)output;
    char decimal[16];
    s32 n;
    char *part;
    char *cursor;

    DNAS_BEGIN(func_L39_004D6E78, 0, func_L39_004BD350);
    part = DNAS_STRING("POST /");
    func_001206F4(base, part);
    cursor = base + func_00120884(part);
    DNAS_END(func_L39_004D6E78, 0, func_L39_004BD350);
    n = func_L39_004D6488(mode, cursor);
    if (n < 0) {
        return n;
    }
    cursor += n;
    DNAS_BEGIN(func_L39_004D6E78, 1, func_L39_004BD350);
    part = DNAS_STRING(" HTTP/1.0\r\n");
    func_001206F4(cursor, part);
    cursor += func_00120884(part);
    part = DNAS_STRING("User-Agent: open sesame asdfjkl\r\n");
    func_001206F4(cursor, part);
    cursor += func_00120884(part);
    part = DNAS_STRING("Content-Type: image/gif\r\n");
    func_001206F4(cursor, part);
    cursor += func_00120884(part);
    part = DNAS_STRING("Content-Length: ");
    func_001206F4(cursor, part);
    cursor += func_00120884(part);
    part = DNAS_STRING("\r\n");
    ((s32 (*)(char *, s32, char *, s32, char *))func_00128BA8)(decimal, 16, D_L39_00476118, content_length, part);
    func_001206F4(cursor, decimal);
    n = func_00120884(decimal);
    cursor += n;
    func_001206F4(cursor, part);
    cursor += func_00120884(part);
    DNAS_END(func_L39_004D6E78, 1, func_L39_004BD350);
    {
        u8 *d = (u8 *)&n;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)decimal;
        u32 i;
        for (i = 0; i < 16; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = (u8 *)&part;
        u32 i;
        for (i = 0; i < 4; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    return cursor - base;
}
/* localdecomp:end func_L39_004D6E78 */

/* localdecomp:start func_L39_004D73E0 */
#include "dnas.h"

extern void func_L39_004BD350(s32, s32, s32, u32);

/* dnas_set_message_type: Set the four-bit message type and request flag in header bytes two and
 * three. */
void func_L39_004D73E0(void *type, void *flag, void *header) {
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
