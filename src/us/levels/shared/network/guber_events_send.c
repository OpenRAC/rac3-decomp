#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern struct MpNetworkState mp_network_state_us[];
extern s32 guber_client_index_us;

/* localdecomp:start func_L39_0065FF58 */
extern GuberEvent *D_001DAAE4_sda_0065FF58;
__asm__(".extern D_L39_0024D85C, 16");
__asm__(".extern D_L39_00240758, 16");
extern s32 guber_event_message_id_us;
extern u32 guber_event_size(u32 *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Walks a linked list of timed entries and, for each flagged entry whose time has been reached,
 * calls `dme_send_app_us` with the entry (unless a global state blocks it), then clears its flag. */
void guber_events_send_us(void) {
    GuberEvent *n = D_001DAAE4_sda_0065FF58;
    while (n != 0) {
        if (n->unk_55 != 0 && mp_network_state_us->time >= n->unk_4C) {
            if (n->unk_50 != guber_client_index_us && mp_network_state_us->offline == 0) {
                s32 a = mp_network_state_us->reliable | 0x40;
                dme_send_app_us(a, mp_network_state_us->connection, n->unk_50, guber_event_message_id_us, guber_event_size((u32 *)n), n);
            }
            n->unk_55 = 0;
        }
        n = n->next;
    }
}
/* localdecomp:end func_L39_0065FF58 */
