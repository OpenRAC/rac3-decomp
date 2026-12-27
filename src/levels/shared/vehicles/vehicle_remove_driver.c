#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/moby.h"
#include "structs/globals_vehicles.h"
#include "structs/vehicles_types.h"


/* declared by functions of L39_00666F88.c, which this file was cut from */

/* localdecomp:start func_L39_00667700 */
#include "vu0.h"
#include "structs/guber.h"
typedef struct VehicleExitRecord {
    /* 0x000 */ u8 unk_00[0x2D0];
    /* 0x2D0 */ struct Moby *moby;
    /* 0x2D4 */ u8 unk_2D4[4];
    /* 0x2D8 */ void *driver;
    /* 0x2DC */ VehicleExitGunnerView *gunner;
    /* 0x2E0 */ u8 unk_2E0[0x306 - 0x2E0];
    /* 0x306 */ s16 exit_counter;
} VehicleExitRecord;
extern struct MpRequestSlots mp_request_slots[];
extern u8 hero_value_decode_table[];
__asm__(".extern D_L39_00243F20, 16");
extern s32 world_up_mp[2];
extern void vec_set_length(void *, void *, f32);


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

/*
 * Returns 1 when the hero's +0x2530 object has its byte +0x27B set and the encrypted state equals
 * st.
 */
static __inline__ s32 IsState_00667700(struct MpHero *ratchet, u32 state) {
    u8 result;

    if (ratchet->own_camera != 0) {
        result = 0;
        if ((((u8 *)ratchet->own_camera))[0x27B] != 0 && (Dec_00667700(&ratchet->state) ^ state) == 0) {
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
void vehicle_remove_driver(VehicleExitRecord *vehicle, struct MpHero *player, s32 clear_flag) {
    u8 saved_flag;

    saved_flag = player->can_look;
    vehicle->driver = 0;
    if (player != 0) {
        player->unk_2578 = vehicle->moby;
        player->timer_360 = 0x32;
        mp_request_slots[player->player_index].unk_00 = 5;
        mp_request_slots[player->player_index].left_slot = 10;
        player->vehicle = 0;
        player->vehicle_mode = 0;
        *(s32 *)&player->rotation.x = 0;
        *(s32 *)&player->rotation.y = 0;
        if (!(u8)IsState_00667700(player, 0x31)) {
            (((struct GuberVtable *) player->vtable)->set_state)(player, 0, 1, 0, 1);
            if (clear_flag != 0) {
                player->can_look = 0;
            } else {
                player->can_look = saved_flag;
            }
        }
        vehicle->exit_counter++;
        if (vehicle->exit_counter >= 4) {
            vehicle->exit_counter = 0;
        }
        if (player->is_local != 0) {
            u32 buf[4] __attribute__((aligned(16)));
            vec_set_length(buf, world_up_mp, player->look_eye_height);
            vec_add_ab(&player->look_eye, &player->position, buf);
        }
    }
    if (vehicle->gunner != 0) {
        vehicle->moby->parent = vehicle->gunner->parent;
    } else {
        vehicle->moby->pending_flags &= 0xF7;
        vehicle->moby->pending_flags &= 0xEF;
        vehicle->moby->parent = 0;
    }
}
/* localdecomp:end func_L39_00667700 */
