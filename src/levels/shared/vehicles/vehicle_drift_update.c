#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct DriftVehicleMoby {
    u8 pad0[0x10];
    Quad_3543C8 pos;
    u8 pad20[4];
    u8 *def;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    u8 *vars;
    u8 pad6C[0x2A];
    u16 timer;
    s32 w98;
    u8 pad9C[0xC];
    u8 alpha;
    u8 padA9[0x13];
    u8 state;
    u8 padBD[0x33];
    Quad_3543C8 pos2;
} DriftVehicleMoby;
typedef struct DriftVehicleVars {
    u8 pad0[0x30];
    f32 hp;
    s16 maxhp;
    s16 hurt;
    u8 pad38[0x48];
    s32 w80;
    u8 pad84[0x2FE];
    u8 b382;
    u8 pad383[0x7D];
    Quad_3543C8 q400;
    Quad_3543C8 q410;
} DriftVehicleVars;

/* localdecomp:start func_L18_00352288 */
typedef struct DriftHeroView {
    u8 pad0[0x19E0];
    void *x19E0;
    u8 pad19E4[0xBE0];
    s32 x25C4;
} DriftHeroView;

extern void vehicle_move_and_collide(void *);
extern DriftHeroView hero;

/* Update of the vehicle while it is left to drift: damps its sideways velocity, applies gravity
   (twice as strong when the hero is not riding it) and moves it. */
void vehicle_drift_update(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    *(f32 *)(pvars + 0x290) = *(f32 *)(pvars + 0x290) - *(f32 *)(pvars + 0x290) * 0.060000002f;
    if (fabs_asm(*(f32 *)(pvars + 0x290)) < 0.001f) {
        *(f32 *)(pvars + 0x290) = 0.0f;
    }
    *(f32 *)(pvars + 0x294) = *(f32 *)(pvars + 0x294) - *(f32 *)(pvars + 0x294) * 0.060000002f;
    if (fabs_asm(*(f32 *)(pvars + 0x294)) < 0.001f) {
        *(f32 *)(pvars + 0x294) = 0.0f;
    }
    *(f32 *)(pvars + 0x298) -= 0.00392f;
    if (hero.x25C4 != 0x31 || hero.x19E0 != moby) {
        *(f32 *)(pvars + 0x298) -= 0.00392f;
    }
    vehicle_move_and_collide(moby);
}
/* localdecomp:end func_L18_00352288 */
