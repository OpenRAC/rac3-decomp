#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_key_free_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC420 */
extern s32 ssl_key_free_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_key_free: Release key through the registered method or report a missing hook. */
void ssl_dispatch_key_free(void *key) {
    if (ssl_key_free_hook[0] != 0) {
        ((void (*)(void *))ssl_key_free_hook[0])(key);
    } else {
        ERR_put_error(26, 134, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC420 */
