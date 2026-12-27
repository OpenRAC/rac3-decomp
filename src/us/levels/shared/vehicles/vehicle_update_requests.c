#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/globals_vehicles.h"
#include "structs/mp_hero.h"
#include "structs/vehicles_types.h"

extern struct MpLocalPlayerCount *mp_local_player_count_us;

/* localdecomp:start func_L39_006650C8 */
typedef struct {
    /* 0x000 */ u8 pad[0x2D0];
    /* 0x2D0 */ VehicleUpdateRequestsView *unk_2D0;
    /* 0x2D4 */ u8 pad2D4[0x308 - 0x2D4];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 pad30C[0x324 - 0x30C];
    /* 0x324 */ s32 unk_324;
    /* 0x328 */ u8 pad328[0x340 - 0x328];
} SeatRequestVehicle;
extern s32 mp_vehicle_count_us;
extern char mp_vehicles_us[];
extern void vehicle_guber_event_new(void *, u32, s32, s32);
__asm__(".extern D_L39_00246378, 4");
extern struct MpHero *mp_player_objects_us[] __attribute__((section(".sdata")));
extern struct MpNetworkState mp_network_state_us;

/* Each frame, walks the player slots and the entry table: for slots in modes 2 or 3 with a valid
 * +0x252C, or entries whose timer is up and whose state is not 7, 9, 10 or 11, calls
 * `vehicle_guber_event_new` to release or reset them. */
void vehicle_update_requests_us(void) {
    s32 i;
    SeatRequestVehicle *o;
    s32 s;
    s32 r;
    for (i = 0; i < mp_local_player_count_us->count; i++) {
        if (mp_player_objects_us[i] != 0 && *((u8 *)mp_player_objects_us[i] + 0x1A14) != 0) {
            r = 0;
            switch (mp_player_objects_us[i]->vehicle_mode) {
            case 1:
            case 4:
                r = 0;
                break;
            case 2:
            case 3:
                r = 1;
                break;
            }
            if (r != 0) {
                if (*(void **)&mp_player_objects_us[i]->unk_252C != 0) {
                    vehicle_guber_event_new(*(void **)&mp_player_objects_us[i]->unk_252C, mp_player_objects_us[i]->collector_uid, r, mp_network_state_us.host_client);
                } else {
                    mp_player_objects_us[i]->vehicle_mode = 0;
                }
            }
        }
    }
    for (i = 0; i < mp_vehicle_count_us; i++) {
        o = &((SeatRequestVehicle *)mp_vehicles_us)[i];
        if (o != 0 && o->unk_2D0 != 0 && o->unk_308 <= 0.0f) {
            s = o->unk_2D0->moby_state;
            if (s != 7 && s != 9 && s != 11 && s != 10) {
                o->unk_324 = 0;
                vehicle_guber_event_new(o, 0xFFFFFFFF, 6, mp_network_state_us.host_client);
            }
        }
    }
}
/* localdecomp:end func_L39_006650C8 */
