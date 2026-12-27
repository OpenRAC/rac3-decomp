#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006DA7E0 */
extern s32 medius_disconnect_us(void);
extern s32 net_get_request_status_us(void);
extern void net_set_request_status_us(s32);
extern void *D_001E1FD0_sda;
extern u8 mp_session_connected_flag_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x9D];
    /* 0x9D */ u8 unk_9D;
} MpSessionDisconnectObject;


/* Calls `medius_disconnect_us` and checks its status: on an error other than -0x10 it stores 0x50 in the
 * session's error fields and returns 0; otherwise clears two flags and returns 1. */
s32 mp_session_disconnect_us(MpSessionDisconnectObject *object) {
    struct MpSessionDisconnectState *state = D_001E1FD0_sda;
    s32 result = medius_disconnect_us();
    net_set_request_status_us(result);
    result = net_get_request_status_us();
    if (result != -0x10 && result != 0) {
        state->error = 0x50;
        if (state->first_error == 0) {
            state->first_error = 0x50;
        }
        return 0;
    }
    mp_session_connected_flag_us[0] = 0;
    object->unk_9D = 0;
    return 1;
}
/* localdecomp:end func_L39_006DA7E0 */
