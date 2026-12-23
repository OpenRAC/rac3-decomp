#include "common.h"

typedef struct Obj_00559980 {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} Obj_00559980;

/* declared by functions of L39_00557E48.c, which this file was cut from */
extern f32 func_0038DAB8(f32, f32);

/* localdecomp:start func_L39_00559740 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_00559740;
typedef struct {
    s32 w0;
    s32 p4;
    u8 *g;
    s32 pC;
    u8 *mobys[28];
    V4_00559740 pos80;
    u8 p90[0xB0];
    s32 w140;
} S_00559740;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern int func_L39_005BEAF8(void *a, void *b, V4_00559740 *out);

/* Tests whether the squad is hemmed in: probes four directions 2 units from the anchor and
   stores the result at pvars +0x140 (1 blocked, 0 open). Once blocked it only clears when the
   four probes around the last member are open too. Returns the flag. */
s32 func_L39_00559740(u8 *controller) {
    S_00559740 *squad = *(S_00559740 **)(controller + 0x68);
    V4_00559740 centre;
    V4_00559740 probe;
    s32 i;
    f32 angle;

    centre = squad->pos80;
    angle = *(f32 *)(*(u8 **)(squad->g + 0x2524) + 0xF8);
    for (i = 0; i < 4; i++) {
        angle = func_0038DAB8(angle, 1.5707964f);
        probe.v[0] = func_0038D098(angle) * 2.0f;
        probe.v[1] = func_0038D0B0(angle) * 2.0f;
        probe.v[2] = 0.0f;
        vec_add_ab(&probe, &probe, &centre);
        if (func_L39_005BEAF8(&centre, &probe, 0) == 0) {
            squad->w140 = 1;
            return 1;
        }
    }
    if (squad->w140 != 1) {
        squad->w140 = 0;
        return 0;
    }
    if (squad->w0 == 0) {
        squad->w140 = 0;
        return 0;
    }
    centre = *(V4_00559740 *)(squad->mobys[squad->w0 - 1] + 0x10);
    angle = *(f32 *)(*(u8 **)(squad->g + 0x2524) + 0xF8);
    for (i = 0; i < 4; i++) {
        angle = func_0038DAB8(angle, 1.5707964f);
        probe.v[0] = func_0038D098(angle) * 2.0f;
        probe.v[1] = func_0038D0B0(angle) * 2.0f;
        probe.v[2] = 0.0f;
        vec_add_ab(&probe, &probe, &centre);
        if (func_L39_005BEAF8(&centre, &probe, 0) == 0) {
            squad->w140 = 1;
            return 1;
        }
    }
    squad->w140 = 0;
    return 0;
}
/* localdecomp:end func_L39_00559740 */
