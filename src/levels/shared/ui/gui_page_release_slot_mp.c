#include "common.h"

/* localdecomp:start func_L39_0060F298 */
extern s32 func_003E7118();
extern s32 func_003E5BD0();
extern s32 func_003E6518(s32);
extern s32 func_003E6EA0();
/* Releases the object in root slot idx (0 to 34) of the GUI page, clears the slot and runs the
   page's element sweep 16 times. Returns 1, or 0 for a slot out of range. */
s32 func_L39_0060F298(s32 *page, u32 slot) {
    s32 *entry;
    s32 i;
    if (slot < 0x23) {
        entry = (s32 *)((u8 *)(slot * 4) + *page);
        entry += 0x14;
        if (*entry) func_003E7118(*entry);
        *entry = 0;
        for (i = 15; i >= 0; i--) {
            func_003E6EA0(func_003E6518(func_003E5BD0(page)));
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0060F298 */
