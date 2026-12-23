#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 ssl_cert_free_hook[];

/* localdecomp:start func_L39_004BBBA0 */
/* method-table call with the "no method" error (siblings: `ssl_dispatch_cert_verify`); sibling call j func_004BC6C8 = ee-gcc 2.9 library code */
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_cert_free: Invoke the registered certificate release method. Report a missing
 * method on the error queue. */
void ssl_dispatch_cert_free(void) {
    if (ssl_cert_free_hook[0] != 0) {
        ((void (*)(void))ssl_cert_free_hook[0])();
    } else {
        ERR_put_error(26, 112, 14, 0, 0);
    }
}
/* localdecomp:end func_L39_004BBBA0 */
