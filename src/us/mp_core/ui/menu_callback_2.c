#include "common.h"
#include "names/us/mp_core.h"

/* A menu callback wrapper NTSC-U has and PAL does not (no PAL function pairs with it in
 * config/us/map.tsv), as its neighbours in src/mp_core/net/events.c are: it calls callback 6. */

typedef void (*MenuCallback)(void *reply, void *context);
extern MenuCallback net_menu_callbacks_us[84];

/* localdecomp:start func_U_00197768 */
void net_menu_callback_6_us(void *reply, void *context) {
    if (net_menu_callbacks_us[6]) {
        net_menu_callbacks_us[6](reply, 0);
    }
}
/* localdecomp:end func_U_00197768 */
