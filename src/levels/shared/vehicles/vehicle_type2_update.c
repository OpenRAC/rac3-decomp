#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/sound.h"
#include "structs/globals_movie.h"
#include "structs/vehicles_types.h"

/* declared by functions of L39_0052BCA8.c, which this file was cut from */
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L39_0052BDB8 */
#include "vu0.h"
__asm__(".extern D_L39_00241120, 16");
__asm__(".extern D_L39_0024AAB0, 8");
__asm__(".extern D_L39_0024AAC0, 8");
__asm__(".extern D_L39_0024AAD0, 4");
extern s32 *mp_local_player_count;
extern u8 hero_value_decode_table[];
__asm__(".extern D_L39_0024AAF0, 16");
__asm__(".extern D_L39_0024AB00, 16");
__asm__(".extern D_L39_00242930, 16");
extern vu0_v4 vehicle_type2_driver_offset __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024AB00 __attribute__((section(".sdata")));
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern u8 vehicle_type2_camera_eye_offset[] __attribute__((section(".sdata")));
extern vu0_v4 D_L39_0024AAC0[] __attribute__((section(".sdata")));
extern f32 D_L39_0024AAD0;
extern struct MpPlayerSettings mp_player_settings;
typedef struct {
    s32 collector_uid;
    u8 unk_04[0x10];
    VehicleType2UpdateHeroVtable *vtable;
    u8 unk_18[0x88];
    vu0_v4 position;
    vu0_v4 rotation;
    u8 unk_C0[0x11C2];
    u16 unk_1282;
    u8 unk_1284[0x760];
    u8 state;
    u8 unk_19E5[0x1];
    u8 unk_19E6;
    u8 unk_19E7[0x2D];
    u8 is_local;
    u8 unk_1A15[0xAB4];
    u8 player_index;
    u8 unk_24CA[0x66];
    VehicleType2UpdateHeroCamera *own_camera;
    u8 unk_2534[0x10];
    s32 unk_2544;
} Type2Driver;
typedef struct {
    u8 unk_00[0xB0];
    vu0_v4 pos;
    u8 unk_C0[0x144];
    f32 target_z;
    f32 target;
    u8 unk_20C[0x24];
    vu0_v4 position;
    u8 unk_240[0x4];
    f32 unk_244;
    f32 rotation_z;
    u8 unk_24C[0x4];
    vu0_v4 unk_250;
    vu0_v4 rotation;
    u8 unk_270[0x18];
    u8 rate[16];
    f32 target2;
    u8 unk_29C[0x34];
    VehicleType2UpdateView *unk_2D0;
    u8 unk_2D4[0x4];
    Type2Driver *ratchet;
    u8 unk_2DC[0x1C];
    u32 unk_2F8;
} Type2Vehicle;
typedef struct {
    u8 *unk_00;
    u8 unk_04[0x6C];
    f32 health;
    s16 max_health;
    u8 unk_76[0x8];
    u8 life_state;
    u8 unk_7F[0x1];
    f32 aim_height;
    u8 unk_84[0x1E];
    u8 unk_A2;
    u8 unk_A3[0x1D];
    Type2Driver *driver;
    u8 unk_C4[0xC];
    u8 layer[16];
    u8 unk_E0[0x58];
    f32 unk_138;
    u8 unk_13C[0x14];
    u8 layer2[16];
    u8 unk_160[0x58];
    f32 unk_1B8;
    u8 unk_1BC[0x24];
    f32 unk_1E0;
    u8 unk_1E4[0x4];
    f32 vel_x;
    u8 unk_1EC[0x8];
    s32 slot;
    Type2Vehicle *vehicle;
    s32 player;
    u8 unk_200[16];
    u8 unk_210[0x20];
    u8 position[16];
    u8 unk_240[0x4C];
    s32 moby;
    u8 unk_290[0x20];
    f32 unk_2B0;
    f32 unk_2B4;
    f32 unk_2B8;
    u8 unk_2BC[0x4];
    vu0_v4 unk_2C0;
    vu0_v4 unk_2D0;
    s16 unk_2E0;
    s16 unk_2E2;
    void (*unk_2E4)(void);
    u8 unk_2E8[0x38];
    f32 unk_320;
    f32 length;
    u8 unk_328[0x4];
    s32 player_index;
    u8 unk_330[0x8];
    s32 unk_338;
} Type2VehiclePvars;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 position;
    u8 state;
    u8 unk_21[0x3];
    u8 *pclass;
    u8 unk_28[0x8];
    u8 update_dist;
    u8 unk_31[0x1];
    s16 draw_dist;
    u16 mode_flags;
    u8 unk_36[0x2C];
    u8 lod_dist;
    u8 unk_63[0x5];
    Type2VehiclePvars *pvars;
    u8 unk_6C[0x24];
    Type2Vehicle *vehicle;
    u8 unk_94[0x2A];
    u8 pending_flags;
    u8 unk_BF[0x1];
    u8 unk_C0[16];
    u8 unk_D0[0x20];
    vu0_v4 rotation;
} Type2VehicleMoby;


