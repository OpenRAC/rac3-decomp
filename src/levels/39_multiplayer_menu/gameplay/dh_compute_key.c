#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* declared by functions of L39_004DB038.c, which this file was cut from */
extern void object_with_state_new(void *);

/* localdecomp:start func_L39_004DD520 */
void crypto_method_init(s32, s32, s32, s32, s32);
s32 crypto_method_agree(s32, s32, s32 *, s32, s32, s32, s32);

/* dh_compute_key: Compute the shared value from peer into out within capacity. Report out_len if
 * supplied and return bytes written or zero on failure. */
s32 dh_compute_key(s32 out, s32 *out_len, s32 capacity, s32 peer, s32 peer_len, s32 *dh) {
    s32 written;
    s32 status;

    if (!(dh[5] & 0x100)) {
        dh[5] |= 0x100;
        crypto_method_init(dh[3], dh[2], dh[1], 0, 0);
    }
    status = crypto_method_agree(dh[3], out, &written, capacity, peer, peer_len, 0);
    if (out_len != 0) {
        *out_len = written;
    }
    return status ? 0 : written;
}
/* localdecomp:end func_L39_004DD520 */

/* localdecomp:start func_L39_004DD5E0 */
s32 crypto_attrs_copy(s32, s32, s32);
void crypto_attrs_remove(s32, s32, s32, s32);
void dh_free(void *);

/* dhparams_dup: Return a copy of the DH parameters without key entries 3 and 4, or null on
 * failure. */
void *dhparams_dup(s32 *dh) {
    s32 *copy = ((s32 *(*)(s32))object_with_state_new)(dh[2]);

    if (copy != 0) {
        if (crypto_attrs_copy(copy[1], dh[1], 0x12) != 0) {
            crypto_attrs_remove(copy[1], 0x12, 3, 0);
            crypto_attrs_remove(copy[1], 0x12, 4, 0);
            return copy;
        }
        dh_free(copy);
    }
    return 0;
}
/* localdecomp:end func_L39_004DD5E0 */

/* localdecomp:start func_L39_004DD668 */
/* from rac4-decomp's func_L00_00519468 (via nonmatching/levels/`dh_register_default_method`.c) */
extern void dh_builtin_method(void);
extern void dh_set_method_factory(void *);

/* dh_register_default_method: Install the built-in DH method factory and return 1. */
s32 dh_register_default_method(void) {
    dh_set_method_factory(dh_builtin_method);
    return 1;
}
/* localdecomp:end func_L39_004DD668 */

/* localdecomp:start func_L39_004DD690 */
extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void CRYPTO_free(void *);
extern void *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);

typedef struct {
    char _p0[0xC];
    void (*init)(void *);
    char _p10[0x38 - 0x10];
    s32 ctx_size;
    void (*setup)(void *, s32);
    s32 setup_arg;
} EvpMd;
typedef struct {
    EvpMd *method;
    char _p4[4];
    s32 state_size;
    void *state;
} EvpMdCtx;

/* evp_digest_init: Select method or reuse the current one in ctx. Allocate state as needed and
 * return 1 after initialization or zero on failure. */
s32 evp_digest_init(EvpMdCtx *ctx, EvpMd *method) {
    if (method == 0) {
        method = ctx->method;
    } else {
        ctx->method = method;
    }
    if (method == 0) {
        ERR_put_error(6, 0x71, 0x75, 0, 0);
        return 0;
    }
    if (ctx->state == 0 || ctx->state_size < method->ctx_size) {
        if (ctx->state != 0) {
            CRYPTO_free(ctx->state);
        }
        ctx->state = CRYPTO_malloc(method->ctx_size);
        if (ctx->state == 0) {
            ERR_put_error(6, 0x71, 0x21, 0, 0);
            return 0;
        }
        mp_memset(ctx->state, 0, method->ctx_size);
    }
    ctx->state_size = method->ctx_size;
    if (method->setup != 0) {
        method->setup(ctx->state, method->setup_arg);
    }
    method->init(ctx->state);
    return 1;
}
/* localdecomp:end func_L39_004DD690 */
