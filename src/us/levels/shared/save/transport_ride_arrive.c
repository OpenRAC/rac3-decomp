#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003C6BB0 (src/levels/shared/L01_003C64E0.c): 0.02 -> 0.0166667 */
typedef struct {
    u8 pad0[257];
    u8 unk101;
    u8 pad102[1724 - 258];
    s32 unk6BC;
} TransportVars;
typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[104 - 33];
    TransportVars *pVars;
} TransportMoby;
#include "vu0.h"
extern int transport_start_stop(char *, char *);
extern int transport_start_stop(char *, char *);
extern void transport_ramp_reset_shut(s32 unused, u8 *s);
extern int transport_start_stop(char *, char *);
extern void moby_set_state(TransportMoby *, s32, s32);
extern void transport_show(TransportMoby *, TransportVars *);
#include "vu0.h"
extern s32 hero_moby[];

/* localdecomp:start func_L01_003C5330 */
extern u8 *D_L01_001E0180_003C5330;
extern s32 D_L01_001DF9DC_003C5330;
extern f32 D_L01_001DECCC_003C5330;
__asm__(".extern D_L01_001DECCC_003C5330, 4");
extern s32 hero_moby[];

extern void transport_show_for_flight(TransportMoby *, TransportVars *, s32);
extern void ship_flight_start(TransportMoby *, TransportVars *, s32, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void transport_camera_update(TransportMoby *, TransportVars *);
extern void transport_seat_hero(TransportMoby *, TransportVars *, s32);
extern void environment_apply_nearest_point(s32);
typedef struct {
    u8 pad0[0xC8];
    f32 fC8;
    u8 padCC[0x104 - 0xCC];
    s32 w104;
    u8 pad108[0x760 - 0x108];
    s32 a[4];
    s32 b[4];
    s32 c[4];
} TransportArriveStops;

s32 transport_ride_arrive_us(TransportMoby *obj, s32 idx) {
    TransportVars *p = obj->pVars;
    TransportArriveStops *w = (TransportArriveStops *)p;
    u8 *e;

    if (idx < 0) {
        idx = transport_start_stop((char *)obj, (char *)p);
    }
    if (w->c[idx] == -1) {
        return 0;
    }
    w->w104 = idx;
    transport_show_for_flight(obj, p, idx);
    ship_flight_start(obj, p, w->c[idx], w->b[idx], 1);
    w->fC8 = D_L01_001DECCC_003C5330 * 0.0166666675f;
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
