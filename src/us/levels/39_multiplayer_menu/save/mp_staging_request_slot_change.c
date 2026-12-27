#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/save_types.h"

/* localdecomp:start func_L39_006C17F0 */
__asm__(".extern D_L39_002407C0, 16");


extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern struct MpNetworkState mp_network_state_us;
extern s32 mp_slot_update_channel_us;

/* Stores a1 in the object's field at 0x2B8 and sends a small request record (with a2 as its first
 * word) through `dme_send_app_us` with global values. */
void mp_staging_request_slot_change_us(struct MpStagingScreen *p, s32 a1, s32 a2) {
    MpStagingRequestSlotChangeStagingPlayerData s;

    p->action = a1;
    s.unk_00 = a2;
    s.unk_06 = 1;
    s.unk_05 = 0;
    s.unk_04 = 0;
    dme_send_app_us(0x50, mp_network_state_us.connection, mp_network_state_us.host_client, mp_slot_update_channel_us, 0x20, &s);
}
/* localdecomp:end func_L39_006C17F0 */
