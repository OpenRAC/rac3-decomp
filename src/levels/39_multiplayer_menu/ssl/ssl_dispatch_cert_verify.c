#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_cert_verify_hook[])(void);
extern s32 (*ssl_cert_encode_hook[])(void);
extern s32 (*ssl_cert_decode_hook[])(void);

/* localdecomp:start func_L39_004BBBE8 */
__asm__(".extern D_L39_004433C8, 16");
extern s32 (*ssl_cert_verify_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F79E8 */
/* ssl_dispatch_cert_verify: Return the certificate signature verification result or zero if the
 * method is missing. */
s32 ssl_dispatch_cert_verify(void) {
    if (ssl_cert_verify_hook[0] != 0) {
        return ssl_cert_verify_hook[0]();
    }
    ERR_put_error(26, 150, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBBE8 */

/* localdecomp:start func_L39_004BBC30 */
__asm__(".extern D_L39_004433D0, 16");
extern s32 (*ssl_cert_encode_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* ssl_dispatch_cert_encode: Return the registered DER certificate encoder's byte count or zero
 * if unavailable. */
s32 ssl_dispatch_cert_encode(void) {
    if (ssl_cert_encode_hook[0] != 0) {
        return ssl_cert_encode_hook[0]();
    }
    ERR_put_error(26, 106, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBC30 */

/* localdecomp:start func_L39_004BBC78 */
__asm__(".extern D_L39_004433D4, 16");
extern s32 (*ssl_cert_decode_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7A78 */
/* ssl_dispatch_cert_decode: Return the certificate decoded by the registered DER reader or null
 * if unavailable. */
s32 ssl_dispatch_cert_decode(void) {
 if (ssl_cert_decode_hook[0] != 0) { return ssl_cert_decode_hook[0](); }
 ERR_put_error(26, 105, 14, 0, 0);
 return 0;
}
/* localdecomp:end func_L39_004BBC78 */
