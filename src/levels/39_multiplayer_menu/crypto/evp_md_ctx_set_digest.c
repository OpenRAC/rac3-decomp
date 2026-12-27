#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_0050C260 */
typedef struct {
    /* 0x00 */ void *digest;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ s32 data_size;
    /* 0x0C */ void *data;
} EvpMdCtx;
typedef struct {
    /* 0x00 */ u8 pad0[0x38];
    /* 0x38 */ s32 data_size;
} EvpMd;
extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *);
extern void *CRYPTO_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/*
 * Attaches a digest to a context: clears and, when the size differs, frees the old per-digest data
 * block, allocates a new one of the digest's data size and clears it, and stores the digest and
 * the size. Returns 1, or 0 when out of memory (ERR reason 0x21). Parameters: ctx the context, md
 * the digest.
 */
s32 evp_md_ctx_set_digest(EvpMdCtx *ctx, EvpMd *md) {
    if (ctx->digest != 0) {
        mp_memset(ctx->data, 0, ctx->data_size);
        if (ctx->data_size != md->data_size) {
            CRYPTO_free(ctx->data);
            ctx->data = 0;
            ctx->data_size = 0;
        }
    }
    if (md != 0 && ctx->data == 0) {
        if ((ctx->data = CRYPTO_malloc(md->data_size)) == 0) {
            ERR_put_error(6, 0x76, 0x21, 0, 0);
            return 0;
        }
    }
    ctx->digest = md;
    if (md != 0) {
        ctx->data_size = md->data_size;
    }
    if (ctx->data_size > 0) {
        mp_memset(ctx->data, 0, ctx->data_size);
    }
    return 1;
}
/* localdecomp:end func_L39_0050C260 */

/* localdecomp:start func_L39_0050C338 */
void script_vm_init_default(void *);
s32 script_query_node();
s32 script_vm_set_field_C8(u8 *, s32);
void script_vm_reset(void *);
s32 script_vm_load_program(void *, void *);
s32 script_vm_step_table(void *, s32, s32, s32);
s32 script_vm_run(void *, s32);
void script_vm_free(void *);

/*
 * Runs a decoder over a data source: it sets up a local state (or uses the given one), optionally
 * applies a first step (arg1), then runs the main step with three arguments and, when that
 * succeeds, the finishing step with arg2. The local state is released at the end. Returns 0 or the
 * failing step's result. Parameters: arg0 an optional state, arg1 the first step argument, arg2
 * the final argument, arg3 to arg5 the main step arguments.
 */
s32 pem_like_decode_run(void *state, void *step_a, s32 final_arg, s32 p1, s32 p2, s32 p3) {
    u8 local_state[0xF0] __attribute__((aligned(8)));
    void *st;
    s32 result;

    if (state == 0) {
        script_vm_init_default(local_state);
        script_vm_set_field_C8(local_state, (s32)script_query_node);
        st = local_state;
    } else {
        script_vm_reset(state);
        st = state;
    }
    if (step_a == 0 || (result = script_vm_load_program(st, step_a)) == 0) {
        result = script_vm_step_table(st, p1, p2, p3);
        if (result == 0) {
            result = script_vm_run(st, final_arg);
        }
    }
    if (state == 0) {
        script_vm_free(local_state);
    }
    return result;
}
/* localdecomp:end func_L39_0050C338 */
