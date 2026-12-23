#include "common.h"

/* A menu callback wrapper NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), as its neighbours in src/mp_core/net/events.c are: it calls callback 6. */

typedef void (*MenuCallback)(void *reply, void *context);
extern MenuCallback D_U_0022F400[84];

/* localdecomp:start func_U_00197768 */
void func_U_00197768(void *reply, void *context) {
    if (D_U_0022F400[6]) {
        D_U_0022F400[6](reply, 0);
    }
}
/* localdecomp:end func_U_00197768 */
