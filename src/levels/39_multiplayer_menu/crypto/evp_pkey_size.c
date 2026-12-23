#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E0ED0 */
s32 dsa_method_size(s32);
s32 rsa_size(s32);

/* evp_pkey_size: Return the RSA or DSA signature size in bytes or zero for a missing or
 * unsupported key. */
s32 evp_pkey_size(void *key) {
    s32 type;

    if (key != 0) {
        type = (*(s32 *)key);
        if (type == 6) {
            return rsa_size((*(s32 *)((u8 *)key + 0xC)));
        }
        if (type == 0x74) {
            return dsa_method_size((*(s32 *)((u8 *)key + 0xC)));
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004E0ED0 */
