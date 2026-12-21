#include "common.h"

/* declared by functions of L39_004DB038.c, which this file was cut from */
extern void func_L39_005042F8(void *);

/* localdecomp:start func_L39_004DD520 */
void func_L39_004E2DD0(s32, s32, s32, s32, s32);
s32 func_L39_004E2F70(s32, s32, s32 *, s32, s32, s32, s32);

/* dh_compute_key: Compute the shared value from peer into out within capacity. Report out_len if
 * supplied and return bytes written or zero on failure. */
s32 func_L39_004DD520(s32 out, s32 *out_len, s32 capacity, s32 peer, s32 peer_len, s32 *dh) {
    s32 written;
    s32 status;

    if (!(dh[5] & 0x100)) {
        dh[5] |= 0x100;
        func_L39_004E2DD0(dh[3], dh[2], dh[1], 0, 0);
    }
    status = func_L39_004E2F70(dh[3], out, &written, capacity, peer, peer_len, 0);
    if (out_len != 0) {
        *out_len = written;
    }
    return status ? 0 : written;
}
/* localdecomp:end func_L39_004DD520 */

/* localdecomp:start func_L39_004DD5E0 */
s32 func_L39_004E4688(s32, s32, s32);
void func_L39_004E4A50(s32, s32, s32, s32);
void func_L39_004DD250(void *);

/* dhparams_dup: Return a copy of the DH parameters without key entries 3 and 4, or null on
 * failure. */
void *func_L39_004DD5E0(s32 *dh) {
    s32 *copy = ((s32 *(*)(s32))func_L39_005042F8)(dh[2]);

    if (copy != 0) {
        if (func_L39_004E4688(copy[1], dh[1], 0x12) != 0) {
            func_L39_004E4A50(copy[1], 0x12, 3, 0);
            func_L39_004E4A50(copy[1], 0x12, 4, 0);
            return copy;
        }
        func_L39_004DD250(copy);
    }
    return 0;
}
/* localdecomp:end func_L39_004DD5E0 */

/* localdecomp:start func_L39_004DD668 */
/* from rac4-decomp's func_L00_00519468 (via nonmatching/levels/func_L39_004DD668.c) */
extern void func_L39_004E2440(void);
extern void func_L39_004DD240(void *);

/* dh_register_default_method: Install the built-in DH method factory and return 1. */
s32 func_L39_004DD668(void) {
    func_L39_004DD240(func_L39_004E2440);
    return 1;
}
/* localdecomp:end func_L39_004DD668 */

/* localdecomp:start func_L39_004DD690 */
extern void func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void func_L39_004BEF28(void *);
extern void *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);

typedef struct {
    char _p0[0xC];
    void (*init)(void *);
    char _p10[0x38 - 0x10];
    s32 ctx_size;
    void (*setup)(void *, s32);
    s32 setup_arg;
} DigestMethod_004DD690;
typedef struct {
    DigestMethod_004DD690 *method;
    char _p4[4];
    s32 state_size;
    void *state;
} DigestContext_004DD690;

/* evp_digest_init: Select method or reuse the current one in ctx. Allocate state as needed and
 * return 1 after initialization or zero on failure. */
s32 func_L39_004DD690(DigestContext_004DD690 *ctx, DigestMethod_004DD690 *method) {
    if (method == 0) {
        method = ctx->method;
    } else {
        ctx->method = method;
    }
    if (method == 0) {
        func_L39_004BC6C8(6, 0x71, 0x75, 0, 0);
        return 0;
    }
    if (ctx->state == 0 || ctx->state_size < method->ctx_size) {
        if (ctx->state != 0) {
            func_L39_004BEF28(ctx->state);
        }
        ctx->state = func_L39_004BEED8(method->ctx_size);
        if (ctx->state == 0) {
            func_L39_004BC6C8(6, 0x71, 0x21, 0, 0);
            return 0;
        }
        func_0011D534(ctx->state, 0, method->ctx_size);
    }
    ctx->state_size = method->ctx_size;
    if (method->setup != 0) {
        method->setup(ctx->state, method->setup_arg);
    }
    method->init(ctx->state);
    return 1;
}
/* localdecomp:end func_L39_004DD690 */
