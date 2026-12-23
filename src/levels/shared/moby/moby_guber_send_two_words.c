#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0041D448 */
extern s32 moby_guber_event_new(s32, s32, s32, s32);
extern void guber_event_write(s32, s32 *, s32);
/* moby_guber_send_two_words: Queues a network event of kind 250 for a moby (moby_guber_event_new) and writes two 32-bit values into it (guber_event_write).
 * @param a0 the moby.
 * @param a1 first value.
 * @param a2 second value.
 */
void moby_guber_send_two_words(s32 moby, s32 first, s32 second) {
    s32 buf[2];
    s32 event = moby_guber_event_new(moby, 0, 0, 250);
    buf[0] = first;
    guber_event_write(event, &buf[0], 4);
    buf[1] = second;
    guber_event_write(event, &buf[1], 4);
}
/* localdecomp:end func_L40_0041D448 */
