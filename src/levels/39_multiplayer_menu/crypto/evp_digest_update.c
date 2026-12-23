#include "common.h"

/* declared by functions of L39_004DB038.c, which this file was cut from */
extern s32 func_L39_004BC6C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* localdecomp:start func_L39_004DD778 */
typedef struct {
    char _p0[0x10];
    void (*update)(s32 arg0, s32 arg1, unsigned long arg2);
} DigestMethod_004DD778;
typedef struct {
    DigestMethod_004DD778 *method;
    char _p4[0xC - 0x4];
    s32 state;
} DigestContext_004DD778;

/* from rac4-decomp's func_L00_00519578 */
/* evp_digest_update: Pass length bytes of data to the active digest method of ctx. */
void func_L39_004DD778(DigestContext_004DD778 *ctx, s32 data, u32 length) {
    ctx->method->update(ctx->state, data, length);
}
/* localdecomp:end func_L39_004DD778 */
