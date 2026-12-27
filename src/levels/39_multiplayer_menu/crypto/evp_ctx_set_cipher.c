#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"


/* localdecomp:start func_L39_00504A58 */
typedef struct {
    u8 pad[0x1C];
    s32 unk_1C;
} S_00504A58_B;

typedef struct {
    S_00504A58_B *cipher;
    u8 pad4[0x74 - 0x4];
    s32 unk_74;
    void *unk_78;
    u8 pad7C[0x80 - 0x7C];
    s32 unk_80;
    u8 pad84[0x88 - 0x84];
    s64 unk_88;
} EvpCipherCtx;

extern void *mp_memset(void *, s32, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);

/*
 * Attaches a cipher to a context: clears and, when the size differs, frees the old per-cipher data
 * block, allocates a new one of the cipher's context size and clears it, stores the cipher, and
 * resets the counters. Returns 1, or 0 when out of memory (ERR reason 0x21). Parameters: arg0 the
 * context, arg1 the cipher.
 */
s32 evp_ctx_set_cipher(EvpCipherCtx *ctx, S_00504A58_B *cipher) {
    if (ctx->cipher != 0) {
        if (ctx->unk_78 != 0) {
            mp_memset(ctx->unk_78, 0, ctx->unk_74);
        }
        if (cipher == 0 || ctx->unk_74 != cipher->unk_1C) {
            CRYPTO_free(ctx->unk_78);
            ctx->unk_78 = 0;
        }
    }
    if (cipher != 0 && ctx->unk_78 == 0 && cipher->unk_1C > 0) {
        ctx->unk_78 = CRYPTO_malloc(cipher->unk_1C);
        if (ctx->unk_78 == 0) {
            ERR_put_error(6, 0x6E, 0x21, 0, 0);
            return 0;
        }
    }
    if (cipher != 0) {
        ctx->unk_74 = cipher->unk_1C;
        if (cipher->unk_1C > 0) {
            mp_memset(ctx->unk_78, 0, cipher->unk_1C);
        }
        ctx->cipher = cipher;
    }
    ctx->unk_80 = 0;
    ctx->unk_88 = 0;
    return 1;
}
/* localdecomp:end func_L39_00504A58 */
