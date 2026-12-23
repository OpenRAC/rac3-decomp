#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_cert_retain_hook[];
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BBCC0 */
/* method-table call with the "no method" error (siblings: `ssl_dispatch_cert_verify`); sibling call j func_004BC6C8 = ee-gcc 2.9 library code */
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_cert_retain: Invoke the certificate reference increment hook. Queue an error if
 * missing. */
void ssl_dispatch_cert_retain(void) {
    if (ssl_cert_retain_hook[0] != 0) {
        ((void (*)(void))ssl_cert_retain_hook[0])();
    } else {
        ERR_put_error(26, 136, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BBCC0 */
