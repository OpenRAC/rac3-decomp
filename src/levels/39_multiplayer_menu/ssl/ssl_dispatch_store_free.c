#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* declared by functions of L39_004BBE70.c, which this file was cut from */

/* localdecomp:start func_L39_004BC0D8 */
extern s32 ssl_store_free_hook[];

/* Release store through its registered method or record a missing hook. */
void ssl_dispatch_store_free(void *store) {
    if (ssl_store_free_hook[0] != 0) {
        ((void (*)(void *))ssl_store_free_hook[0])(store);
    } else {
        ERR_put_error(26, 146, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BC0D8 */
