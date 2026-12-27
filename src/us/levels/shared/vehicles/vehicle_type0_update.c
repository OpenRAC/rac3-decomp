#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_ui.h"
#include "structs/vehicles_types.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_00531968 */
#include "vu0.h"


extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_0024C05C, 4");
extern u8 *mp_moby_instances_us;
extern s32 current_level_mp_us;
extern f32 D_L39_0024AC40_00531968;
extern f32 vehicle_type0_max_health_map18_us;
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 vehicle_type0_handling_alt_maps_us[];
extern u8 vehicle_type0_handling_default_us[];
extern u8 mp_game_cameras_us[];

extern void moby_remove_us(void *);
extern void autoaim_table_add(void *, s32);
extern void position_snap_to_ground(void *, void *, f32);
extern void vehicle_type0_animate_us(void);
extern void vehicle_type0_passenger_turret_us(void);
extern void linked_objects_tuning_reset_us(void);
extern void vehicle_type0_reset(void *);
extern void vehicle_type0_drive_us(void);
extern void vehicle_type0_drive_remote_us(void);
extern void vehicle_type0_driver_fire_us(void);
extern void vehicle_class_register(s32, void *, void *, void *, void *, void *, void *, void *);
extern s32 vehicle_create_us(s32, void *, u32, s32, s32, f32);
extern void moby_align_to_ground(void *);
extern void joint_layer_hook(struct Moby *, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern void camera_end_current(s32, s32);
extern f32 angle_sub_us(f32, f32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_type0_sound_update(void *);


/* Update of a multiplayer vehicle (guber type 0): on first run registers the type's callbacks,
   creates the vehicle record and picks the handling table by map; afterwards, with no passenger,
   it eases the turret view back, and plays the vehicle sounds. */
void vehicle_type0_update_us(struct Moby *a0) {
    VehicleType0UpdateVehicleType0Vars *p = a0->pvar;
    VehicleType0UpdateVehicle *q;
    s32 i;
    s32 n;
    s32 cnt;
    s32 m;
    f32 f;
    f32 v;
    f32 w;

    if (p->unk_62 == 1) {
        moby_remove_us(a0);
        return;
    }
    q = p->unk_6D0;
    if (*mp_local_player_count_us >= 2) {
        a0->lod_dist = 0x10;
    }
    switch (a0->state) {
    case 0: {
        u8 *pos = &a0->position;
        s32 *arr = p->unk_790;
        s32 *ids = p->unk_7B4;
        s32 j;

        u8 *ents = mp_moby_instances_us;
        s32 lvl;
        s32 h;
        s32 lvl2;

        for (i = 0; i < 7; i++) {
            if (ids[i] != -1) {
                struct Moby *e = ents + (ids[i] << 8);
                e->collision = 0;
                e->mode_flags |= 0x41;
            }
        }
        lvl = current_level_mp_us;
        p->unk_00 = (u8 *)a0->pvar + 0x30;
        a0->mode_flags |= 0x5020;
        if (lvl == 0x12) {
            f32 t = vehicle_type0_max_health_map18_us;
            p->health = t;
            p->max_health = t;
        } else if (lvl == 0x14) {
            f32 t = 200.0f;
            p->health = t;
            p->max_health = t;
        } else {
            f32 t = D_L39_0024AC40_00531968;
            p->health = t;
            p->max_health = t;
        }
        p->life_state = 3;
        p->aim_height = 0.95f;
        a0->draw_dist = 0x1FF;
        a0->update_dist = 0xFF;
        a0->pending_flags &= 0xE7;
        autoaim_table_add(a0, -1);
        position_snap_to_ground(a0, pos, 1.5f);
        vehicle_class_register(0, vehicle_type0_reset, vehicle_type0_drive_us, vehicle_type0_drive_remote_us, vehicle_type0_driver_fire_us,
                          vehicle_type0_animate_us, vehicle_type0_passenger_turret_us, linked_objects_tuning_reset_us);
        h = vehicle_create_us(0, a0, 0xFFFFFFFF, 0xE10, 0x8000000, 1.5f);
        p->unk_6D0 = (u8 *)h;
        *(s32 *)&a0->guber = h;
        p->unk_778[0] = -1;
        p->unk_778[1] = -1;
        p->unk_778[2] = -1;
        p->unk_778[3] = -1;
        p->unk_788 = 2;
        for (i = 3; i >= 0; i--) {
            arr[i] = 0;
        }
        p->unk_75C = 0;
        lvl2 = current_level_mp_us;
        p->position_z = a0->position.z;
        if (lvl2 == 0x15CC || lvl2 == 0xBC2 || lvl2 == 0x18) {
            p->unk_715 = 0;
            p->unk_720 = vehicle_type0_handling_alt_maps_us;
        } else {
            p->unk_715 = 1;
            p->unk_720 = vehicle_type0_handling_default_us;
        }
        vehicle_type0_reset(a0);
        moby_align_to_ground(a0);
        ((VehicleType0UpdateVehicleType0VarsUnk6D0 *)p->unk_6D0)->unk_290 = *(vu0_q *)&a0->position;
        ((VehicleType0UpdateVehicleType0VarsUnk6D0 *)p->unk_6D0)->unk_2A0 = *(vu0_q *)&a0->rotation;
        a0->scale = a0->pclass->scale * 0.75f;
        for (j = 0; j < 17; j++) {
            if (((u8 *)p)[0x1E1 + j * 0x40] == 0) {
                joint_layer_hook(a0, j, (u8 *)p + 0x1E0 + j * 0x40);
            }
        }
        moby_set_state(a0, 1, -1);
        if (p->unk_748 != 0) {
            if (mp_match_settings_ptr_us->options.vehicles[0] == 0) {
                p->unk_748 = 0;
            }
            if (p->unk_748 != 0) {
                break;
            }
        }
        a0->class_byte = 8;
        break;
    }
    case 1:
        if (q->unk_2DC == 0) {
            n = p->unk_72C;
            if (n >= 0) {
                if (n != 0x63) {
                    camera_end_current(n, 0);
                }
                f = angle_sub_us(p->unk_724, a0->rotation.z);
                m = fabs_asm(f);
                p->unk_738 = f;
                p->unk_72C = -1;
                p->unk_730 = m;
                p->unk_734 = p->unk_728 / (f32)m;
                p->unk_73C = fabs_asm(f / (f32)m);
            }
        }
        cnt = p->unk_730;
        if (cnt >= 0) {
            p->unk_730 = cnt - 1;
            v = p->unk_728;
            if (v > 0.0f) {
                p->unk_728 = v - p->unk_734;
                if (p->unk_728 < 0.0f) {
                    p->unk_728 = 0.0f;
                }
            } else if (v < 0.0f) {
                p->unk_728 = v - p->unk_734;
                if (p->unk_728 > 0.0f) {
                    p->unk_728 = 0.0f;
                }
            }
            quat_from_axis_rotation_us(&p->unk_5B0, 1, p->unk_728);
            p->unk_5F0 = p->unk_5B0;
            p->unk_724 = angle_add_us(a0->rotation.z, p->unk_738);
            w = p->unk_738;
            if (w > 0.0f) {
                p->unk_738 = w - p->unk_73C;
                if (p->unk_738 < 0.0f) {
                    p->unk_738 = 0.0f;
                }
            } else if (w < 0.0f) {
                p->unk_738 = w + p->unk_73C;
                if (p->unk_738 > 0.0f) {
                    p->unk_738 = 0.0f;
                }
            }
            f = angle_sub_us(p->unk_724, a0->rotation.z);
            quat_from_axis_rotation_us(p->unk_570, 2, f);
        }
        break;
    }
    if (a0->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras_us, &a0->position) < 484.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x14;
        }
    }
    vehicle_type0_sound_update(a0);
}
/* localdecomp:end func_L39_00531968 */
