#include "common.h"

/* localdecomp:start func_L39_004D1480 */
extern s32 func_L39_004F6BF0(s32, s32 *, s32 *, s32, s32, s32);
extern void func_L39_004F4F18(s32 *);

/* dnas_finish_encrypt: Finalize and release the encryption context. Return the finalization
 * status. */
s32 func_L39_004D1480(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    do {
        status = func_L39_004F6BF0(context, tail, &length, 0, 0, 0);
    } while (0);
    func_L39_004F4F18(&context);
    return status;
}
/* localdecomp:end func_L39_004D1480 */
