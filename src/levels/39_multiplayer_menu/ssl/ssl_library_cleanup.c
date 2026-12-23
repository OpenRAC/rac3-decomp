#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C33C8 */
void evp_cleanup(void);
void *crypto_get_random_method(void);
void crypto_random_cleanup(s32);
void OBJ_NAME_cleanup(s32);
void obj_cleanup(void);
s32 ssl_dispatch_cert_cleanup(void);
s32 ssl_clear_algorithm_flags(void);
void err_remove_state(s32);
void err_free_strings(void);

/* ssl_library_cleanup: Release SSL algorithm names, random services, certificate hooks and error
 * state. Return 1. */
s32 ssl_library_cleanup(void) {
    evp_cleanup();
    crypto_random_cleanup(crypto_get_random_method());
    OBJ_NAME_cleanup(-1);
    obj_cleanup();
    ssl_dispatch_cert_cleanup();
    ssl_clear_algorithm_flags();
    err_remove_state(0);
    err_free_strings();
    return 1;
}
/* localdecomp:end func_L39_004C33C8 */
