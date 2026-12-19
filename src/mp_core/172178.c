#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00172178(ClientInfo *);
/* --- end of declarations from other files --- */

extern SessionApi D_001D86A0;
extern ObjectSlot *func_0016F110(u32);

/* localdecomp:start func_00172178 */
void func_00172178(ClientInfo *range) {
    s32 i;
    u32 j;
    s8 *flag;
    ObjectSlot *entry;

    if (range != 0) {
        if ((s32)range->objectBase < 0x1000) {
            i = 0;
            while (i < (s32)range->objectCount) {
                u32 offset = (u32)i + range->objectBase + 0x110U;
                flag = (s8 *)&D_001D86A0 + offset;
                if (*flag == 0)
                    *flag = 1;
                ++i;
            }
        }

        if (range->streamBase >= 0x800U) {
            return;
        }

        j = 0;
        while (j < range->streamCount) {
            entry = func_0016F110(j + range->streamBase);
            if (entry != 0)
                entry->state = 1;
            ++j;
        }
    }
}
/* localdecomp:end func_00172178 */
