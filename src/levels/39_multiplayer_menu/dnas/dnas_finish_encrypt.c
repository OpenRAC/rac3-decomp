#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D1480 */
extern s32 alg_encrypt_finish_checked(s32, s32 *, s32 *, s32, s32, s32);
extern void crypto_handle_free(s32 *);

/* dnas_finish_encrypt: Finalize and release the encryption context. Return the finalization
 * status. */
s32 dnas_finish_encrypt(s32 context) {
    s32 tail[4];
    s32 length;
    s32 status;

    do {
        status = alg_encrypt_finish_checked(context, tail, &length, 0, 0, 0);
    } while (0);
    crypto_handle_free(&context);
    return status;
}
/* localdecomp:end func_L39_004D1480 */
