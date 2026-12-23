#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00662748 (src/levels/shared/L39_00662678.c) */
typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
extern GuberEvent *guber_event_active_list_us;
extern void guber_event_free(u8 *a0);
extern GuberEvent *guber_event_active_list_us;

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
        u8 *g = mp_network_state_us;
        if (p->b55 == 0 && p->w4 + (s32)(p->w0 >> 13) <= *(s32 *)(g + 0x128)) {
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
        if (*(s32 *)((u8 *)rem + 0x50) == -1 || *(s32 *)((u8 *)rem + 0x50) == guber_client_index_us) {
            guber_event_deliver((u8 *)rem);
        }
        rem = rem->next;
        guber_event_free((u8 *)p);
    }
}
/* localdecomp:end func_L39_0065FE70 */
