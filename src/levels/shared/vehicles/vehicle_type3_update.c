#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00533250 */
typedef int u128_00533250 __attribute__((mode(TI)));

typedef struct VehicleType3InitVars {
    u8 *p0;
    u8 pad4[0x2C];
    f32 f30;
    s16 h34;
    u8 pad36[8];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x160 - 0x44];
    u8 *p160;
    u8 pad164[8];
    s32 w16C;
} VehicleType3InitVars;

extern u8 net_is_host[];
extern f32 D_L39_0024AC88;
__asm__(".extern D_L39_0024AC88, 4");

extern void vehicle_type3_reset(void);
extern void vehicle_type3_draw_target(u8 *);
extern void vehicle_type3_drive(u8 *);
extern void vehicle_type3_aim_and_fire(u8 *);
extern void moby_remove(u8 *);
extern void func_L39_0061C1E0(u32, s32);
extern f32 height_above_ground(u8 *, u8 *, u8 *);
extern s32 net_next_object_id(s32);
extern void vehicle_class_register(s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *vehicle_create(f32, s32, u8 *, u32, s32, s32);
extern void joint_layer_hook(u8 *, s32, u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 hero_local_index(void *);
extern f32 vec_move_towards(f32, u8 *, u8 *);
extern f32 angle_spring(u8 *, f32, u8 *, f32, f32, f32, s32);
extern void vehicle_spawn_smoke(u8 *, u8 *);
extern void draw_callback_add(void *, void *);

/* Update of a multiplayer vehicle (guber type 3). Sets it up, waits for a network object ID and
   a driver, then drives and aims it for a local driver or follows the network state for a remote
   one. */
void vehicle_type3_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *vehicle = *(u8 **)(pvars + 0x160);
    VehicleType3InitVars *init_vars;
    u8 *driver;
    u32 object_id;
    s32 i;

    if (pvars[0x62] == 1) {
        moby_remove(moby);
        return;
    }
    switch (moby[0x20]) {
    case 0:
        init_vars = *(VehicleType3InitVars **)(moby + 0x68);
        object_id = 0xFFFFFFFF;
        init_vars->p0 = (u8 *)&init_vars->f30;
        *(u16 *)(moby + 0x34) |= 0x5020;
        init_vars->b3E = 1;
        init_vars->f30 = 40.0f;
        init_vars->h34 = 40;
        init_vars->f40 = D_L39_0024AC88;
        (*(u8 **)(moby + 0x24))[0x46] = 5;
        moby[0xBE] &= 0xE7;
        func_L39_0061C1E0((u32)moby, -1);
        height_above_ground(moby + 0x10, moby, moby + 0x10);
        if (net_is_host[0] != 0) {
            object_id = net_next_object_id(3);
        }
        vehicle_class_register(3, (s32)vehicle_type3_reset, 0, 0, 0, 0, 0, 0);
        vehicle = vehicle_create(2.0f, 3, moby, object_id, 3000, 0);
        init_vars->p160 = vehicle;
        *(u8 **)(moby + 0x90) = vehicle;
        for (i = 0; i < 2; i++) {
            if (((u8 *)init_vars)[0x71 + i * 0x40] == 0) {
                joint_layer_hook(moby, i, (u8 *)init_vars + 0x70 + i * 0x40);
            }
        }
        moby_set_state(moby, 1, -1);
        if (init_vars->w16C == 0) {
            moby[0xBC] = 8;
        }
        break;
    case 1:
        if (net_is_host[0] != 0) {
            if (*(u32 *)vehicle == 0xFFFFFFFF) {
                *(s32 *)vehicle = net_next_object_id(3);
            }
        }
        if (*(u32 *)vehicle != 0xFFFFFFFF) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
    case 5:
        if (moby[0x20] == 2) {
            if (hero_local_index(*(void **)(vehicle + 0x2D8)) >= 0) {
                moby_set_state(moby, 4, -1);
            } else {
                driver = *(u8 **)(vehicle + 0x2D8);
                if (driver != 0) {
                    *(u128_00533250 *)(vehicle + 0x250) = *(u128_00533250 *)(moby + 0x10);
                    *(u128_00533250 *)(vehicle + 0x260) = *(u128_00533250 *)(moby + 0xF0);
                    (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(driver + 0x14) + 0x34))(driver, 0, 1, 0, 1);
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        break;
    case 3:
        vec_move_towards(0.040000003f, moby + 0x10, vehicle + 0xB0);
        angle_spring(moby + 0xF8, *(f32 *)(vehicle + 0x208), vehicle + 0x288, 0.036000002f, 0.21600002f, 0.06283186f, 0);
        if (*(s32 *)(vehicle + 0x2D8) == 0) {
            moby_set_state(moby, 2, -1);
        }
        *(u128_00533250 *)(vehicle + 0x250) = *(u128_00533250 *)(moby + 0x10);
        *(u128_00533250 *)(vehicle + 0x260) = *(u128_00533250 *)(moby + 0xF0);
        break;
    case 4:
        if ((*(u8 **)(vehicle + 0x2D0))[0xBC] != 10) {
            if (*(s32 *)(vehicle + 0x2D8) == 0) {
                moby_set_state(moby, 2, -1);
            } else {
                vehicle_type3_aim_and_fire(moby);
                vehicle_type3_drive(moby);
                *(u128_00533250 *)(vehicle + 0x230) = *(u128_00533250 *)(moby + 0x10);
                *(u128_00533250 *)(vehicle + 0x240) = *(u128_00533250 *)(moby + 0xF0);
            }
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke(vehicle, moby);
    draw_callback_add(vehicle_type3_draw_target, moby);
}
/* localdecomp:end func_L39_00533250 */
