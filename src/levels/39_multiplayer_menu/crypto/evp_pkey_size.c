#include "common.h"

/* localdecomp:start func_L39_004E0ED0 */
s32 func_L39_004DD858(s32);
s32 func_L39_004EA5A8(s32);

/* evp_pkey_size: Return the RSA or DSA signature size in bytes or zero for a missing or
 * unsupported key. */
s32 func_L39_004E0ED0(void *key) {
    s32 type;

    if (key != 0) {
        type = (*(s32 *)key);
        if (type == 6) {
            return func_L39_004EA5A8((*(s32 *)((u8 *)key + 0xC)));
        }
        if (type == 0x74) {
            return func_L39_004DD858((*(s32 *)((u8 *)key + 0xC)));
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004E0ED0 */
