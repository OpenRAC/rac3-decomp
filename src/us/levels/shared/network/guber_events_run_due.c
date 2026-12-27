#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern GuberEvent *guber_event_active_list_us;
extern void guber_event_free(u8 *a0);

/* localdecomp:start func_L39_0065FE70 */
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D85C, 16");
extern s32 guber_client_index_us;
extern void guber_event_deliver(u8 *a0);

/* Walks the linked list of timed nodes, unlinks those that are finished (time plus offset not past
 * the current time and flag byte 0x55 clear), then runs `guber_event_deliver` on the matching ones and
 * frees each with `guber_event_free`. */
void guber_events_run_due_us(void) {
    GuberEvent *p = guber_event_active_list_us;
    GuberEvent *prev = 0;
    GuberEvent *rem = 0;
    while (p) {
        struct MpNetworkState *g = mp_network_state_us;
        if (p->unk_55 == 0 && p->unk_04 + (s32)(p->unk_00 >> 13) <= g->time) {
            GuberEvent *n = p->next;
            if (prev == 0) {
                guber_event_active_list_us = n;
            } else {
                prev->next = n;
            }
            p->next = rem;
            rem = p;
            p = n;
        } else {
            prev = p;
            p = p->next;
        }
    }
    while (rem) {
        p = rem;
        if (rem->unk_50 == -1 || rem->unk_50 == guber_client_index_us) {
            guber_event_deliver((u8 *)rem);
        }
        rem = rem->next;
        guber_event_free((u8 *)p);
    }
}
/* localdecomp:end func_L39_0065FE70 */
