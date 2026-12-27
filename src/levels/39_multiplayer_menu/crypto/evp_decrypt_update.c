#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"


/* localdecomp:start func_L39_00504B90 */
typedef struct {
    s32 unk_00;
    s32 block_size;
} S_00504B90_A;

typedef struct {
    S_00504B90_A *unk_00;
    s32 unk_04;
    s32 block_size;
    u8 pad[0x4C - 0xC];
    u8 unk_4C[1];
} EvpDecryptCtx;

extern void *mp_memcpy(void *, void *, s32);
extern void evp_cipher_update(EvpDecryptCtx *, s32, s32 *, u8 *, s32);

/* EVP_DecryptUpdate: Decrypts a chunk of data while holding back the final block, because the padding can only be checked in EVP_DecryptFinal: when the chunk would end exactly on a block boundary, the last block is kept in the context buffer (+0x4C) instead of being output.
 * Parameters: arg0 the context, arg1 the output, arg2 receives the byte count, arg3 the input, arg4 its length. */
void EVP_DecryptUpdate(EvpDecryptCtx *ctx, s32 out, s32 *outl, u8 *in, s32 inl) {
    s32 block_size;
    s32 held = 0;

    *outl = 0;
    if (inl == 0) {
        return;
    }
    block_size = ctx->unk_00->block_size;
    if (block_size >= 2) {
        if ((inl + ctx->block_size) % block_size == 0) {
            if (inl < block_size) {
                mp_memcpy((u8 *)(ctx->block_size + (s32)ctx) + 0x4C, in, inl);
                ctx->block_size = block_size;
                *outl = 0;
                return;
            }
            held = 1;
            inl -= block_size;
        }
    }
    evp_cipher_update(ctx, out, outl, in, inl);
    if (held) {
        mp_memcpy(ctx->unk_4C, in + inl, block_size);
        ctx->block_size = block_size;
    }
}
/* localdecomp:end func_L39_00504B90 */

/* localdecomp:start func_L39_00504C80 */
/* from OpenSSL's EVP_DecryptFinal (0.9.6 shape) */
extern void ERR_put_error(s32, s32, s32, s32, s32);

/*
 * Finishes decryption of a padded stream: decrypts the held-back last block, checks the padding
 * bytes (reasons 0x79 wrong final block length, 0x74 bad decrypt) and outputs the data without the
 * padding. Parameters: ctx the context, out the output, outl receives the byte count. Returns 1 on
 * success, 0 on failure.
 */
s32 EVP_DecryptFinal(EvpDecryptCtx *ctx, u8 *out, s32 *outl) {
    s32 i, pad;
    s32 block_size;

    *outl = 0;
    block_size = ((s32 *)(*(s32 *)ctx))[1];
    if (block_size > 1) {
        if (ctx->block_size != block_size) {
            ERR_put_error(6, 0x6F, 0x79, 0, 0);
            return 0;
        }
        evp_cipher_update(ctx, (s32)ctx->unk_4C, &pad, ctx->unk_4C, 0);
        if (pad != block_size) {
            return 0;
        }
        pad = ctx->unk_4C[block_size - 1];
        if (pad > block_size) {
            ERR_put_error(6, 0x6F, 0x74, 0, 0);
            return 0;
        }
        for (i = 0; i < pad; i++) {
            if (ctx->unk_4C[--block_size] != pad) {
                ERR_put_error(6, 0x6F, 0x74, 0, 0);
                return 0;
            }
        }
        pad = ctx->unk_00->block_size - pad;
        for (i = 0; i < pad; i++) {
            out[i] = ctx->unk_4C[i];
        }
        *outl = pad;
    } else {
        *outl = 0;
    }
    return 1;
}
/* localdecomp:end func_L39_00504C80 */
