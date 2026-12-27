#include "common.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `transport_ride_arrive` in src/levels/shared/save/transport_passenger_slot.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
typedef struct {
    u8 pad0[257];
    u8 unk_101;
    u8 pad102[1724 - 258];
    s32 unk_6BC;
} TransportVars;
#include "vu0.h"
extern int transport_start_stop(char *, char *);
extern void transport_ramp_reset_shut(s32 unused, u8 *s);
extern void moby_set_state(struct Moby *, s32, s32);
extern void transport_show(struct Moby *, TransportVars *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/save_types.h"
extern s32 hero_moby[];

/* localdecomp:start func_L01_003C5330 */
extern u8 *D_L01_001E0180_003C5330;
extern s32 D_L01_001DF9DC_003C5330;
extern f32 D_L01_001DECCC_003C5330;
__asm__(".extern D_L01_001DECCC_003C5330, 4");

extern void transport_show_for_flight(struct Moby *, TransportVars *, s32);
extern void ship_flight_start(struct Moby *, TransportVars *, s32, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void transport_camera_update(struct Moby *, TransportVars *);
extern void transport_seat_hero(struct Moby *, TransportVars *, s32);
extern void environment_apply_nearest_point(s32);

/* Starts a ride arriving at stop idx (the starting stop if negative): loads its flight chunk,
   starts the arrival path and scripted camera, seats the hero and enters state 11. Returns 0 if
   the stop has no arrival path. */
s32 transport_ride_arrive_us(struct Moby *obj, s32 idx) {
    TransportVars *p = obj->pvar;
    TransportArriveStops *w = (TransportArriveStops *)p;
    u8 *e;

    if (idx < 0) {
        idx = transport_start_stop((char *)obj, (char *)p);
    }
    if (w->c[idx] == -1) {
        return 0;
    }
    w->stop = idx;
    transport_show_for_flight(obj, p, idx);
    ship_flight_start(obj, p, w->c[idx], w->b[idx], 1);
    w->unk_C8 = D_L01_001DECCC_003C5330 * 0.0166666675f;
    transport_show(obj, p);
    transport_ramp_reset_shut((s32)obj, (u8 *)p);
    e = D_L01_001E0180_003C5330 + (w->a[idx] << 7);
    camera_scripted_set(0, e + 0x30, e + 0x70, 4, 0, 0);
    transport_camera_update(obj, p);
    transport_seat_hero(obj, p, 1);
    environment_apply_nearest_point(hero_moby[0]);
    D_L01_001DF9DC_003C5330 = 1;
    moby_set_state(obj, 0xB, -1);
    return 1;
}
/* localdecomp:end func_L01_003C5330 */
