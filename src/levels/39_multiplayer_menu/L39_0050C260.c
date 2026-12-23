#include "common.h"

/* localdecomp:start func_L39_0050C260 */
typedef struct { void *digest; u8 pad4[4]; s32 data_size; void *data; } S_0050C260;
typedef struct { u8 pad0[0x38]; s32 data_size; } P_0050C260;
extern void func_0011D534(void *, s32, s32);
extern void func_L39_004BEF28(void *);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* Attaches a digest to a context: clears and, when the size differs, frees the old per-digest
   data block, allocates a new one of the digest's data size (+0x38) and clears it, and stores
   the digest and the size. Returns 1, or 0 when out of memory (ERR reason 0x21). Parameters: ctx
   the context, md the digest. */
s32 func_L39_0050C260(S_0050C260 *ctx, P_0050C260 *md) {
    if (ctx->digest != 0) {
        func_0011D534(ctx->data, 0, ctx->data_size);
        if (ctx->data_size != md->data_size) {
            func_L39_004BEF28(ctx->data);
            ctx->data = 0;
            ctx->data_size = 0;
        }
    }
    if (md != 0 && ctx->data == 0) {
        if ((ctx->data = func_L39_004BEED8(md->data_size)) == 0) {
            func_L39_004BC6C8(6, 0x76, 0x21, 0, 0);
            return 0;
        }
    }
    ctx->digest = md;
    if (md != 0) {
        ctx->data_size = md->data_size;
    }
    if (ctx->data_size > 0) {
        func_0011D534(ctx->data, 0, ctx->data_size);
    }
    return 1;
}
/* localdecomp:end func_L39_0050C260 */

/* localdecomp:start func_L39_0050C338 */
void func_L39_005161F8(void *);
s32 func_L39_00516008();
s32 func_L39_00516228(u8 *, s32);
void func_L39_00516570(void *);
s32 func_L39_00516238(void *, void *);
s32 func_L39_005165D0(void *, s32, s32, s32);
s32 func_L39_00516E78(void *, s32);
void func_L39_005164E8(void *);

/* pem_like_decode_run: Runs a decoder over a data source: it sets up a local state (or uses the given one), optionally applies a first step (arg1), then runs the main step with three arguments and, when that succeeds, the finishing step with arg2. The local state is released at the end. Returns 0 or the failing step's result.
 * Parameters: arg0 an optional state, arg1 the first step argument, arg2 the final argument, arg3 to arg5 the main step arguments. */
s32 func_L39_0050C338(void *state, void *step_a, s32 final_arg, s32 p1, s32 p2, s32 p3) {
    u8 local_state[0xF0] __attribute__((aligned(8)));
    void *st;
    s32 result;

    if (state == 0) {
        func_L39_005161F8(local_state);
        func_L39_00516228(local_state, (s32)func_L39_00516008);
        st = local_state;
    } else {
        func_L39_00516570(state);
        st = state;
    }
    if (step_a == 0 || (result = func_L39_00516238(st, step_a)) == 0) {
        result = func_L39_005165D0(st, p1, p2, p3);
        if (result == 0) {
            result = func_L39_00516E78(st, final_arg);
        }
    }
    if (state == 0) {
        func_L39_005164E8(local_state);
    }
    return result;
}
/* localdecomp:end func_L39_0050C338 */
