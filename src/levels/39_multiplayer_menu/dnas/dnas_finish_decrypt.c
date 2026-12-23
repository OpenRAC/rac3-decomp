#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004CCE58.c, which this file was cut from */
extern void crypto_handle_free(s32 *);

/* localdecomp:start func_L39_004D1BB8 */
extern s32 alg_decrypt_finish_checked(s32, s32 *, s32 *, s32, s32, s32);

/* dnas_finish_decrypt: Finalize and release the decryption context. Return the finalization
 * status. */
s32 dnas_finish_decrypt(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    do {
        status = alg_decrypt_finish_checked(context, tail, &length, 0, 0, 0);
    } while (0);
    crypto_handle_free(&context);
    return status;
}
/* localdecomp:end func_L39_004D1BB8 */
