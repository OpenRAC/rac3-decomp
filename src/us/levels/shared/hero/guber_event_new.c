#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006625A8 (src/levels/shared/L39_00662510.c) */
/* localdecomp:start func_L39_0065FCD0 */
typedef struct { unsigned a:4; unsigned b:6; unsigned c:3; unsigned rest:19; int pad; int f8; char pad2[68]; int f50; char f54; char f55; } Type1;
extern Type1 *guber_event_alloc(void);
extern void guber_event_set_times_us(Type1 *, int, int);
extern int net_client_index_us[];

/* from rac4-decomp's func_0053C920 */
/* Allocates an object with `guber_event_alloc`, fills its type, id, mode and default fields from the
 * arguments, calls `guber_event_set_times_us` with arg2 and arg3 and returns it. */
Type1 *guber_event_new_us(int *arg0, int arg1, int arg2, int arg3) {
 Type1 *p = guber_event_alloc();
 p->a = arg1;
 p->f8 = *arg0;
 p->b = 0;
 p->c = net_client_index_us[0];
 p->f54 = 0;
 p->f50 = -1;
 p->f55 = 1;
 guber_event_set_times_us(p, arg2, arg3);
 return p;
}
/* localdecomp:end func_L39_0065FCD0 */
