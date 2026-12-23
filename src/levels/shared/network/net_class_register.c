#include "common.h"

/* localdecomp:start func_L40_0053D8C8 */
typedef struct {
    s32 id;
    s32 x4;
    s32 x8;
    s32 xC;
} Entry_0053B018;

extern Entry_0053B018 D_L40_00340030[];

/* net_class_register: registers a class's network callbacks (update, think, create) in the first free row of the 10-row class table D_L40_00340030 (struct NetClassRow).
 * @return 2 when the class is already there, -1 when the table is full, else 1 */
s32 func_L40_0053D8C8(s32 class_id, s32 update, s32 think, s32 create)
{
    s32 i;
    s32 slot = -1;

    for (i = 0; i < 10; i++) {
        if (D_L40_00340030[i].id == class_id) {
            return 2;
        }
        if (slot == -1 && D_L40_00340030[i].id == 0) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    D_L40_00340030[slot].id = class_id;
    D_L40_00340030[slot].xC = create;
    D_L40_00340030[slot].x8 = think;
    D_L40_00340030[slot].x4 = update;
    return 1;
}
/* localdecomp:end func_L40_0053D8C8 */
