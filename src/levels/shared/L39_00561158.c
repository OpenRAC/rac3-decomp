#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00561158 */
typedef struct {
    u8 pad0[0x68];
    s32 x68;
} func_005606A8_t;

/* Gets the moby's network state: stores the pvars pointer in data and the size 16 in size, and
   returns 0. */
s32 func_L39_00561158(func_005606A8_t *moby, s32 *data, s32 *size) {
    s32 pvars = moby->x68;
    *size = 16;
    *data = pvars;
    return 0;
}
/* localdecomp:end func_L39_00561158 */

/* localdecomp:start func_L39_00561170 */
extern void guber_type7_destroy(u8 *);
/* Calls `guber_type7_destroy` on the moby when its state byte is 5. */
void func_L39_00561170(u8 *moby) {
    if (moby[32] == 5) {
        guber_type7_destroy(moby);
    }
}
/* localdecomp:end func_L39_00561170 */
