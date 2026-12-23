#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F4FD8 */
extern s32 crypto_handle_type_tag[];
typedef struct CryptoHandle { u8 pad[0x30]; s32 *tag; struct CryptoHandle *self; } CryptoHandle;

/* crypto_handle_validate: Checks that p is tag handle made by crypto_handle_new: non-null, its self field at +0x34 points at itself and its tag at +0x30 is `crypto_handle_type_tag`.
 * Returns 0 if valid, otherwise 0x204. */
s32 crypto_handle_validate(CryptoHandle *handle) {
    s32 err;

    if (handle == 0) goto fail;
    if (handle->self != handle) goto fail;
    err = 0;
    if (handle->self->tag == crypto_handle_type_tag) goto done;
fail:
    err = 0x204;
done:
    return err;
}
/* localdecomp:end func_L39_004F4FD8 */

/* localdecomp:start func_L39_004F5010 */
/* crypto_handle_check: Returns 0x21B if the handle fails crypto_handle_validate, otherwise 0. A null pointer returns 0. */
s32 crypto_handle_check(void *handle) {
    s32 err = 0;
    if (handle != 0) {
        err = crypto_handle_validate((CryptoHandle *)handle) != 0 ? 0x21B : 0;
    }
    return err;
}
/* localdecomp:end func_L39_004F5010 */

/* localdecomp:start func_L39_004F5040 */
/* crypto_get_value_0x10: Stores 0x10 in *out and returns 0. A method that reports a fixed size (16). */
s32 crypto_get_value_0x10(s32 *size_out) {
    *size_out = 0x10;
    return 0;
}
/* localdecomp:end func_L39_004F5040 */
