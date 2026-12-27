#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_0065FCD0 */
extern GuberEventNewType1 *guber_event_alloc(void);
extern void guber_event_set_times_us(GuberEventNewType1 *, int, int);
extern int net_client_index_us[];

/* from rac4-decomp's func_0053C920 */
/* Allocates an object with `guber_event_alloc`, fills its type, id, mode and default fields from the
 * arguments, calls `guber_event_set_times_us` with arg2 and arg3 and returns it. */
GuberEventNewType1 *guber_event_new_us(int *ratchet, int type, int arg2, int arg3) {
 GuberEventNewType1 *p = guber_event_alloc();
 p->a = type;
 p->f8 = *ratchet;
 p->b = 0;
 p->c = net_client_index_us[0];
 p->f54 = 0;
 p->f50 = -1;
 p->f55 = 1;
 guber_event_set_times_us(p, arg2, arg3);
 return p;
}
/* localdecomp:end func_L39_0065FCD0 */