/* Decodes one of the hero's scrambled bytes-to-word fields: picks 8 key bytes from the table
   `hero_value_decode_table` using the byte at q and q's address, XORs them with that address and returns
   the second word. Returns 0 when the byte at q is 0. */
static __inline__ u32 Dec_0052BDB8(u8 *field, VehicleType2UpdateHeroValueBuf *decode_buf) {
    u32 value;
    s32 n;
    s32 m;
    s32 k;
    s32 i;
    u8 *d;

    if (*field == 0) {
        value = 0;
    } else {
        n = *field;
        m = n + 1;
        k = ((s32)field - n) & 7;
        d = decode_buf->b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        decode_buf->w[0] ^= (u32)field;
        decode_buf->w[1] ^= decode_buf->w[0];
        value = decode_buf->w[1];
    }
    return value;
}

/* Returns 1 when the object at the hero's 0x2530 has its byte 0x27B set and the scrambled field
   at hero+0x19E4 decodes to the given value (probably the hero's state). */
static __inline__ s32 IsState_0052BDB8(Type2Driver *ratchet, u32 state, VehicleType2UpdateHeroValueBuf *decode_buf) {
    u8 r;

    if (ratchet->own_camera != 0) {
        r = 0;
        if (ratchet->own_camera->unk_27B != 0 && (Dec_0052BDB8(&ratchet->state, decode_buf) ^ state) == 0) {
            r |= 1;
        }
    } else {
        r = 0;
    }
    return r;
}
extern void moby_remove(void *);
extern f32 height_above_ground(void *, void *, void *);
extern void autoaim_table_add(void *, s32);
extern void vehicle_type2_reset(void *);
extern void vehicle_class_register(s32, void (*)(void *), s32, s32, s32, s32, s32, s32);
extern Type2Vehicle *vehicle_create(f32, s32, void *, u32, s32, s32);
extern s32 hero_local_index(void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void fps_cam_init(void *, void *, void *, f32, f32);
extern void camera_scripted_set_mp(s32, void *, void *, s32, s32, s32);
extern f32 vec_length(void *);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(void *);
extern void vec_move_towards(void *, void *, f32);
extern void angle_spring(void *, void *, void *, f32, f32, f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void reticle_marker_add(s32, void *, u32, void *, s32, f32, f32, s32, s32, f32, f32, f32, f32, f32);
extern void moby_aim_point_mp(s32, void *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 vec_distance(void *, void *);
extern void vehicle_guber_event_new(void *, s32, s32, s32);
extern void vehicle_spawn_smoke(void *, void *);
extern void sound_stop_mp(s32);
extern void vehicle_type2_release_driver(void *);
extern void vehicle_type2_camera_update(void *);
extern void vehicle_type2_animate(void *);
extern void vehicle_type2_fire(void *);
extern void vehicle_type2_seat_driver(void *);
extern void mp_auto_aim_search(void);
extern u8 mp_sound_block[];

/* Update of a multiplayer vehicle (guber type 2). Sets it up, waits for a driver, rises to its
   riding height when a local driver boards, then drives it, follows the network state for a
   remote driver, draws the lock-on markers and releases the driver when they leave. */
void vehicle_type2_update(Type2VehicleMoby *moby) {
    Type2VehiclePvars *pvars = moby->pvars;
    Type2Vehicle *vehicle = pvars->vehicle;
    Type2Driver *driver;
    vu0_v4 offset;
    VehicleType2UpdateHeroValueBuf scratch;
    vu0_v4 target_pos;

    if (pvars->unk_A2 == 1) {
        moby_remove(moby);
        return;
    }
    driver = 0;
    if (vehicle != 0) {
        driver = vehicle->ratchet;
        if (driver != 0) {
            pvars->driver = driver;
        }
    }
    if (*mp_local_player_count >= 2) {
        moby->lod_dist = 1;
    }
    switch (moby->state) {
    case 0: {
        Type2VehiclePvars *t = moby->pvars;
        t->unk_00 = &t->health;
        moby->mode_flags |= 0x5020;
        t->max_health = 0x32;
        t->life_state = 3;
        t->health = 50.0f;
        t->aim_height = 2.0f;
        moby->pclass[0x46] = 5;
        height_above_ground(&moby->position, moby, &moby->position);
        moby->pending_flags &= 0xE7;
        autoaim_table_add(moby, -1);
        vehicle_class_register(2, vehicle_type2_reset, 0, 0, 0, 0, 0, 0);
        vehicle = vehicle_create(2.0f, 2, moby, 0xFFFFFFFF, 0xBB8, 0x17100008);
        t->vehicle = vehicle;
        moby->vehicle = vehicle;
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        vehicle_type2_reset(moby);
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
    case 5:
        if (moby->state == 1) {
            if (hero_local_index(vehicle->ratchet) >= 0) {
                vec_rotate_by_matrix(&scratch.v, &vehicle_type2_driver_offset, moby->unk_C0);
                vec_add_ab(&scratch.v, &scratch.v, &moby->position);
                driver->vtable->unk_34(driver, 0x8F, 1, 0, 1);
                pvars->player = driver->player_index;
                camera_scripted_set_mp(driver->player_index, driver->own_camera, &driver->own_camera->facing, 3, 0x3C, 0);
                vec_rotate_by_matrix(&target_pos, vehicle_type2_camera_eye_offset, moby->unk_C0);
                vec_add_ba(&target_pos, &target_pos, &moby->position);
                fps_cam_init(pvars->unk_200, &target_pos, moby, moby->rotation.z, 0.0f);
                pvars->unk_2E0 = 1;
                if (mp_player_settings.time[vehicle->ratchet->unk_2544] == 0) {
                    pvars->unk_2E0 = 9;
                }
                pvars->unk_2B4 = 1.0471976f;
                pvars->unk_2B8 = -0.87266463f;
                pvars->unk_2D0.y = D_L39_0024AAD0 * 0.017453292f;
                pvars->unk_320 = 120.0f;
                pvars->length = vec_length(D_L39_0024AAC0);
                pvars->unk_2E2 = driver->unk_1282;
                pvars->player_index = driver->player_index;
                pvars->unk_338 = driver->unk_2544;
                pvars->unk_2E4 = mp_auto_aim_search;
                pvars->unk_2C0 = D_L39_0024AAC0[0];
                pvars->unk_2D0 = zero_vector;
                moby_set_state(moby, 2, -1);
                break;
            } else {
                if (vehicle->ratchet != 0) {
                    vehicle->unk_250 = moby->position;
                    vec_rotate_by_matrix(&offset, &D_L39_0024AB00, moby->unk_C0);
                    vec_add_ab(&vehicle->unk_250, &vehicle->unk_250, &offset);
                    vehicle->rotation = moby->rotation;
                    vehicle->ratchet->vtable->unk_34(vehicle->ratchet, 0x8F, 1, 0, 1);
                    moby_set_state(moby, 3, -1);
                }
            }
        }
        if (fabs_asm(moby->position.z - vehicle->target2 + 1.0f) > 0.01f) {
            approach_eased(&moby->position.z, &pvars->vel_x, vehicle->target2 - 1.0f, 0.00080000004f, 0.00080000004f, 0.040000003f);
        }
        break;
    case 2:
        /* State 2: rise to the vehicle's height while the driver already has control; state 4
           starts once it is there. */
        if (moby_state_entered(moby) != 0) {
            moby_play_sound_mp(3, 0, moby);
            pvars->unk_1E0 = 0;
        }
        approach_eased(&moby->position.z, &pvars->vel_x, vehicle->target2, 0.0024f, 0.0024f, 0.120000005f);
        if (vehicle->ratchet == 0 || (u8)IsState_0052BDB8(vehicle->ratchet, 0x31, &scratch)) {
            if (vehicle->ratchet != 0 && (u8)IsState_0052BDB8(vehicle->ratchet, 0x31, &scratch) && vehicle->ratchet->is_local != 0) {
                vehicle_guber_event_new(vehicle, vehicle->ratchet->collector_uid, 4, -1);
            }
            vehicle_type2_release_driver(moby);
            moby_set_state(moby, 1, -1);
            if (pvars->slot != -1) {
                struct SoundSlot *sound_slot = (struct SoundSlot *)(mp_sound_block + pvars->slot * 128);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop_mp(pvars->slot);
                }
            }
            pvars->slot = -1;
        } else {
            ((void (*)(void *, s32))vehicle_type2_camera_update)(moby, 0);
            vehicle_type2_animate(moby);
            vehicle_type2_fire(moby);
            vehicle_type2_seat_driver(moby);
            if (fabs_asm(moby->position.z - vehicle->target2) <= pvars->vel_x) {
                moby_set_state(moby, 4, -1);
            }
        }
        break;
    case 3:
        /* State 3: a remote player drives, so ease towards the received position and yaw. */
        vec_move_towards(&moby->position, &vehicle->pos, 0.040000003f);
        angle_spring(&moby->rotation.z, vehicle->rate, 0, vehicle->target, 0.036000002f, 0.21600002f, 0.06283186f);
        if (vehicle->ratchet == 0) {
            moby_set_state(moby, 1, -1);
        } else {
            vec_rotate_by_matrix(&scratch.v, &vehicle_type2_driver_offset, moby->unk_C0);
            vec_add_ab(&scratch.v, &scratch.v, &moby->position);
            vehicle->unk_250 = scratch.v;
            vehicle->ratchet->position = scratch.v;
            vehicle->rotation = moby->rotation;
            vehicle->ratchet->rotation = moby->rotation;
        }
        pvars->unk_138 = vehicle->target_z;
        pvars->unk_1B8 = vehicle->target_z;
        joint_layer_drive(moby, pvars->layer, 2, 0.014400001f, 0.15f);
        joint_layer_drive(moby, pvars->layer2, 3, 0.014400001f, 0.15f);
        break;
    case 4:
        if (vehicle->unk_2D0->unk_BC == 10) break;
        if (pvars->unk_2B0 >= 0.9f) {
            f32 t;
            f32 target_distance;
            u32 marker_color;
            reticle_marker_add(pvars->player, moby, 0x600F0FFF, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            moby_aim_point_mp(pvars->moby, &scratch.v, 0);
            t = (pvars->unk_2B0 - 0.9f) / (1.0f - 0.9f);
            if (t > 1.0f) {
                t = 1.0f;
            } else if (t < 0.0f) {
                t = 0.0f;
            }
            marker_color = colour_lerp(0xFF0FFFFF, 0xFF0F0FFF, t);
            target_distance = vec_distance(pvars->position, &scratch.v);
            reticle_marker_add(pvars->player, moby, marker_color, &scratch.v, 0x26, fabs_asm(0.9f - target_distance / 150.0f * 0.65f), 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        } else {
            reticle_marker_add(pvars->player, moby, 0x600FFF0F, 0, 0x21, 1.0f, 0.0f, -1, 4, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
        if (vehicle->ratchet == 0 || (u8)IsState_0052BDB8(vehicle->ratchet, 0x31, &scratch) || (Dec_0052BDB8(&vehicle->ratchet->unk_19E6, &scratch) ^ 0x14) == 0) {
            if (vehicle->ratchet != 0 && vehicle->ratchet->is_local != 0 &&
                ((u8)IsState_0052BDB8(vehicle->ratchet, 0x31, &scratch) || (Dec_0052BDB8(&vehicle->ratchet->unk_19E6, &scratch) ^ 0x14) == 0)) {
                vehicle_guber_event_new(vehicle, vehicle->ratchet->collector_uid, 4, -1);
            }
            vehicle_type2_release_driver(moby);
            moby_set_state(moby, 1, -1);
            if (pvars->slot != -1) {
                struct SoundSlot *sound_slot = (struct SoundSlot *)(mp_sound_block + pvars->slot * 128);
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop_mp(pvars->slot);
                }
            }
            pvars->slot = -1;
        } else {
            ((void (*)(void *, s32))vehicle_type2_camera_update)(moby, 1);
            vehicle_type2_animate(moby);
            vehicle_type2_fire(moby);
            vehicle_type2_seat_driver(moby);
            vehicle->position = moby->position;
            vehicle->rotation_z = moby->rotation.z;
            vehicle->unk_244 = pvars->unk_1E0;
            vehicle->unk_2F8 |= 0x800;
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke(vehicle, moby);
}
/* localdecomp:end func_L39_0052BDB8 */
