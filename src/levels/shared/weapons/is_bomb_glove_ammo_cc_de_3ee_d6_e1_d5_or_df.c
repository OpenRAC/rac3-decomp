#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003445B8 */
/* Returns 1 when the moby's class is one of the eight vid-comic platform classes, else 0. */
s32 moby_is_vidcomic_platform(struct Moby *moby) {
    s16 class_id = moby->oclass;
    if (class_id == 5559 || class_id == 5957 || class_id == 6583 || class_id == 6585 || class_id == 6698 || class_id == 6893 || class_id == 6895 || class_id == 6934) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L30_003445B8 */
