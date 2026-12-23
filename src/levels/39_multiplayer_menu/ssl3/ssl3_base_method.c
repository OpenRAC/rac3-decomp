#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004C2458 */
extern u8 ssl3_common_methods[];

/* ssl3_base_method: Return the shared method table used to initialize the SSLv3 client. */
void *ssl3_base_method(void) {
    return ssl3_common_methods;
}
/* localdecomp:end func_L39_004C2458 */
