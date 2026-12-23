#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E2398 */
/* crypto_id_not_listed: Scan count entries of list for key. Return zero for a match and 1 if
 * absent. */
s32 crypto_id_not_listed(s32 key, s32 count, s32 *list) {
    s32 i = 0;
    if (count > 0) {
        do {
            if (key == *list++) return 0;
        } while (++i < count);
    }
    return 1;
}
/* localdecomp:end func_L39_004E2398 */

/* localdecomp:start func_L39_004E23D8 */
/* crypto_normalize_id: Return id with each nibble reduced to three bits and an empty top tag
 * replaced by 5. */
s32 crypto_normalize_id(s32 id) {
    s32 i;
    s32 tag;
    s32 normalized = 0;
    s32 high = (id >> 28) & 0xF;

    if (high & 7) {
        tag = high % 8;
    } else {
        tag = 5;
    }
    for (i = 0; i < 7; i++) {
        normalized |= ((id >> (i * 4)) & 7) << (i * 4);
    }
    return (normalized & 0x0FFFFFFF) | (tag << 28);
}
/* localdecomp:end func_L39_004E23D8 */
