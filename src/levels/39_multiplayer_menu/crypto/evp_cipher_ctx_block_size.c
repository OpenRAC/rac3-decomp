#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004DE908 */
/* Return the block size in bytes for the cipher bound to ctx. */
s32 evp_cipher_ctx_block_size(s32 **ctx) {
    return (*ctx)[1];
}
/* localdecomp:end func_L39_004DE908 */

/* localdecomp:start func_L39_004DE918 */
/* Return the key length override in ctx or the default for its cipher. */
s32 evp_cipher_ctx_key_length(struct EvpCipherCtxEffectiveBitsCtx *ctx) {
    s32 length;

    length = ctx->length2;
    if (length == 0) {
        length = ((struct EvpCipherCtxEffectiveBitsCtx *)*(void **)ctx)->length;
    }
    return length;
}
/* localdecomp:end func_L39_004DE918 */

/* localdecomp:start func_L39_004DE938 */
/* from rac4-decomp's func_L00_0051A738 */
/* Return the effective key bit count stored in ctx. */
long evp_cipher_ctx_effective_bits(struct EvpCipherCtxEffectiveBitsCtx *ctx) {
    return ctx->unk_88;
}
/* localdecomp:end func_L39_004DE938 */
