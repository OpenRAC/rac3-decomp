#include "common.h"
#include "names/levels/shared.h"
#include "structs/shared_weapons_records.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ float unk_24;
} LaserRelayRecordUnk24;


/* localdecomp:start func_L04_00379690 */
/* Initializes a laser relay: 1.5 times its class scale, animation speed 2.5, state 1. */
void laser_relay_init(struct LaserRelayRecord *relay) {
    relay->unk_23 = 15;
    relay->unk_2C = ((LaserRelayRecordUnk24 *)relay->unk_24)->unk_24 * 1.5f;
    relay->unk_20 = 1;
    relay->unk_48 = 2.5f;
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
