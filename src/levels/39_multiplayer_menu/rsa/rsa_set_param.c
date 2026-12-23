#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EA570 */
/* m2c3 */
s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32); /* extern */

/* rsa_set_param: Copy length bytes of data into RSA parameter id, replacing any earlier entry.
 * Return 1 on success or zero on error. */
s32 rsa_set_param(void *rsa, s32 id, s32 data, s32 length) {
    return crypto_attrs_set((*(s32 *)((u8 *)(rsa) + 4)), 0x10, id, 0, data, length, 0x12) == 0;
}
/* localdecomp:end func_L39_004EA570 */
