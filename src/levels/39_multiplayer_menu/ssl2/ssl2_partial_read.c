#include "common.h"

/* localdecomp:start func_L39_004C5F70 */
/* BEST: 22 diff. Retail uses 16-byte $s slots with a 0x40 frame (library-compiler layout) and different reg allocation; --flags=@ee29 untestable because the file's -fopt-stack is always passed. Body is otherwise structurally right. */
extern s32 func_L39_004C6098(s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct Ssl2PartialReadView_004C5F70 {
    s32 pad0[15];
    u8 **init_buf;
    s32 init_num;
} Ssl2PartialReadView_004C5F70;

/* ssl2_partial_read: Account for received bytes on ssl and report any peer error under
 * function_code. Return a negative read result or zero. */
s32 func_L39_004C5F70(Ssl2PartialReadView_004C5F70 *ssl, s64 function_code, s32 received) {
    if (ssl->init_num == 0 && received >= 3) {
        u8 *message = ssl->init_buf[1];
        if (message[0] == 0) {
            func_L39_004BC6C8(0x14, function_code, func_L39_004C6098((message[1] << 8) | message[2]), 0, 0);
        }
    }
    if (received < 0) {
        return received;
    }
    ssl->init_num += received;
    return 0;
}
/* localdecomp:end func_L39_004C5F70 */

/* localdecomp:start func_L39_004C6020 */
typedef struct Ssl2DoWriteView_004C6020 {
    u8 pad0[0x3C];
    s32 *init_buf;
    s32 init_num;
    s32 init_off;
} Ssl2DoWriteView_004C6020;
extern s32 func_L39_004C59D8(Ssl2DoWriteView_004C6020 *, s32, s32);

/* ssl2_do_write: Flush the pending SSLv2 handshake message on ssl. Return 1 when complete, zero
 * if partial or -1. */
s32 func_L39_004C6020(Ssl2DoWriteView_004C6020 *ssl)
{
    s32 written = func_L39_004C59D8(ssl, ssl->init_buf[1] + ssl->init_off, ssl->init_num);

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
/* localdecomp:end func_L39_004C6020 */
