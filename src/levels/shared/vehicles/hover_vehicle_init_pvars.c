#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00543818 */
#include "vu0.h"
extern s32 current_level_mp;
extern s32 world_up_mp[2];
extern void joint_layer_hook(u8 *, s32, u8 *);
extern void mat3_identity(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Initializes a vehicle's pvars: clears its motion, sets its maximum health by level (100 to
   400), its ammunition and timers, hooks its joint layers and copies its starting position and
   axes. */
void hover_vehicle_init_pvars(u8 *moby) {
    u8 *pvars;
    s32 i;
    s32 level;

    pvars = *(u8 **)(moby + 0x68);
    qzero(pvars + 0x290);
    qzero(pvars + 0x2A0);
    qzero(pvars + 0x2B0);
    qzero(pvars + 0x3F0);
    level = current_level_mp;
    *(s32 *)(pvars + 0x350) = 0;
    *(s32 *)(pvars + 0x354) = 0;
    if (level == 0x12) {
        *(s16 *)(pvars + 0x34) = 0x190;
        *(f32 *)(pvars + 0x30) = 400.0f;
    } else if (level == 0x14) {
        *(s16 *)(pvars + 0x34) = 0x190;
        *(f32 *)(pvars + 0x30) = 400.0f;
    } else if (level == 0x1A) {
        *(s16 *)(pvars + 0x34) = 0x12C;
        *(f32 *)(pvars + 0x30) = 300.0f;
    } else if (level == 0x1D) {
        *(s16 *)(pvars + 0x34) = 0x64;
        *(f32 *)(pvars + 0x30) = 100.0f;
    } else {
        *(s16 *)(pvars + 0x34) = 0x96;
        *(f32 *)(pvars + 0x30) = 150.0f;
    }
    pvars[0x3E] = 3;
    pvars[0x58] = 0x1E;
    pvars[0x5A] = 0x20;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.8f;
    *(f32 *)(pvars + 0x368) = *(f32 *)(moby + 0x18);
    qzero(pvars + 0x2C0);
    *(f32 *)(pvars + 0x390) = 0.05235988f;
    *(s32 *)(pvars + 0x3AC) = -1;
    *(s32 *)(pvars + 0x3D4) = 8;
    *(s32 *)(pvars + 0x3D8) = 0x15;
    *(s32 *)(pvars + 0x3DC) = 5;
    *(s32 *)(pvars + 0x3E0) = 0x32;
    *(s32 *)(pvars + 0x388) = 0;
    *(s32 *)(pvars + 0x38C) = 0;
    *(s32 *)(pvars + 0x394) = 0;
    *(s32 *)(pvars + 0x39C) = 0;
    *(s32 *)(pvars + 0x398) = 0;
    *(s32 *)(pvars + 0x3A0) = 0;
    *(s32 *)(pvars + 0x360) = 0;
    *(s32 *)(pvars + 0x364) = 0;
    *(s32 *)(pvars + 0x3A4) = 0;
    *(s32 *)(pvars + 0x3A8) = 0;
    pvars[0x380] = 0;
    pvars[0x381] = 0;
    *(s32 *)(pvars + 0x3B8) = 0;
    *(s16 *)(pvars + 0x37E) = 0;
    *(s32 *)(pvars + 0x374) = 0;
    *(s32 *)(pvars + 0x378) = 0;
    *(s16 *)(pvars + 0x37C) = 0;
    *(s32 *)(pvars + 0x3E4) = 0;
    *(s32 *)(pvars + 0x3E8) = 0;
    for (i = 0; i < 2; i++) {
        u8 *e = pvars + i * 0x40;
        if (e[0x91] == 0) {
            joint_layer_hook(moby, i + 4, pvars + 0x90 + i * 0x40);
        }
        if (e[0x111] == 0) {
            joint_layer_hook(moby, i + 2, pvars + 0x110 + i * 0x40);
        }
        if (e[0x191] == 0) {
            joint_layer_hook(moby, i + 9, pvars + 0x190 + i * 0x40);
        }
    }
    mat3_identity(pvars + 0x2D0);
    *(vu0_q *)(pvars + 0x3C0) = *(vu0_q *)world_up_mp;
    *(s32 *)(pvars + 0x3BC) = 1;
    moby_set_state(moby, 0, 2);
    *(vu0_q *)(pvars + 0x420) = *(vu0_q *)(moby + 0x10);
    *(vu0_q *)(pvars + 0x2D0) = *(vu0_q *)(moby + 0xC0);
    *(vu0_q *)(pvars + 0x2E0) = *(vu0_q *)(moby + 0xD0);
    *(vu0_q *)(pvars + 0x2F0) = *(vu0_q *)(moby + 0xE0);
}
/* localdecomp:end func_L39_00543818 */
