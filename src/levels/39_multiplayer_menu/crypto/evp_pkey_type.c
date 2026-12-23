#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E1160 */
/* evp_pkey_type: Map type and its aliases to the RSA, DSA or DH base ID. Return zero for unknown
 * types. */
s32 evp_pkey_type(s32 type) {
    switch (type) {
    case 6:
    case 0x13:
        return 6;
    case 0x42:
    case 0x43:
    case 0x46:
    case 0x71:
    case 0x74:
        return 0x74;
    case 0x1C:
        return 0x1C;
    default:
        return 0;
    }
}
/* localdecomp:end func_L39_004E1160 */
