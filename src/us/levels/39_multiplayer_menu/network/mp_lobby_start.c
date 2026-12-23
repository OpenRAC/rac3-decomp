#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D6228 */
extern u8 net_forward_chat_line_callback_us[];
extern u8 net_forward_server_error_callback_us[];
extern u8 net_world_id_changed_callback_us[];
extern u8 mp_network_state_us[];
extern s32 func_0017DE30(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_0019B818(s32);
extern void func_0019B6F8(s32);

/* Starts a network operation with three string tables and a status check; on error records code 5
 * in object+0x10, else clears some global flags, calls func_0019B818(1) and func_0019B6F8(-1) and
 * returns 1. */
s32 mp_lobby_start_us(void *object) {
    s32 local[16];
    u8 *global;
    s32 value;
    local[0] = (s32)net_forward_chat_line_callback_us;
    local[4] = 0;
    local[6] = (s32)net_forward_server_error_callback_us;
    local[8] = (s32)net_world_id_changed_callback_us;
    func_001962D8(func_0017DE30(local, &local[12]));
    if (func_001962E8() != 0) {
        value = *(s32 *)((u8 *)object + 0x14);
        *(s32 *)((u8 *)object + 0x10) = 5;
        if (value == 0) {
            *(s32 *)((u8 *)object + 0x14) = 5;
        }
        return 0;
    }
    global = mp_network_state_us;
    global[0x2E6] = 0;
    *(s32 *)(global + 0x2E8) = 0;
    global[0x2E4] = 1;
    func_0019B818(1);
    func_0019B6F8(-1);
    return 1;
}
/* localdecomp:end func_L39_006D6228 */
