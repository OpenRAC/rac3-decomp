#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_name_free_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BBE28 */
/* method-table call with the "no method" error (siblings: `ssl_dispatch_cert_verify`); sibling call j func_004BC6C8 = ee-gcc 2.9 library code */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_name_free: Release an X.509 name through its registered method or report a
 * missing hook. */
void ssl_dispatch_name_free(void) {
    if (ssl_name_free_hook[0] != 0) {
        ((void (*)(void))ssl_name_free_hook[0])();
    } else {
        ERR_put_error(26, 124, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BBE28 */
