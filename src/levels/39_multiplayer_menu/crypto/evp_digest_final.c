#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004DB038.c, which this file was cut from */
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* localdecomp:start func_L39_004DD7A8 */
extern void mp_memset(void *, s32, s32);

typedef struct {
    char _p0[0x8];
    s32 digest_len;
    char _pC[0x14 - 0xC];
    void (*finish)(s32, void *);
} EvpMd;
typedef struct {
    EvpMd *method;
    char _p4[0x8 - 0x4];
    s32 state_size;
    void *state;
} EvpMdCtx;

/* evp_digest_final: Finish the digest in out, report its length if requested and wipe the state
 * of ctx. */
void evp_digest_final(EvpMdCtx *ctx, s32 out, s32 *length) {
    ctx->method->finish(out, ctx->state);
    if (length != 0) {
        *length = ctx->method->digest_len;
    }
    mp_memset(ctx->state, 0, ctx->state_size);
}
/* localdecomp:end func_L39_004DD7A8 */
