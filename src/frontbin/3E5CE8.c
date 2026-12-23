#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E58A8.c's earlier functions */
extern s32 func_003E6378();
extern s32 func_003E7118();

extern s32 D_001D96D0[];
extern s32 func_003E7118();
extern void func_003E7108();
/* localdecomp:start func_003E5CE8 */
extern s32 func_003E6378();
/* Puts the element with id a2 into empty root slot a1 (below 35) of the page and takes a
   reference, if the element passes the type test against D_001D96D0. Returns 1 on success. */
s32 func_003E5CE8(s32 *page, u32 slot, s32 id) {
    s32 *entry;
    s32 *element;
    s32 *root;
    if (slot < 0x23) {
        if (*(s32 *)(slot * 4 + *page + 0x50) == 0) {
            element = (s32 *)func_003E6378(page, id);
            if (element != 0 && ((s32 (*)())(*(s32 *)(element[2] + 0x10)))(element, D_001D96D0[0]) != 0) root = element; else root = 0;
            if (root != 0) {
                entry = (s32 *)(slot * 4 + *page); entry += 0x14;
                if (*entry != 0) func_003E7118(*entry);
                *entry = (s32)root;
                func_003E7108(root);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003E5CE8 */
