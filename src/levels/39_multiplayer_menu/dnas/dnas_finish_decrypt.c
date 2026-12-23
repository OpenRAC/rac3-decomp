#include "common.h"

/* declared by functions of L39_004CCE58.c, which this file was cut from */
extern void func_L39_004F4F18(s32 *);

/* localdecomp:start func_L39_004D1BB8 */
extern s32 func_L39_004F6E18(s32, s32 *, s32 *, s32, s32, s32);

/* dnas_finish_decrypt: Finalize and release the decryption context. Return the finalization
 * status. */
s32 func_L39_004D1BB8(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    do {
        status = func_L39_004F6E18(context, tail, &length, 0, 0, 0);
    } while (0);
    func_L39_004F4F18(&context);
    return status;
}
/* localdecomp:end func_L39_004D1BB8 */
