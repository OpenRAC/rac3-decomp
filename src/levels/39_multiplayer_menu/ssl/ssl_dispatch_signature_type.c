#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_signature_type_hook[])(void);
extern s32 (*ssl_issuer_hook[])(void);
extern s32 (*ssl_subject_hook[])(void);
extern s32 (*ssl_public_key_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BBD08 */
__asm__(".extern D_L39_004433DC, 16");
extern s32 (*ssl_signature_type_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7B08 */
/* ssl_dispatch_signature_type: Return the certificate signature key type or zero when the method
 * is missing. */
s32 ssl_dispatch_signature_type(void) {
    if (ssl_signature_type_hook[0] != 0) {
        return ssl_signature_type_hook[0]();
    }
    ERR_put_error(26, 119, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBD08 */

/* localdecomp:start func_L39_004BBD50 */
__asm__(".extern D_L39_004433E4, 16");
extern s32 (*ssl_issuer_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7B50 */
/* ssl_dispatch_issuer: Return the certificate issuer name through the method table or null if
 * unavailable. */
s32 ssl_dispatch_issuer(void) {
    if (ssl_issuer_hook[0] != 0) {
        return ssl_issuer_hook[0]();
    }
    ERR_put_error(26, 114, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBD50 */

/* localdecomp:start func_L39_004BBD98 */
__asm__(".extern D_L39_004433E8, 16");
extern s32 (*ssl_subject_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7B98 */
/* ssl_dispatch_subject: Return the certificate subject name through the method table or null if
 * unavailable. */
s32 ssl_dispatch_subject(void) {
    if (ssl_subject_hook[0] != 0) {
        return ssl_subject_hook[0]();
    }
    ERR_put_error(26, 120, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBD98 */

/* localdecomp:start func_L39_004BBDE0 */
__asm__(".extern D_L39_004433EC, 16");
extern s32 (*ssl_public_key_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F7BE0 */
/* ssl_dispatch_public_key: Return the certificate public key through the method table or null if
 * unavailable. */
s32 ssl_dispatch_public_key(void) {
    if (ssl_public_key_hook[0] != 0) {
        return ssl_public_key_hook[0]();
    }
    ERR_put_error(26, 117, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BBDE0 */
