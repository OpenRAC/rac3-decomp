#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003D61D8 */
typedef struct { s32 id; s32 pad[5]; } AmmoPickupRow;
extern AmmoPickupRow mp_ammo_pickup_table[];
/* mp_class_table_find: Finds the row of the multiplayer class table (`mp_ammo_pickup_table`, 24-byte rows, ended by id -1) for a moby class id.
 * @param id the moby class id.
 * @return the row, or 0 when the class has none.
 */
AmmoPickupRow *mp_class_table_find(s32 id) {
    AmmoPickupRow *row = 0;
    s32 i;
    for (i = 0; mp_ammo_pickup_table[i].id != -1; i++) {
        if (mp_ammo_pickup_table[i].id == id) {
            row = &mp_ammo_pickup_table[i];
            break;
        }
    }
    return row;
}
/* localdecomp:end func_L40_003D61D8 */
