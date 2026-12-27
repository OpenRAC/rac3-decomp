#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0053D8C8 */
typedef struct {
    s32 class_id;
    s32 update;
    s32 think;
    s32 create;
} NetClassRow;

extern NetClassRow net_class_table[];

/*
 * Registers a class's network callbacks (update, think, create) in the first free row of the
 * 10-row class table `net_class_table` (struct NetClassRow).
 * @return 2 when the class is already there, -1 when the table is full, else 1.
 */
s32 net_class_register(s32 class_id, s32 update, s32 think, s32 create)
{
    s32 i;
    s32 slot = -1;

    for (i = 0; i < 10; i++) {
        if (net_class_table[i].class_id == class_id) {
            return 2;
        }
        if (slot == -1 && net_class_table[i].class_id == 0) {
            slot = i;
        }
    }
    if (slot == -1) {
        return -1;
    }
    net_class_table[slot].class_id = class_id;
    net_class_table[slot].create = create;
    net_class_table[slot].think = think;
    net_class_table[slot].update = update;
    return 1;
}
/* localdecomp:end func_L40_0053D8C8 */
