#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_store_ctx_init_hook[];
extern s32 ssl_store_ctx_free_hook[];
extern s32 ssl_store_ctx_cleanup_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC1E0 */
extern s32 ssl_store_ctx_init_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_init: Initialize context for store, cert and chain. Return the method
 * result when present and queue an error otherwise. */
s32 ssl_dispatch_store_ctx_init(void *context, void *store, void *cert, void *chain) {
    if (ssl_store_ctx_init_hook[0] != 0) {
        return ((s32 (*)(void *, void *, void *, void *))ssl_store_ctx_init_hook[0])(context, store, cert, chain);
    }
    ERR_put_error(26, 143, 14, 0, 0);
}
/* localdecomp:end func_L39_004BC1E0 */

/* localdecomp:start func_L39_004BC228 */
extern s32 ssl_store_ctx_free_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_free: Release the verification context through the registered method or
 * report a missing hook. */
void ssl_dispatch_store_ctx_free(void *context) {
    if (ssl_store_ctx_free_hook[0] != 0) {
        ((void (*)(void *))ssl_store_ctx_free_hook[0])(context);
    } else {
        ERR_put_error(26, 152, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC228 */

/* localdecomp:start func_L39_004BC270 */
extern s32 ssl_store_ctx_cleanup_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_store_ctx_cleanup: Clear verification state in context before release or report a
 * missing hook. */
void ssl_dispatch_store_ctx_cleanup(void *context) {
    if (ssl_store_ctx_cleanup_hook[0] != 0) {
        ((void (*)(void *))ssl_store_ctx_cleanup_hook[0])(context);
    } else {
        ERR_put_error(26, 137, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC270 */
