#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/evp_md_size.h"

/* localdecomp:start func_L39_00505048 */
/* evp_md_size: Returns the word at +0x34 of a digest object, the length of its output; callers compare it with a buffer length.
 * Parameter arg0 is the digest. */
s32 evp_md_size(void *md) {
    return (*(s32 *)((u8 *)md + 0x34));
}
/* localdecomp:end func_L39_00505048 */

/* localdecomp:start func_L39_00505050 */
extern s32 evp_get_first_word_a();

/* evp_get_first_word_a: Returns the first word of an object.
 * Parameter p is the object. */
s32 evp_get_first_word_a(void *obj) {
    return *(s32 *)((u8 *)obj + 0x0);
}
/* localdecomp:end func_L39_00505050 */

/* localdecomp:start func_L39_00505058 */
extern s32 evp_get_first_word_b();

/* evp_get_first_word_b: Returns the first word of an object (identical to evp_get_first_word_a).
 * Parameter p is the object. */
s32 evp_get_first_word_b(void *obj) {
    return *(s32 *)((u8 *)obj + 0x0);
}
/* localdecomp:end func_L39_00505058 */

/* localdecomp:start func_L39_00505060 */
extern s32 evp_cipher_ctx_cipher();

/* evp_cipher_ctx_cipher: Returns the cipher of a cipher context: its first word.
 * Parameter p is the context. */
s32 evp_cipher_ctx_cipher(void *ctx) {
    return *(s32 *)((u8 *)ctx + 0x0);
}
/* localdecomp:end func_L39_00505060 */

/* localdecomp:start func_L39_00505068 */
typedef struct S_00505068_O {
    u8 pad0[0x38];
    s32 f38;
} S_00505068_O;

typedef struct EvpMdCtx {
    S_00505068_O *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} EvpMdCtx;

extern void mp_memset(s32, s32, s32);
extern void CRYPTO_free(s32);
extern s32 CRYPTO_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* evp_md_ctx_set_data_size: Prepares the per-digest data block of a context: when the digest's data size (+0x38) differs from the current one it frees the old block and allocates a new one, then clears it. Returns 1, or 0 when out of memory (ERR reason 0x21).
 * Parameter arg0 is the context (digest at +0, data size at +8, data at +0xC). */
s32 evp_md_ctx_set_data_size(EvpMdCtx *ctx) {
    ctx->f4 = 0;
    if (ctx->f0 != 0 && ctx->f8 != ctx->f0->f38) {
        if (ctx->fC != 0) {
            mp_memset(ctx->fC, 0, ctx->f8);
            CRYPTO_free(ctx->fC);
        }
        ctx->fC = CRYPTO_malloc(ctx->f0->f38);
        if (ctx->fC == 0) {
            ERR_put_error(6, 0x74, 0x21, 0, 0);
            return 0;
        }
        ctx->f8 = ctx->f0->f38;
    }
    if (ctx->fC != 0) {
        mp_memset(ctx->fC, 0, ctx->f8);
    }
    return 1;
}
/* localdecomp:end func_L39_00505068 */

/* localdecomp:start func_L39_00505120 */
extern s32 evp_md_ctx_set_digest(s32 *, s32);
extern void mp_memcpy(s32, s32, s32);

/* EVP_MD_CTX_copy: Copies a digest context: sets up the destination for the same digest, copies the mode word and the digest data block.
 * Parameters: self the destination, src the source. Returns 1, or 0 when the setup fails. */
s32 EVP_MD_CTX_copy(s32 *dst, s32 *src)
{
    if (!evp_md_ctx_set_digest(dst, src[0])) {
        return 0;
    }
    dst[1] = src[1];
    if (src[3]) {
        mp_memcpy(dst[3], src[3], src[2]);
    }
    return 1;
}
/* localdecomp:end func_L39_00505120 */
