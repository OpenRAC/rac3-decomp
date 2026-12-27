#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006DA120 */
extern s32 medius_get_session_key_us(void);
extern void net_set_request_status_us(s32);
extern void *D_001E1FD0_sda;

/* Calls `medius_get_session_key_us` and passes the result to `net_set_request_status_us`; when it is non-zero records error
 * code 0x4D in the global state and returns 0, else returns 1. */
s32 mp_session_prepare_us(void) {
    s32 result;
    struct MpSessionPrepareState *state = D_001E1FD0_sda;
    result = medius_get_session_key_us();
    net_set_request_status_us(result);
    if (result != 0) {
        state->error = 0x4D;
        if (state->first_error == 0) {
            state->first_error = 0x4D;
        }
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_006DA120 */
