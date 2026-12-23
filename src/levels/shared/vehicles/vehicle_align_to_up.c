#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int Quad_3543C8 __attribute__((mode(TI)));
typedef struct VehicleMoby {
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
} VehicleMoby;
typedef struct VehiclePvars {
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
} VehiclePvars;

/* localdecomp:start func_L18_003514B8 */
typedef int u128_t __attribute__((mode(TI)));
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
/* Rebuilds the vehicle's orientation from its new up direction (pvars 0x3C0), keeping the other
   two axes at right angles to it. */
void vehicle_align_to_up(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    *(u128_t *)(pvars + 752) = *(u128_t *)(pvars + 960);
    vec3_cross(pvars + 736, pvars + 752, pvars + 720);
    vec_set_length(pvars + 736, pvars + 736, 1.0f);
    vec3_cross(pvars + 720, pvars + 736, pvars + 752);
    *(s32 *)(pvars + 732) = 0;
    *(s32 *)(pvars + 748) = 0;
    *(s32 *)(pvars + 764) = 0;
}
/* localdecomp:end func_L18_003514B8 */
