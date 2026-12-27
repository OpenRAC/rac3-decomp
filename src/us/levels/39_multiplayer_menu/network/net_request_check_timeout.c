#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006D5F80 */
extern s32 net_get_request_status_us(void);
extern s32 timer_ticks_us(void);
extern long divide_u64_us(s32, long);

/*
 * Checks the pending request on an object: sets its error code (8 on an error from
 * `net_get_request_status_us`, 2 when it has been pending too long) and returns 0, else returns 1
 * while it is still fine.
 */
s32 net_request_check_timeout_us(struct NetRequestCheckRecord *object) {
    s32 result = 1;
    s32 value;
    s32 difference;
    if (net_get_request_status_us() != 0) {
        value = 8;
    } else {
        if (object->unk_01 == 0) {
            goto done;
        }
        if (object->unk_08 == 0) {
            goto done;
        }
        if (object->unk_0C <= 0) {
            goto done;
        }
        difference = divide_u64_us(timer_ticks_us(), 0x24000) - object->unk_08;
        if (object->unk_0C < difference) {
            value = 2;
        } else {
            goto done;
        }
    }
    object->error_10 = value;
    if (object->error_14 == 0) {
        object->error_14 = value;
    }
    result = 0;
done:
    return result;
}
/* localdecomp:end func_L39_006D5F80 */
