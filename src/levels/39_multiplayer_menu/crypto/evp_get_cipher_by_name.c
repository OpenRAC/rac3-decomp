#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004DEB50 */
const char *OBJ_NAME_get(s32, s32);
/* evp_get_cipher_by_name: Look up name in the type 2 registry for ciphers. */
void evp_get_cipher_by_name(s32 name) {
    OBJ_NAME_get(name, 2);
}
/* localdecomp:end func_L39_004DEB50 */
