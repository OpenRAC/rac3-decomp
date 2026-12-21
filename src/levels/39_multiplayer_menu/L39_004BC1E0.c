#include "common.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 D_L39_00443444[];
extern s32 D_L39_00443448[];
extern s32 D_L39_0044344C[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC1E0 */
extern s32 D_L39_00443444[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_init: Initialize context for store, cert and chain. Return the method
 * result when present and queue an error otherwise. */
s32 func_L39_004BC1E0(void *context, void *store, void *cert, void *chain) {
    if (D_L39_00443444[0] != 0) {
        return ((s32 (*)(void *, void *, void *, void *))D_L39_00443444[0])(context, store, cert, chain);
    }
    func_L39_004BC6C8(26, 143, 14, 0, 0);
}
/* localdecomp:end func_L39_004BC1E0 */

/* localdecomp:start func_L39_004BC228 */
extern s32 D_L39_00443448[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_free: Release the verification context through the registered method or
 * report a missing hook. */
void func_L39_004BC228(void *context) {
    if (D_L39_00443448[0] != 0) {
        ((void (*)(void *))D_L39_00443448[0])(context);
    } else {
        func_L39_004BC6C8(26, 152, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC228 */

/* localdecomp:start func_L39_004BC270 */
extern s32 D_L39_0044344C[];
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_cleanup: Clear verification state in context before release or report a
 * missing hook. */
void func_L39_004BC270(void *context) {
    if (D_L39_0044344C[0] != 0) {
        ((void (*)(void *))D_L39_0044344C[0])(context);
    } else {
        func_L39_004BC6C8(26, 137, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC270 */
