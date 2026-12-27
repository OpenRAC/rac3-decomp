#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00561158 */
typedef struct {
    u8 pad0[0x68];
    s32 pvars;
} func_005606A8_t;

/* Gets the moby's network state: stores the pvars pointer in data and the size 16 in size, and
   returns 0. */
s32 mp_moby_net_state_get(func_005606A8_t *moby, s32 *data, s32 *size) {
    s32 pvars = moby->pvars;
    *size = 16;
    *data = pvars;
    return 0;
}
/* localdecomp:end func_L39_00561158 */

/* localdecomp:start func_L39_00561170 */
extern void guber_type7_destroy(struct Moby *);
/* Calls `guber_type7_destroy` on the moby when its state byte is 5. */
void mp_moby_destroy_when_state_5(struct Moby *moby) {
    if (moby->state == 5) {
        guber_type7_destroy(moby);
    }
}
/* localdecomp:end func_L39_00561170 */
