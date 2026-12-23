#include "common.h"

/* localdecomp:start func_L39_004D9650 */
#include "dnas.h"

typedef struct DnasParseReplyView_004D9650 {
    /* 0x00000 */ u8 pad0[0x106A4];
    /* 0x106A4 */ s32 buf;
    /* 0x106A8 */ u8 pad106A8[0x10738 - 0x106A8];
    /* 0x10738 */ s32 err;
} DnasParseReplyView_004D9650;

extern DnasParseReplyView_004D9650 D_L39_00453FB0;
extern void func_L39_004BD350(s32, s32, s32, u32);
extern s32 func_L39_004D8F00(s32, s32, s32 *, s32, s32 *);
extern s32 func_L39_004D8FD0(u8 *, s32);
extern s32 func_L39_004D9058(s32, s32);
extern s32 func_L39_004D9168(s32, s32, s32, s32);
extern s32 func_L39_004D9330(s32, s32, s32, s32);
extern s32 func_L39_004D9508(s32, s32, s32, s32);

/* dnas_parse_reply: Check type, flag and len, then dispatch the body to the reply or error
 * parser. Return bytes consumed or a negative status. */
s32 func_L39_004D9650(s32 type, s32 len, s32 reply, s32 flag, s32 error) {
    s32 cursor = D_L39_00453FB0.buf;
    s32 size = 0;
    s32 is_error = 0;
    s32 n;
    s32 result;

    n = func_L39_004D8F00(type, flag, &size, cursor, &is_error);
    if (n < 0) {
        return n;
    }
    len -= n;
    cursor += n;
    if (len != size) {
        return -0x6A;
    }
    /* Type 4 carries a server error instead of the requested reply. */
    if (is_error > 0) {
        DNAS_BEGIN(func_L39_004D9650, 0, func_L39_004BD350);
        switch (D_L39_00453FB0.err) {
        case -0x191:
            return -0x191;
        case -0x193:
            return -0x193;
        case -0x192:
            return -0x192;
        case -0x6B:
            return -0x6B;
        case -0x6A:
            return -0x6A;
        }
        DNAS_END(func_L39_004D9650, 0, func_L39_004BD350);
        result = func_L39_004D9610(cursor, len, error);
        if (result < 0) {
            return result;
        }
        cursor += result;
    } else {
        switch (type) {
        case 5:
            result = func_L39_004D8FD0((u8 *)cursor, len);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 6:
            result = func_L39_004D9058(cursor, len);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 7:
            result = func_L39_004D9168(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 13:
            result = func_L39_004D9330(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        case 12:
            result = func_L39_004D9508(cursor, len, reply, error);
            if (result < 0) {
                return result;
            }
            cursor += result;
            break;
        default:
            return -0x6A;
        }
    }
    return cursor - D_L39_00453FB0.buf;
}
/* localdecomp:end func_L39_004D9650 */
