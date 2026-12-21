#include "common.h"

/* localdecomp:start func_L39_005088D0 */
extern u8 D_L39_0046F010[];

/* alg_count_matching_items: Counts the entries of a null-terminated item list whose type equals key, up to the first entry of type D_L39_0046F010, and returns that count plus the position plus 2. Returns 0 when none match or when the last item of arr is of the terminating type; *out receives the length of arr.
 * Parameters: list the item list, arr a second item list (or 0), key the wanted type, out receives a length. */
s32 func_L39_005088D0(void ***items, void ***other, void *wanted, s32 *out_len) {
    s32 i;
    s32 matches;
    void *type;

    i = 0;
    matches = 0;
    for (; *items != 0; items++, i++) {
        type = **items;
        if (type == wanted) {
            matches++;
        }
        if (type == D_L39_0046F010) {
            break;
        }
    }
    if (matches == 0) {
        return 0;
    }
    matches += i + 2;
    i = 0;
    if (other != 0) {
        for (; other[i] != 0; i++) {
        }
        if (*other[i - 1] == D_L39_0046F010) {
            return 0;
        }
    }
    *out_len = i;
    return matches;
}
/* localdecomp:end func_L39_005088D0 */
