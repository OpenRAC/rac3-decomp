#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } VehicleSeatRecordView;
typedef struct { u8 pad[0x2528]; VehicleSeatRecordView *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } VehicleSeatHeroView;

/* declared by functions of L39_00666F88.c, which this file was cut from */
extern s32 hero_local_index(void *);
extern void rumble_stop(s32, void *);

/* localdecomp:start func_L39_00667700 */
#include "vu0.h"
typedef struct VehicleExitMoby { u8 p0[0xB8]; s32 wB8; u8 pBC[2]; u8 bBE; } VehicleExitMoby;
typedef struct VehicleExitGunnerView { u8 p0[0x2524]; s32 w2524; } VehicleExitGunnerView;
typedef struct VehicleExitRecord { u8 p0[0x2D0]; VehicleExitMoby *moby; u8 p2D4[4]; void *driver; VehicleExitGunnerView *gunner; u8 p2E0[0x306 - 0x2E0]; s16 exit_counter; } VehicleExitRecord;
typedef struct VehicleDriverExitSlot { s32 w0; s32 w4; s32 w8; u8 pad[0x10]; } VehicleDriverExitSlot;
extern VehicleDriverExitSlot mp_request_slots[];
extern u8 hero_value_decode_table[];
__asm__(".extern D_L39_00243F20, 16");
extern s32 world_up_mp[2];
extern void vec_set_length(void *, void *, f32);

typedef union VehicleExitDecodeBuf { u8 b[8]; u32 w[2]; } VehicleExitDecodeBuf;

/* the 0x19E4 check-byte decode and state test, as `hero_update_remote_mp`'s Dec_/IsState_ helpers in L39_00663950.c */
static __inline__ u32 Dec_00667700(u8 *q) {
    VehicleExitDecodeBuf buf;
    u32 value;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *out;

    if (*q == 0) {
        value = 0;
    } else {
        n = *q;
        m = n + 1;
        k = ((s32)q - n) & 7;
        out = buf.b;
        for (i = 0; i < 40; i += 5) {
            *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)q;
        buf.w[1] ^= buf.w[0];
        value = buf.w[1];
    }
    return value;
}

/* Returns 1 when the hero's +0x2530 object has its byte +0x27B set and the encrypted state at
   +0x19E4 equals st. */
static __inline__ s32 IsState_00667700(u8 *ratchet, u32 state) {
    u8 result;

    if (*(u8 **)(ratchet + 0x2530) != 0) {
        result = 0;
        if ((*(u8 **)(ratchet + 0x2530))[0x27B] != 0 && (Dec_00667700(ratchet + 0x19E4) ^ state) == 0) {
            result |= 1;
        }
    } else {
        result = 0;
    }
    return result;
}

/* Takes the driver out of a vehicle's driver seat: restores the hero's normal state (unless he
   is already in state 0x31 per his encrypted state word) and camera, advances the exit-position
   counter and links the vehicle moby back to the gunner, if any. */
void vehicle_remove_driver(VehicleExitRecord *vehicle, u8 *player, s32 clear_flag) {
    u8 saved_flag;

    saved_flag = player[0x1A0A];
    vehicle->driver = 0;
    if (player != 0) {
        *(VehicleExitMoby **)(player + 0x2578) = vehicle->moby;
        *(s32 *)(player + 0x360) = 0x32;
        mp_request_slots[*(s32 *)(player + 0x2544)].w0 = 5;
        mp_request_slots[*(s32 *)(player + 0x2544)].w8 = 10;
        *(s32 *)(player + 0x2528) = 0;
        *(s32 *)(player + 0x254C) = 0;
        *(s32 *)(player + 0xB0) = 0;
        *(s32 *)(player + 0xB4) = 0;
        if (!(u8)IsState_00667700(player, 0x31)) {
            (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0, 1, 0, 1);
            if (clear_flag != 0) {
                player[0x1A0A] = 0;
            } else {
                player[0x1A0A] = saved_flag;
            }
        }
        vehicle->exit_counter++;
        if (vehicle->exit_counter >= 4) {
            vehicle->exit_counter = 0;
        }
        if (player[0x1A14] != 0) {
            u32 buf[4] __attribute__((aligned(16)));
            vec_set_length(buf, world_up_mp, *(f32 *)(player + 0x132C));
            vec_add_ab(player + 0x1180, player + 0xA0, buf);
        }
    }
    if (vehicle->gunner != 0) {
        vehicle->moby->wB8 = vehicle->gunner->w2524;
    } else {
        vehicle->moby->bBE &= 0xF7;
        vehicle->moby->bBE &= 0xEF;
        vehicle->moby->wB8 = 0;
    }
}
/* localdecomp:end func_L39_00667700 */
