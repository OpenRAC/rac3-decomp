#include "common.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } X_006683F8;
typedef struct { u8 pad[0x2528]; X_006683F8 *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } P_006683F8;

/* localdecomp:start func_L39_006673E8 */
#include "vu0.h"

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 padC[0x10];
} R_006673E8;

typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} V_006673E8;

extern R_006673E8 D_L39_004840A0[];
extern vu0_v4 D_L39_00243F20 __attribute__((section(".sdata")));
extern void func_0038CF68(void *, void *, f32);

/* Takes the player out of a vehicle's gunner seat: restores the hero's normal state and camera,
   advances the vehicle's exit-position counter, and for a local hero pushes him to a new
   position. The vehicle moby is then linked back to the driver, or to nobody. */
void func_L39_006673E8(void *vehicle, void *player, s32 clear_flag) {
    u8 *veh = vehicle;
    u8 *hero = player;
    u8 saved_flag;
    u8 *driver;
    vu0_v4 offset;

    saved_flag = hero[0x1A0A];
    *(s32 *)(veh + 0x2DC) = 0;
    if (hero != 0) {
        *(s32 *)(hero + 0x2578) = *(s32 *)(veh + 0x2D0);
        *(s32 *)(hero + 0x360) = 0x32;
        *(s32 *)(hero + 0x2528) = 0;
        *(s32 *)(hero + 0x254C) = 0;
        (*(V_006673E8 **)(hero + 0x14))->fn34(hero, 0, 1, 0, 1);
        D_L39_004840A0[*(s32 *)(hero + 0x2544)].x0 = 5;
        D_L39_004840A0[*(s32 *)(hero + 0x2544)].x8 = 10;
        if (clear_flag != 0) {
            hero[0x1A0A] = 0;
        } else {
            hero[0x1A0A] = saved_flag;
        }
        if (++*(s16 *)(veh + 0x306) >= 4) {
            *(s16 *)(veh + 0x306) = 0;
        }
        if (hero[0x1A14] != 0) {
            func_0038CF68(&offset, &D_L39_00243F20, *(f32 *)(hero + 0x132C));
            vec_add_ab(hero + 0x1180, hero + 0xA0, &offset);
        }
    }
    driver = *(u8 **)(veh + 0x2D8);
    if (driver != 0) {
        *(s32 *)(*(u8 **)(veh + 0x2D0) + 0xB8) = *(s32 *)(driver + 0x2524);
    } else {
        *(*(u8 **)(veh + 0x2D0) + 0xBE) &= 0xF7;
        *(*(u8 **)(veh + 0x2D0) + 0xBE) &= 0xEF;
        *(s32 *)(*(u8 **)(veh + 0x2D0) + 0xB8) = 0;
    }
}
/* localdecomp:end func_L39_006673E8 */
