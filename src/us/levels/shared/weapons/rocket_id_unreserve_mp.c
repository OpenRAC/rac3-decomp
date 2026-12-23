#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0054AB58 (src/levels/shared/L39_0054A250.c) */
/* localdecomp:start func_L39_0054A238 */
typedef struct {
    u8 pad0[0x128];
    s32 w128;
} S_1A5CD0_0054AB58;
typedef struct {
    s32 id;
    s32 t;
} RocketIdReservation;

extern S_1A5CD0_0054AB58 mp_network_state_us;
extern RocketIdReservation rocket_id_reservations_us;
__asm__(".extern D_L39_0024B148, 8");
extern s32 rocket_id_reservation_times_us[] __attribute__((section(".sdata")));

/* Looks through 8 entries for the given id and, when its timestamp is more than 2000 older than the
 * global clock, clears that entry's id to -1. */
void rocket_id_unreserve_mp(s32 a) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if ((&rocket_id_reservations_us)[i].id == a) {
            if (mp_network_state_us.w128 - 2000 < rocket_id_reservation_times_us[i * 2]) {
                (&rocket_id_reservations_us)[i].id = -1;
                return;
            }
        }
    }
}
/* localdecomp:end func_L39_0054A238 */
