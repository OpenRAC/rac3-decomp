#include "common.h"

/* localdecomp:start func_L08_00406A30 */
typedef struct { u8 p0[0xAA]; s16 class_id; u8 pad[0x100 - 0xAC]; } M_403828;
extern M_403828 *D_L08_001DF21C;
extern M_403828 *D_L08_001DF224;

/* Returns the first moby of the given class in the level's moby array, or 0 if there is none. */
M_403828 *func_L08_00406A30(s32 class_id) {
    M_403828 *moby;
    for (moby = D_L08_001DF21C; moby < D_L08_001DF224; moby++) {
        if (moby->class_id == class_id) return moby;
    }
    return 0;
}
/* localdecomp:end func_L08_00406A30 */
