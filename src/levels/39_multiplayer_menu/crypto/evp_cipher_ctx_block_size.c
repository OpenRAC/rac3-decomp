#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DE908 */
/* evp_cipher_ctx_block_size: Return the block size in bytes for the cipher bound to ctx. */
s32 evp_cipher_ctx_block_size(s32 **ctx) {
    return (*ctx)[1];
}
/* localdecomp:end func_L39_004DE908 */

/* localdecomp:start func_L39_004DE918 */
/* evp_cipher_ctx_key_length: Return the key length override in ctx or the default for its
 * cipher. */
s32 evp_cipher_ctx_key_length(void *ctx) {
    s32 length;

    length = *(s32 *)((u8 *)ctx + 0x80);
    if (length == 0) {
        length = *(s32 *)((u8 *)((*(void **)ctx)) + 8);
    }
    return length;
}
/* localdecomp:end func_L39_004DE918 */

/* localdecomp:start func_L39_004DE938 */
/* from rac4-decomp's func_L00_0051A738 */
/* evp_cipher_ctx_effective_bits: Return the effective key bit count stored in ctx. */
long evp_cipher_ctx_effective_bits(u8 *ctx) {
    return *(long *)(ctx + 0x88);
}
/* localdecomp:end func_L39_004DE938 */
