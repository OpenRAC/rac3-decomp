#include "common.h"

/* localdecomp:start func_L40_003D61D8 */
typedef struct { s32 id; s32 pad[5]; } Ent_003D6040;
extern Ent_003D6040 D_L40_003A0F60[];
/* mp_class_table_find: Finds the row of the multiplayer class table (D_L40_003A0F60, 24-byte rows, ended by id -1) for a moby class id.
 * @param id the moby class id.
 * @return the row, or 0 when the class has none.
 */
Ent_003D6040 *func_L40_003D61D8(s32 id) {
    Ent_003D6040 *row = 0;
    s32 i;
    for (i = 0; D_L40_003A0F60[i].id != -1; i++) {
        if (D_L40_003A0F60[i].id == id) {
            row = &D_L40_003A0F60[i];
            break;
        }
    }
    return row;
}
/* localdecomp:end func_L40_003D61D8 */
