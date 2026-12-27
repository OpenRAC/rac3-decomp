#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/evp_md_size.h"
#include "structs/multiplayer_menu_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ s32 unk_34;
} EvpMdSizeData;


/* localdecomp:start func_L39_00505048 */
/*
 * Returns the word of a digest object, the length of its output; callers compare it with a buffer
 * length. Parameter arg0 is the digest.
 */
s32 evp_md_size(EvpMdSizeData *md) {
    return (md->unk_34);
}
/* localdecomp:end func_L39_00505048 */

/* localdecomp:start func_L39_00505050 */
extern s32 evp_get_first_word_a();

typedef struct {
    /* 0x00 */ s32 unk_00;
} EvpMdSizeObj;


/* Returns the first word of an object. Parameter p is the object. */
s32 evp_get_first_word_a(EvpMdSizeObj *obj) {
    return obj->unk_00;
}
/* localdecomp:end func_L39_00505050 */

/* localdecomp:start func_L39_00505058 */
extern s32 evp_get_first_word_b();

/*
 * Returns the first word of an object (identical to evp_get_first_word_a). Parameter p is the
 * object.
 */
s32 evp_get_first_word_b(EvpMdSizeObj *obj) {
    return obj->unk_00;
}
/* localdecomp:end func_L39_00505058 */

/* localdecomp:start func_L39_00505060 */
extern s32 evp_cipher_ctx_cipher();

typedef struct {
    /* 0x00 */ s32 unk_00;
} EvpMdSizeCtx;


/* Returns the cipher of a cipher context: its first word. Parameter p is the context. */
s32 evp_cipher_ctx_cipher(EvpMdSizeCtx *ctx) {
    return ctx->unk_00;
}
/* localdecomp:end func_L39_00505060 */

/* localdecomp:start func_L39_00505068 */
typedef struct S_00505068_O {
    u8 pad0[0x38];
    s32 unk_38;
} S_00505068_O;

typedef struct EvpMdCtx {
    S_00505068_O *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} EvpMdCtx;

extern void mp_memset(s32, s32, s32);
extern void CRYPTO_free(s32);
extern s32 CRYPTO_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/*
 * Prepares the per-digest data block of a context: when the digest's data size differs from the
 * current one it frees the old block and allocates a new one, then clears it. Returns 1, or 0 when
 * out of memory (ERR reason 0x21). Parameter arg0 is the context (digest at +0, data size at +8,
 * data).
 */
s32 evp_md_ctx_set_data_size(EvpMdCtx *ctx) {
    ctx->unk_04 = 0;
    if (ctx->unk_00 != 0 && ctx->unk_08 != ctx->unk_00->unk_38) {
        if (ctx->unk_0C != 0) {
            mp_memset(ctx->unk_0C, 0, ctx->unk_08);
            CRYPTO_free(ctx->unk_0C);
        }
        ctx->unk_0C = CRYPTO_malloc(ctx->unk_00->unk_38);
        if (ctx->unk_0C == 0) {
            ERR_put_error(6, 0x74, 0x21, 0, 0);
            return 0;
        }
        ctx->unk_08 = ctx->unk_00->unk_38;
    }
    if (ctx->unk_0C != 0) {
        mp_memset(ctx->unk_0C, 0, ctx->unk_08);
    }
    return 1;
}
/* localdecomp:end func_L39_00505068 */

/* localdecomp:start func_L39_00505120 */
extern s32 evp_md_ctx_set_digest(s32 *, s32);
extern void mp_memcpy(s32, s32, s32);

/*
 * Copies a digest context: sets up the destination for the same digest, copies the mode word and
 * the digest data block. Parameters: self the destination, src the source. Returns 1, or 0 when
 * the setup fails.
 */
s32 EVP_MD_CTX_copy(s32 *dst, struct Tls1Record *src)
{
    if (!evp_md_ctx_set_digest(dst, src->unk_00)) {
        return 0;
    }
    dst[1] = src->unk_04;
    if (src->unk_0C) {
        mp_memcpy(dst[3], src->unk_0C, src->unk_08);
    }
    return 1;
}
/* localdecomp:end func_L39_00505120 */
