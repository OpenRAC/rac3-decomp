#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L40_0041AF38 */
extern void *moby_guber_event_new(void *, s32, s32, s32);
extern void guber_event_write(void *, s32 *, s32);
extern s32 net_time_us[];

/* Creates a message for the object with `moby_guber_event_new` (a size of 250 when type is -1, else -1)
 * and appends the type and the current global tick value to it. */
void crank_event_send_grab_us(void *object, s32 type) {
    s32 values[2];
    void *message;
    if (type == -1) {
        message = moby_guber_event_new(object, 1, 0, 250);
    } else {
        message = moby_guber_event_new(object, 1, 0, -1);
    }
    values[0] = type;
    guber_event_write(message, &values[0], 4);
    values[1] = net_time_us[0];
    guber_event_write(message, &values[1], 4);
}
/* localdecomp:end func_L40_0041AF38 */
