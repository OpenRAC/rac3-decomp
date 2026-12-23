#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006679A0 (src/levels/shared/L39_00667908.c) */
typedef struct {
    s32 count;
} LocalPlayerCount;
extern LocalPlayerCount *mp_local_player_count_us;

/* localdecomp:start func_L39_006650C8 */
typedef struct { s32 w0; u8 pad4[0x252C - 4]; void *x252C; u8 pad2530[0x254C - 0x2530]; s32 x254C; } SeatRequestHero;
typedef struct { u8 pad[0xBC]; u8 xBC; } M_006679A0;
typedef struct { u8 pad[0x2D0]; M_006679A0 *x2D0; u8 pad2D4[0x308 - 0x2D4]; f32 x308; u8 pad30C[0x324 - 0x30C]; s32 x324; u8 pad328[0x340 - 0x328]; } SeatRequestVehicle;
typedef struct { u8 pad[0x16C]; s32 w16C; } NetState;
extern s32 mp_vehicle_count_us;
extern char mp_vehicles_us[];
extern void vehicle_guber_event_new(void *, u32, s32, s32);
__asm__(".extern D_L39_00246378, 4");
extern SeatRequestHero *mp_player_objects_us[] __attribute__((section(".sdata")));
extern NetState mp_network_state_us;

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
            switch (mp_player_objects_us[i]->x254C) {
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
                if (mp_player_objects_us[i]->x252C != 0) {
                    vehicle_guber_event_new(mp_player_objects_us[i]->x252C, mp_player_objects_us[i]->w0, r, mp_network_state_us.w16C);
                } else {
                    mp_player_objects_us[i]->x254C = 0;
                }
            }
        }
    }
    for (i = 0; i < mp_vehicle_count_us; i++) {
        o = &((SeatRequestVehicle *)mp_vehicles_us)[i];
        if (o != 0 && o->x2D0 != 0 && o->x308 <= 0.0f) {
            s = o->x2D0->xBC;
            if (s != 7 && s != 9 && s != 11 && s != 10) {
                o->x324 = 0;
                vehicle_guber_event_new(o, 0xFFFFFFFF, 6, mp_network_state_us.w16C);
            }
        }
    }
}
/* localdecomp:end func_L39_006650C8 */
