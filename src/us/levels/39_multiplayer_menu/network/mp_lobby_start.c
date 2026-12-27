#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006D6228 */
extern u8 net_forward_chat_line_callback_us[];
extern u8 net_forward_server_error_callback_us[];
extern u8 net_world_id_changed_callback_us[];
extern u8 mp_network_state_us[];
extern s32 medius_initialize_us(void *, void *);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
extern void net_setup_world_us(s32);
extern void net_set_world_id_us(s32);

/* Starts a network operation with three string tables and a status check; on error records code 5
 * in object+0x10, else clears some global flags, calls `net_setup_world_us`(1) and `net_set_world_id_us`(-1) and
 * returns 1. */
s32 mp_lobby_start_us(struct MpLobbyStartLobby *object) {
    s32 local[16];
    struct MpNetworkState *global;
    s32 value;
    local[0] = (s32)net_forward_chat_line_callback_us;
    local[4] = 0;
    local[6] = (s32)net_forward_server_error_callback_us;
    local[8] = (s32)net_world_id_changed_callback_us;
    net_set_request_status_us(medius_initialize_us(local, &local[12]));
    if (net_get_request_status_us() != 0) {
        value = object->first_error;
        object->unk_10 = 5;
        if (value == 0) {
            object->first_error = 5;
        }
        return 0;
    }
    global = mp_network_state_us;
    global->update_lobby = 0;
    global->real_time = 0;
    global->active = 1;
    net_setup_world_us(1);
    net_set_world_id_us(-1);
    return 1;
}
/* localdecomp:end func_L39_006D6228 */
