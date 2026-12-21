#include "common.h"

/* localdecomp:start func_L39_004DE8E8 */
/* evp_md_ctx_size: Return the digest length in bytes from the method installed in ctx. */
s32 func_L39_004DE8E8(void *ctx) {
    return (*(s32 *)((u8 *)*(s32 *)ctx + 8));
}
/* localdecomp:end func_L39_004DE8E8 */

/* localdecomp:start func_L39_004DE8F8 */
/* evp_cipher_key_length: Return the default key length in bytes for cipher. */
s32 func_L39_004DE8F8(void *cipher) {
    return (*(s32 *)((u8 *)cipher + 8));
}
/* localdecomp:end func_L39_004DE8F8 */
