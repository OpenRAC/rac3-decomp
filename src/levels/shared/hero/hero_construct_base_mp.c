#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_00662510 */
extern u8 hero_base_vtable[];
/* Base constructor shared by the hero records: installs the base method table and returns the
   record. */
struct MpHero *hero_construct_base_mp(struct MpHero *ratchet) {
    ratchet->vtable = hero_base_vtable;
    return ratchet;
}
/* localdecomp:end func_L39_00662510 */

/* localdecomp:start func_L39_00662528 */
typedef struct GuberEventPoolEntry GuberEventPoolEntry;

struct GuberEventPoolEntry {
    u8 pad[88];
    GuberEventPoolEntry *next;
};

extern GuberEventPoolEntry guber_event_pool[];
extern GuberEventPoolEntry *guber_event_free_list;
extern void guber_event_clear(GuberEventPoolEntry *);

/* Clears all 192 guber event records and chains them into the free list. */
void guber_event_pool_init(void) {
    s32 i;

    for (i = 0; i < 192; i++) {
        guber_event_clear(&guber_event_pool[i]);
    }
    for (i = 190; i >= 0; i--) {
        guber_event_pool[i].next = &guber_event_pool[i + 1];
    }
    guber_event_free_list = guber_event_pool;
}
/* localdecomp:end func_L39_00662528 */

/* localdecomp:start func_L39_006625A8 */
extern GuberEventNewType1 *guber_event_alloc(void);
extern void guber_event_set_times(GuberEventNewType1 *, int, int);
extern int net_client_index[];

/* from rac4-decomp's func_0053C920 */
/* Takes a new event for the guber whose id is at arg0, of type arg1: marks it unsent with no
   target client, records the local client as sender and sets its send and run times from arg2
   and arg3. Returns the event. */
GuberEventNewType1 *guber_event_new(int *ratchet, int type, int arg2, int arg3) {
 GuberEventNewType1 *event = guber_event_alloc();
 event->a = type;
 event->f8 = *ratchet;
 event->b = 0;
 event->c = net_client_index[0];
 event->f54 = 0;
 event->f50 = -1;
 event->f55 = 1;
 guber_event_set_times(event, arg2, arg3);
 return event;
}
/* localdecomp:end func_L39_006625A8 */
