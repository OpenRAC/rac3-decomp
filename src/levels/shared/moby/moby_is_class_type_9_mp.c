#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_005B8928 */
extern u8 *mp_moby_instances;
extern u8 *mp_moby_instances_last;

/* Returns 1 if obj is a pointer inside the moby table and its class has type 9 (byte +0x46). */
s32 moby_is_class_type_9_mp(struct Moby *moby)
{
    struct MobyClass *moby_class;
    u8 class_type;

    if (moby != 0) {
        goto check;
    }
fail:
    return 0;
check:
    if (moby < mp_moby_instances) {
        goto fail;
    }
    if (moby > mp_moby_instances_last) {
        goto fail;
    }
    moby_class = moby->pclass;
    if (moby_class != 0) {
        class_type = moby_class->kind;
        if (class_type == 9) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_005B8928 */
