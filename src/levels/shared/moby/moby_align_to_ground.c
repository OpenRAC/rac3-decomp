#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_align_to_ground.h"
#include "structs/moby.h"
#include "structs/moby_types.h"


/* declared by functions of L09_003CAC70.c, which this file was cut from */
extern s32 level_current;
extern f32 vec_distance_squared(void *, void *);
extern void hover_vehicle_reset(u8 *);
extern void hover_vehicle_seat_hero(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void vec_set_length(void *, void *, f32);

/* localdecomp:start func_L09_003CB6C0 */
#include "vu0.h"

extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec3_cross(void *, void *, void *);
extern void matrix_to_angles(void *, void *);
extern u8 coll_hit_normal[];

/* Tilts the moby to match the ground: casts a ray from one unit up its up axis to one unit down
   and, on a hit, takes the surface normal as its new up axis and rebuilds its rotation. */
void moby_align_to_ground(struct Moby *moby) {
    vu0_v4 normal;
    vu0_v4 from;
    vu0_v4 to;

    from = moby->position;
    vec_add_ba(&from, &from, &moby->matrix[2]);
    to = moby->position;
    vec_scale(&normal, &moby->matrix[2], -2.0f);
    vec_add_ab(&to, &to, &normal);
    if (coll_line(&from, &to, 4, moby, 0) != 0) {
        vec_set_length(&normal, coll_hit_normal, 1.0f);
        moby->matrix[2] = normal;
        vec3_cross(&moby->matrix[1], moby->matrix, &moby->matrix[2]);
        vec3_cross(moby->matrix, &moby->matrix[2], &moby->matrix[1]);
        matrix_to_angles(moby->matrix, &moby->rotation);
    }
}
/* localdecomp:end func_L09_003CB6C0 */

/* localdecomp:start func_L09_003CB7B0 */
#include "vu0.h"


extern HoverVehicleMoby *moby_array;
extern s32 game_mode_current;
extern u8 annihilation_alt_scale_flag __attribute__((section(".data")));
extern f32 annihilation_alt_health_scale;
extern f32 challenge_health_scale_by_level[];
extern f32 hover_vehicle_max_health;
extern f32 hover_vehicle_max_health_level18;
extern HoverVehicleMotion hover_vehicle_motion_low[];
extern HoverVehicleMotion hover_vehicle_motion_high[];
extern u8 D_L09_002BB320[];
extern u8 D_L09_002BB3AC[];
extern s32 hero_state[];
extern u8 camera_transform_tyhrranosis[];
extern struct { u8 pad[0x1A4]; u32 w1A4; } *hero_pad;

extern s32 level_chunk_is_current_at(void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 challenge_mode_active(void);
extern void fill_words(void *, s32, s32);
extern void moby_align_to_ground(struct Moby *);
extern void joint_layer_hook(void *, s32, void *);
extern void (**class_vtable_get_kind0(s32, s32))(void *);
extern void hover_vehicle_gunner_anim_update(void *);
extern void hover_vehicle_physics_update(void *);
extern void hover_vehicle_parts_update(void *);
extern void hover_vehicle_driver_fire(void *);
extern void hover_vehicle_dismount_hero(u8 *);
extern void hover_vehicle_try_mount(u8 *);
extern void hero_death_done(void);
extern void hover_vehicle_auto_turret_update(void *);
extern void hover_vehicle_damage_update(void *);
extern void skill_point_award(s32);
extern void moby_ground_probe(void *);

/* Update function of the hover vehicle: hides or restores it, sets it up on first run, then by
   state (parked, driven, coasting after being left, respawning) runs mounting, physics, weapons,
   the gunner, damage and sounds. */
void hover_vehicle_update(HoverVehicleMoby *vehicle) {
    HoverVehiclePvars *pvars;
    HoverVehicleMotion *motion;
    struct Moby *gunner;
    f32 health_scale;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    void (**handler)(void *);

    if (level_chunk_is_current_at(vehicle->pos) == 0) {
        return;
    }
    pvars = vehicle->sub;
    if (pvars->unk_62 == 1) {
        moby_remove(vehicle);
        return;
    }
    if (game_mode_current == 2) {
        if ((*(u8 *)&vehicle->mode_flags ^ 1) & 1) {
            vehicle->collision = 0;
            vehicle->mode_flags = (vehicle->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(vehicle, 1);
            pvars->unk_7D0 = 1;
        }
    } else if (pvars->unk_7D0 != 0) {
        vehicle->mode_flags &= ~0x41;
        vehicle->mode_flags |= vehicle->pclass->unk_44 & 0x1000;
        vehicle->collision = vehicle->pclass->collision;
        pvars->unk_7D0 = 0;
    }
    motion = pvars->motion_table;
    switch (vehicle->state) {
    case 0:
        for (i = 0; i < 7; i++) {
            if (pvars->unk_7B4[i] != -1) {
                struct Moby *q = &moby_array[pvars->unk_7B4[i]];
                q->collision = 0;
                q->mode_flags |= 0x41;
            }
        }
        vehicle->pclass->unk_46 = 13;
        pvars->unk_00 = &vehicle->sub->health;
        vehicle->mode_flags |= 0x5020;
        health_scale = 1.0f;
        if (challenge_mode_active()) {
            v = level_current;
            if (v == 7 && annihilation_alt_scale_flag != 0) {
                health_scale = annihilation_alt_health_scale;
            } else {
                health_scale = challenge_health_scale_by_level[v];
            }
        }
        if (level_current == 0x12) {
            pvars->health = hover_vehicle_max_health_level18 * health_scale;
            pvars->max_health = pvars->health;
        } else if (level_current == 0x14) {
            pvars->health = 200.0f * health_scale;
            pvars->max_health = pvars->health;
        } else {
            pvars->health = hover_vehicle_max_health * health_scale;
            pvars->max_health = pvars->health;
        }
        pvars->unk_3E = 3;
        pvars->unk_40 = 0.95f;
        vehicle->draw_dist = 0x1FF;
        vehicle->update_dist = 0xFF;
        if (pvars->gunner_moby_index != -1) {
            gunner = &moby_array[pvars->gunner_moby_index];
            moby_set_state((u8 *)gunner, 1, -1);
            gunner->mode_flags |= 0x100;
            gunner->scale = gunner->pclass->scale * 0.78f;
        }
        if (vehicle->pos[2] < 600.0f) {
            fill_words(hover_vehicle_motion_low, 0, 0x140);
            pvars->motion_table = hover_vehicle_motion_low;
        } else {
            fill_words(hover_vehicle_motion_high, 0, 0x140);
            pvars->motion_table = hover_vehicle_motion_high;
        }
        pvars->motion_table->unk_124 = 0;
        pvars->motion_table->vehicle = vehicle;
        pvars->unk_760 = 0;
        pvars->unk_764[0] = 0;
        pvars->unk_764[1] = 0;
        pvars->unk_764[2] = 0;
        pvars->unk_764[3] = 0;
        pvars->unk_764[4] = 0;
        pvars->unk_762 = 0;
        pvars->unk_778 = -1;
        pvars->unk_77C = -1;
        pvars->unk_780 = -1;
        pvars->unk_784 = -1;
        pvars->unk_788 = 2;
        for (n = 3; n >= 0; n--) {
            pvars->unk_790[n] = 0;
        }
        pvars->unk_75C = 0;
        pvars->unk_6DC = vehicle->pos[2];
        if (level_current == 0x15CC || level_current == 0xBC2 || level_current == 0x18) {
            pvars->unk_715 = 0;
            pvars->unk_720 = D_L09_002BB320;
        } else {
            pvars->unk_715 = 1;
            pvars->unk_720 = D_L09_002BB3AC;
        }
        hover_vehicle_reset((u8 *)vehicle);
        moby_align_to_ground(vehicle);
        pvars->motion_table->unk_E0 = *(vu0_q *)vehicle->pos;
        pvars->motion_table->rotation = vehicle->rotation;
        vehicle->scale = vehicle->pclass->unk_24 * 0.75f;
        for (j = 0; j < 17; j++) {
            if ((pvars->slots + j)->unk_01 == 0) {
                joint_layer_hook(vehicle, j, pvars->slots + j);
            }
        }
        if (pvars->unk_1D0 > 0) {
            handler = class_vtable_get_kind0(0x19E1, 0x6C);
            pvars->unk_1D0 = -1;
            pvars->unk_1DE = 5;
            pvars->unk_1DF = 0;
            (*handler)(vehicle);
        } else {
            if (pvars->gunner_moby_index != -1) {
                hover_vehicle_gunner_anim_update(vehicle);
            }
            moby_set_state((u8 *)vehicle, 1, -1);
        }
        break;
    case 2:
        hover_vehicle_seat_hero((u8 *)vehicle);
        hover_vehicle_physics_update(vehicle);
        hover_vehicle_parts_update(vehicle);
        if (pvars->gunner_moby_index == -1) {
            hover_vehicle_driver_fire(vehicle);
        }
        if (hero_pad->w1A4 & 0x10) {
            hover_vehicle_dismount_hero((u8 *)vehicle);
        }
        break;
    case 3:
        if (__builtin_fabsf(pvars->motion_table->unk_138) < 0.001f && __builtin_fabsf(pvars->unk_650) < 0.001f
            && __builtin_fabsf(pvars->unk_654) < 0.001f && __builtin_fabsf(pvars->unk_658) < 0.001f) {
            motion->unk_138 = 0.0f;
            qzero(&motion->unk_C0);
            moby_set_state((u8 *)vehicle, 1, -1);
        } else {
            hover_vehicle_physics_update(vehicle);
            hover_vehicle_parts_update(vehicle);
        }
    case 1:
        hover_vehicle_try_mount((u8 *)vehicle);
        break;
    case 4:
        if (vehicle->class_byte == 0) {
            if (hero_state[0] == 0x31) {
                hover_vehicle_dismount_hero((u8 *)vehicle);
                hero_death_done();
            }
            moby_set_state((u8 *)vehicle, 1, -1);
            if (pvars->gunner_moby_index != -1) {
                struct Moby *q = &moby_array[pvars->gunner_moby_index];
                q->mode_flags &= ~0x41;
                q->mode_flags |= q->pclass->mode_flags & 0x1000;
                q->collision = q->pclass->collision;
            }
        }
        break;
    }
    if (pvars->gunner_moby_index != -1) {
        if (pvars->unk_710 & 4) {
            hover_vehicle_auto_turret_update(vehicle);
        }
        hover_vehicle_gunner_anim_update(vehicle);
    }
    hover_vehicle_damage_update(vehicle);
    vehicle->counter++;
    if (pvars->motion_table != 0) {
        if (pvars->motion_table->unk_12A != 0) {
            pvars->motion_table->unk_12E = pvars->motion_table->unk_12A;
        }
        if (level_current == 0x12 && pvars->motion_table->unk_12A == 0 && pvars->motion_table->unk_12E > 100) {
            skill_point_award(0);
        }
    }
    if (vehicle->in_view != 0) {
        if (vec_distance_squared(camera_transform_tyhrranosis, vehicle->pos) < 484.0f) {
            moby_ground_probe(vehicle);
            vehicle->shadow_range = 20;
        }
    }
    hover_vehicle_sounds((struct Moby *)vehicle);
}
/* localdecomp:end func_L09_003CB7B0 */
