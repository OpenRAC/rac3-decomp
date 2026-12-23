#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_00379690 */
/* Initializes a laser relay: 1.5 times its class scale, animation speed 2.5, state 1. */
void laser_relay_init(u8 *relay) {
    relay[35] = 15;
    *(float *)(relay + 44) = *(float *)(*(u8 **)(relay + 36) + 36) * 1.5f;
    relay[32] = 1;
    *(float *)(relay + 72) = 2.5f;
}
/* localdecomp:end func_L04_00379690 */

/* localdecomp:start func_L04_003796C8 */
/* Starts switching a laser relay off (state 2). */
void laser_relay_shut_off(u8 *relay) {
    relay[0x20] = 2;
    relay[0x30] = 255;
}
/* localdecomp:end func_L04_003796C8 */

/* localdecomp:start func_L04_003796E0 */
/* Returns 1 when the relay is shutting off (state 2 or 3). */
s32 laser_relay_is_shutting_off(u8 *relay) {
    return (u32)(relay[32] - 2) < 2;
}
/* localdecomp:end func_L04_003796E0 */
