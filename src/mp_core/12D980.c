#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012D980 */
typedef struct N_125540 { struct N_125540 *next; struct N_125540 *prev; } N_125540;
extern N_125540 *D_0019F3B0[];
N_125540 *func_0012D980(N_125540 *p) {
    N_125540 *next = p->next;
    if (p->prev != 0) {
        p->prev->next = next;
    } else {
        D_0019F3B0[0] = next;
    }
    if (next != 0) {
        next->prev = p->prev;
    }
    p->prev = 0;
    return next;
}
/* localdecomp:end func_0012D980 */
