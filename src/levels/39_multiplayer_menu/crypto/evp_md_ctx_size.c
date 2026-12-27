#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} EvpMdCtxSizeCipher;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} EvpMdCtxSizeCtx;



/* localdecomp:start func_L39_004DE8E8 */
/* Return the digest length in bytes from the method installed in ctx. */
s32 evp_md_ctx_size(void *ctx) {
    return (((EvpMdCtxSizeCtx *)(*(s32 *)ctx))->unk_08);
}
/* localdecomp:end func_L39_004DE8E8 */

/* localdecomp:start func_L39_004DE8F8 */
/* Return the default key length in bytes for cipher. */
s32 evp_cipher_key_length(EvpMdCtxSizeCipher *cipher) {
    return (cipher->unk_08);
}
/* localdecomp:end func_L39_004DE8F8 */
