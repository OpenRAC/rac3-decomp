#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad_00[0x44];
    u32 first;
    u8 pad_48[4];
    u32 second;
} SearchKey;
extern void func_00162EB0(DmeService *, u32, s32, u32 *, u32 *);

/* localdecomp:start func_001645D0 */
s32 func_001645D0(DmeService *list, const SearchKey *key, s32 *index) {
    u32 first, second;
    u32 i;

    *index = -2;
    if (!list) {
        return 2;
    }

    i = 0;
    while (i < list->count) {
        s32 found = 0;
        func_00162EB0(list, i, 0, &first, &second);
        func_00162EB0(list, i, 1, &first, &second);
        if (first == key->first && second == key->second)
            found = 1;
        if (found) {
            *index = i;
            return 0;
        }
        ++i;
    }
    return 0;
}
/* localdecomp:end func_001645D0 */
