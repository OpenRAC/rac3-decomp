#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_00406A30 */
typedef struct { u8 p0[0xAA]; s16 class_id; u8 pad[0x100 - 0xAC]; } FindClassMoby;
extern FindClassMoby *moby_array;
extern FindClassMoby *moby_array_end;

/* Returns the first moby of the given class in the level's moby array, or 0 if there is none. */
FindClassMoby *moby_find_class(s32 class_id) {
    FindClassMoby *moby;
    for (moby = moby_array; moby < moby_array_end; moby++) {
        if (moby->class_id == class_id) return moby;
    }
    return 0;
}
/* localdecomp:end func_L08_00406A30 */
