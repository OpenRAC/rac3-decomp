#include "common.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_00504A58 */
typedef struct {
    u8 pad[0x1C];
    s32 f1C;
} S_00504A58_B;

typedef struct {
    S_00504A58_B *f0;
    u8 pad4[0x74 - 0x4];
    s32 f74;
    void *f78;
    u8 pad7C[0x80 - 0x7C];
    s32 f80;
    u8 pad84[0x88 - 0x84];
    s64 f88;
} S_00504A58;

extern void *func_0011D534(void *, s32, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

/* evp_ctx_set_cipher: Attaches a cipher to a context: clears and, when the size differs, frees the old per-cipher data block, allocates a new one of the cipher's context size (+0x1C) and clears it, stores the cipher, and resets the counters at +0x80 and +0x88. Returns 1, or 0 when out of memory (ERR reason 0x21).
 * Parameters: arg0 the context, arg1 the cipher. */
s32 func_L39_00504A58(S_00504A58 *ctx, S_00504A58_B *cipher) {
    if (ctx->f0 != 0) {
        if (ctx->f78 != 0) {
            func_0011D534(ctx->f78, 0, ctx->f74);
        }
        if (cipher == 0 || ctx->f74 != cipher->f1C) {
            func_L39_004BEF28(ctx->f78);
            ctx->f78 = 0;
        }
    }
    if (cipher != 0 && ctx->f78 == 0 && cipher->f1C > 0) {
        ctx->f78 = func_L39_004BEED8(cipher->f1C);
        if (ctx->f78 == 0) {
            func_L39_004BC6C8(6, 0x6E, 0x21, 0, 0);
            return 0;
        }
    }
    if (cipher != 0) {
        ctx->f74 = cipher->f1C;
        if (cipher->f1C > 0) {
            func_0011D534(ctx->f78, 0, cipher->f1C);
        }
        ctx->f0 = cipher;
    }
    ctx->f80 = 0;
    ctx->f88 = 0;
    return 1;
}
/* localdecomp:end func_L39_00504A58 */
