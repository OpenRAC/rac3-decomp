#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 (*ssl_store_ex_index_hook[])(void);
extern s32 (*ssl_store_ex_cleanup_hook[])(void);
extern s32 (*ssl_key_check_hook[])(void);
extern s32 (*ssl_custom_verify_hook[])(void);
extern s32 (*ssl_chain_verify_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* localdecomp:start func_L39_004BC2B8 */
__asm__(".extern D_L39_00443450, 16");
extern s32 (*ssl_store_ex_index_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F80B8 */
/* ssl_dispatch_store_ex_index: Return a new verification context extension index or -1 if no
 * method is registered. */
s32 ssl_dispatch_store_ex_index(void) {
 if (ssl_store_ex_index_hook[0] != 0) { return ssl_store_ex_index_hook[0](); }
 ERR_put_error(26, 102, 14, 0, 0);
 return -1;
}
/* localdecomp:end func_L39_004BC2B8 */

/* localdecomp:start func_L39_004BC300 */
__asm__(".extern D_L39_00443454, 16");
extern s32 (*ssl_store_ex_cleanup_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F8100 */
/* ssl_dispatch_cert_cleanup: Invoke the certificate cleanup hook during SSL shutdown. Return its
 * result or zero. */
s32 ssl_dispatch_cert_cleanup(void) {
    if (ssl_store_ex_cleanup_hook[0] != 0) {
        return ssl_store_ex_cleanup_hook[0]();
    }
    ERR_put_error(26, 138, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC300 */

/* localdecomp:start func_L39_004BC348 */
__asm__(".extern D_L39_00443474, 16");
extern s32 (*ssl_custom_verify_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F8148 */
/* ssl_dispatch_custom_verify: Return the application verifier result for the peer chain or zero
 * without a method. */
s32 ssl_dispatch_custom_verify(void) {
    if (ssl_custom_verify_hook[0] != 0) {
        return ssl_custom_verify_hook[0]();
    }
    ERR_put_error(26, 111, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC348 */

/* localdecomp:start func_L39_004BC390 */
__asm__(".extern D_L39_00443478, 16");
extern s32 (*ssl_chain_verify_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F8190 */
/* ssl_dispatch_chain_verify: Return the store verifier result for the peer chain or zero without
 * a method. */
s32 ssl_dispatch_chain_verify(void) {
 if (ssl_chain_verify_hook[0] != 0) { return ssl_chain_verify_hook[0](); }
 ERR_put_error(26, 100, 14, 0, 0);
 return 0;
}
/* localdecomp:end func_L39_004BC390 */

/* localdecomp:start func_L39_004BC3D8 */
__asm__(".extern D_L39_0044347C, 16");
extern s32 (*ssl_key_check_hook[])(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* from rac4-decomp's func_L00_004F81D8 */
/* ssl_dispatch_key_check: Return the registered private key check result or zero without a
 * method. */
s32 ssl_dispatch_key_check(void) {
    if (ssl_key_check_hook[0] != 0) {
        return ssl_key_check_hook[0]();
    }
    ERR_put_error(26, 109, 14, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004BC3D8 */
