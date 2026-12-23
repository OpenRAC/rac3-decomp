#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00544580 (src/levels/shared/L39_00544580.c) */
/* localdecomp:start func_L39_00543CF8 */
#include "vu0.h"

typedef struct HoverDriftVars HoverDriftVars;
struct HoverDriftVars {
    u8 pad0[0x290];
    f32 f290;
    f32 f294;
    f32 f298;
    u8 pad1[0x384 - 0x29C];
    struct HoverDriftVehicle *f384;
};
struct HoverDriftVehicle {
    u8 pad0[0x2D8];
    s32 f2D8;
    s32 f2DC;
    u8 pad1[0x300 - 0x2E0];
    u8 f300;
};
typedef struct HoverDriftVehicle HoverDriftVehicle;

typedef struct {
    u8 pad0[0x68];
    HoverDriftVars *f68;
} HoverDriftMoby;

extern s32 hover_vehicle_collide_move(void *);

s32 hover_vehicle_drift(HoverDriftMoby *a) {
    HoverDriftVars *o = a->f68;
    s32 r;

    o->f290 -= o->f290 * 0.05000000447034836f;
    if (fabs_asm(o->f290) < 0.001f) {
        o->f290 = 0;
    }
    o->f294 -= o->f294 * 0.05000000447034836f;
    if (fabs_asm(o->f294) < 0.001f) {
        o->f294 = 0;
    }
    if (o->f384 != 0 && o->f384->f2DC != 0) {
        o->f298 -= o->f298 * 0.05000000447034836f;
        if (fabs_asm(o->f298) < 0.001f) {
            o->f298 = 0;
        }
    } else {
        o->f298 -= 0.0027222223579883575f;
        if (o->f384 != 0 && o->f384->f2DC == 0 && o->f384->f2D8 == 0) {
            o->f298 -= 0.0027222223579883575f;
        }
    }
    r = hover_vehicle_collide_move(a);
    if (r != 0 && o->f298 == 0.0f) {
        o->f384->f300 = 0;
    } else {
        o->f384->f300 = 1;
    }
    return r;
}
/* localdecomp:end func_L39_00543CF8 */
