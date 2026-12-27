#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00531FB0 */
#include "vu0.h"


extern s32 *mp_local_player_count;
__asm__(".extern D_L39_0024BF5C, 4");
extern u8 *mp_moby_instances;
extern s32 current_level_mp;
extern f32 vehicle_type0_max_health;
extern f32 vehicle_type0_max_health_map18;
extern struct MpMatchSettings *mp_match_settings_ptr;
extern u8 vehicle_type0_handling_alt_maps[];
extern u8 vehicle_type0_handling_default[];
extern u8 mp_game_cameras[];

extern void moby_remove(void *);
extern void autoaim_table_add(void *, s32);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_type0_animate(void);
extern void vehicle_type0_passenger_turret(void);
extern void vehicle_type0_hit_shake(void);
extern void vehicle_type0_reset(void *);
extern void vehicle_type0_drive(void);
extern void vehicle_type0_drive_remote(void);
extern void vehicle_type0_driver_fire(void);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern s32 vehicle_create(s32, void *, u32, s32, s32, f32);
extern void moby_align_to_ground(void *);
extern void joint_layer_hook(struct Moby *, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void camera_end_current(s32, s32);
extern f32 angle_sub(f32, f32);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_type0_sound_update(void *);


/* Update of a multiplayer vehicle (guber type 0): on first run registers the type's callbacks,
   creates the vehicle record and picks the handling table by map; afterwards, with no passenger,
   it eases the turret view back, and plays the vehicle sounds. */
void vehicle_type0_update(struct Moby *moby) {
    VehicleType0UpdateVehicleType0Vars *pvars = moby->pvar;
    VehicleType0UpdateVehicle *vehicle;
    s32 i;
    s32 camera_player;
    s32 frames_left;
    s32 yaw_frames;
    f32 yaw_diff;
    f32 v;
    f32 w;

    if (pvars->unk_62 == 1) {
        moby_remove(moby);
        return;
    }
    vehicle = pvars->unk_6D0;
    if (*mp_local_player_count >= 2) {
        moby->lod_dist = 0x10;
    }
    switch (moby->state) {
    case 0: {
        u8 *pos = &moby->position;
        s32 *compression = pvars->unk_790;
        s32 *attached_ids = pvars->unk_7B4;
        s32 j;

        u8 *moby_base = mp_moby_instances;
        s32 lvl;
        s32 record;
        s32 lvl2;

        for (i = 0; i < 7; i++) {
            if (attached_ids[i] != -1) {
                struct Moby *e = moby_base + (attached_ids[i] << 8);
                e->collision = 0;
                e->mode_flags |= 0x41;
            }
        }
        lvl = current_level_mp;
        pvars->unk_00 = (u8 *)moby->pvar + 0x30;
        moby->mode_flags |= 0x5020;
        if (lvl == 0x12) {
            f32 t = vehicle_type0_max_health_map18;
            pvars->health = t;
            pvars->max_health = t;
        } else if (lvl == 0x14) {
            f32 t = 200.0f;
            pvars->health = t;
            pvars->max_health = t;
        } else {
            f32 t = vehicle_type0_max_health;
            pvars->health = t;
            pvars->max_health = t;
        }
        pvars->life_state = 3;
        pvars->aim_height = 0.95f;
        moby->draw_dist = 0x1FF;
        moby->update_dist = 0xFF;
        moby->pending_flags &= 0xE7;
        autoaim_table_add(moby, -1);
        position_snap_to_ground(moby, pos, 1.5f);
        vehicle_class_register(0, vehicle_type0_reset, vehicle_type0_drive, vehicle_type0_drive_remote, vehicle_type0_driver_fire,
                          vehicle_type0_animate, vehicle_type0_passenger_turret, vehicle_type0_hit_shake);
        record = vehicle_create(0, moby, 0xFFFFFFFF, 0xBB8, 0x8000000, 1.5f);
        pvars->unk_6D0 = (u8 *)record;
        *(s32 *)&moby->guber = record;
        pvars->unk_778[0] = -1;
        pvars->unk_778[1] = -1;
        pvars->unk_778[2] = -1;
        pvars->unk_778[3] = -1;
        pvars->unk_788 = 2;
        for (i = 3; i >= 0; i--) {
            compression[i] = 0;
        }
        pvars->unk_75C = 0;
        lvl2 = current_level_mp;
        pvars->position_z = moby->position.z;
        if (lvl2 == 0x15CC || lvl2 == 0xBC2 || lvl2 == 0x18) {
            pvars->unk_715 = 0;
            pvars->unk_720 = vehicle_type0_handling_alt_maps;
        } else {
            pvars->unk_715 = 1;
            pvars->unk_720 = vehicle_type0_handling_default;
        }
        vehicle_type0_reset(moby);
        moby_align_to_ground(moby);
        ((VehicleType0UpdateVehicleType0VarsUnk6D0 *)pvars->unk_6D0)->unk_290 = *(vu0_q *)&moby->position;
        ((VehicleType0UpdateVehicleType0VarsUnk6D0 *)pvars->unk_6D0)->unk_2A0 = *(vu0_q *)&moby->rotation;
        moby->scale = moby->pclass->scale * 0.75f;
        for (j = 0; j < 17; j++) {
            if (((u8 *)pvars)[0x1E1 + j * 0x40] == 0) {
                joint_layer_hook(moby, j, (u8 *)pvars + 0x1E0 + j * 0x40);
            }
        }
        moby_set_state(moby, 1, -1);
        if (pvars->unk_748 != 0) {
            if (mp_match_settings_ptr->options.vehicles[0] == 0) {
                pvars->unk_748 = 0;
            }
            if (pvars->unk_748 != 0) {
                break;
            }
        }
        moby->class_byte = 8;
        break;
    }
    case 1:
        if (vehicle->unk_2DC == 0) {
            camera_player = pvars->unk_72C;
            if (camera_player >= 0) {
                if (camera_player != 0x63) {
                    camera_end_current(camera_player, 0);
                }
                yaw_diff = angle_sub(pvars->unk_724, moby->rotation.z);
                yaw_frames = fabs_asm(yaw_diff);
                pvars->unk_738 = yaw_diff;
                pvars->unk_72C = -1;
                frames_left = (yaw_frames * 5 + 2) / 6;
                pvars->unk_730 = frames_left;
                pvars->unk_734 = pvars->unk_728 / (f32)frames_left;
                pvars->unk_73C = fabs_asm(yaw_diff / (f32)frames_left);
            }
        }
        frames_left = pvars->unk_730;
        if (frames_left >= 0) {
            pvars->unk_730 = frames_left - 1;
            v = pvars->unk_728;
            if (v > 0.0f) {
                pvars->unk_728 = v - pvars->unk_734;
                if (pvars->unk_728 < 0.0f) {
                    pvars->unk_728 = 0.0f;
                }
            } else if (v < 0.0f) {
                pvars->unk_728 = v - pvars->unk_734;
                if (pvars->unk_728 > 0.0f) {
                    pvars->unk_728 = 0.0f;
                }
            }
            quat_from_axis_rotation(&pvars->unk_5B0, 1, pvars->unk_728);
            pvars->unk_5F0 = pvars->unk_5B0;
            pvars->unk_724 = angle_add(moby->rotation.z, pvars->unk_738);
            w = pvars->unk_738;
            if (w > 0.0f) {
                pvars->unk_738 = w - pvars->unk_73C;
                if (pvars->unk_738 < 0.0f) {
                    pvars->unk_738 = 0.0f;
                }
            } else if (w < 0.0f) {
                pvars->unk_738 = w + pvars->unk_73C;
                if (pvars->unk_738 > 0.0f) {
                    pvars->unk_738 = 0.0f;
                }
            }
            yaw_diff = angle_sub(pvars->unk_724, moby->rotation.z);
            quat_from_axis_rotation(pvars->unk_570, 2, yaw_diff);
        }
        break;
    }
    if (moby->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras, &moby->position) < 484.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x14;
        }
    }
    vehicle_type0_sound_update(moby);
}
/* localdecomp:end func_L39_00531FB0 */
