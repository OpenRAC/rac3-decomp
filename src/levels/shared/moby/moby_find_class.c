#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_00406A30 */
extern struct Moby *moby_array;
extern struct Moby *moby_array_end;

/* Returns the first moby of the given class in the level's moby array, or 0 if there is none. */
struct Moby *moby_find_class(s32 class_id) {
    struct Moby *moby;
    for (moby = moby_array; moby < moby_array_end; moby++) {
        if (moby->oclass == class_id) return moby;
    }
    return 0;
}
/* localdecomp:end func_L08_00406A30 */
