#include "common.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x120];
    s32 w128;
    u8 pad12C[0x44];
    s32 w170;
    u8 pad174[0x660];
    u8 b7D4;
} UnitTimerNetState;
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } LinkedUnitVars;
typedef struct { u8 p0[0x68]; LinkedUnitVars *vars; u8 p6C[0x100 - 0x6C]; } LinkedUnitMoby;

/* localdecomp:start func_L41_0041B308 */
typedef struct { u8 p0[0x20]; u8 b20; } LightPropMoby;
extern void tie_place_at_moby_mp(LightPropMoby *, s32);
extern void moby_set_state(LightPropMoby *, s32, s32);

/* light_prop_update: update of a light prop: on the first frame hooks the light (`tie_place_at_moby_mp`) and goes to state 1.
 * @param moby the prop */
void light_prop_update(LightPropMoby *moby) {
    if (moby->b20 == 0) {
        tie_place_at_moby_mp(moby, -1);
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L41_0041B308 */
