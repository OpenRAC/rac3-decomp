#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C3278 */
s32 ssl_register_algorithms();
s32 ssl_clear_algorithm_flags(void);
s32 ssl_register_time_methods(void);
s32 ssl_register_method_ranges_once();
s32 ssl_register_x509_methods();
s32 crypto_set_random_method(s32);
void *crypto_random_default(s32);

/* ssl_library_init: Register algorithms, certificate methods and random services for the SSL
 * library. Return 1. */
s32 ssl_library_init(void) {
    ssl_clear_algorithm_flags();
    ssl_register_algorithms();
    ssl_register_x509_methods();
    ssl_register_method_ranges_once();
    crypto_set_random_method(crypto_random_default(0));
    ssl_register_time_methods();
    return 1;
}
/* localdecomp:end func_L39_004C3278 */
