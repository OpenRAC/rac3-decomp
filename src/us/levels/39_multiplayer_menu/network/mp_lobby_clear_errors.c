#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006D5570 */
extern void net_set_request_status_us(s32);

/* Clears three words at 0x10, 0x14 and 0x18 of the object and calls `net_set_request_status_us` with 0. */
void mp_lobby_clear_errors_us(struct MpLobbyClearObject *object) {
    object->unk_10 = 0;
    object->unk_14 = 0;
    object->unk_18 = 0;
    net_set_request_status_us(0);
}
/* localdecomp:end func_L39_006D5570 */
