#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/vehicles_types.h"

/*
 * NTSC-U version of `vehicle_update` in src/levels/shared/vehicles/vehicle_is_ridden.c: 60 Hz rate
 * 0.05f and timers 420/360.
 */
/* localdecomp:start func_L18_003539B0 */

typedef struct {
    char pad0[0x30];
    f32 unk_30;
    char pad34[0x80 - 0x34];
    s32 unk_80;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
    char pad6C[0x96 - 0x6C];
    s16 unk_96;
} Moby;

extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern void vehicle_hero_dismount_us(Moby *);
extern void hero_death_done_us(void);
extern void moby_set_state(void *, s32, s32);
extern void hero_change_state_us(s32, s32);
extern void vehicle_damage_update_us(struct Moby *);


extern struct Moby *vehicle_moby_instances_us;
extern s32 level_custom_gravity_vehicle_us;
extern u8 progress_flags_us[];
extern s32 hero_moby[];
extern s32 hero_state_us[];
extern u8 D_00142703[];
extern struct Pad *hero_pad_us;
extern u16 D_001A8B50[];
extern s32 D_L18_001DFCC0;
extern s32 D_L18_001DFCC8;
extern s32 D_L18_001DFD10;
extern u8 game_camera_block_l18_us[];
extern struct Hero hero_us;

extern void moby_remove_us(void *);
extern void mat3_identity_us(void *);
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern f32 jet_distance(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void help_queue_add(s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void vehicle_state_init_us(void *);
extern void vehicle_hero_dismount_second_us(void *);
extern void vehicle_update_riding_hero(void *);
extern void vehicle_drive_update_us(void *);
extern void vehicle_weapon_update_us(void *);
extern void vehicle_hover_bob_us(void *);
extern void vehicle_animate_parts_us(void *);
extern void vehicle_sound_update(void *);
extern void vehicle_drift_update_us(void *);

/* Main update of the rideable vehicle. Sets it up, scales it in, waits for the hero to come close
   and press the mount button, then drives, fires and lets him off; every frame it also handles
   damage, hover motion, sounds and the ground probe. */
void vehicle_update_us(struct Moby *obj) {
    VehicleUpdatePvars *v = obj->pvar;
    vu0_v4 a;
    vu0_v4 b[3];
    s32 i;
    s32 r;

    if (v->unk_62 == 1) {
        moby_remove_us(obj);
        return;
    }
    switch (obj->behavior) {
    case 0:
        for (i = 0; i < 18; i++) {
            s32 k = v->list[i];
            if (k != -1) {
                struct Moby *m = &vehicle_moby_instances_us[k];
                m->collision = 0;
                m->mode_flags |= 0x41;
            }
        }
        obj->update_dist = 0xFF;
        obj->draw_dist = 0x1FF;
        if (level_custom_gravity_vehicle_us != 0) {
            obj->mode_flags |= 0x100;
            mat3_identity_us(obj->matrix);
        }
        if (progress_flags_us[obj->mission + level_current_us * 16] & 0x80) {
            if (level_current_us == 11) {
                obj->position.x = 502.78f;
                obj->position.y = 201.07f;
                obj->position.z = 802.0f;
                gravity_direction_us(&obj->position, &a, 0);
                matrix_align_to_down(obj->matrix, &a, b);
            }
        }
        v->unk_384 = 0;
        vehicle_state_init_us(obj);
        v->unk_400 = *(vu0_q *)&obj->position;
        v->unk_410 = *(vu0_q *)&obj->rotation;
        v->unk_448 = 0;
        v->unk_432 = -1;
        v->unk_430 = -1;
        v->unk_431 = -1;
        v->unk_433 = -1;
        v->unk_434 = 2;
        v->unk_438 = 0;
        v->unk_382 = 0;
        break;
    case 1:
        if (v->unk_440 == 0) {
            s32 done = ((s32 (*)(void *))vehicle_drift_update_us)(obj);
            obj->scale += (obj->pclass->scale * 0.8f - obj->scale) * 0.05f;
            if (obj->pclass->scale * 0.8f * 0.98f < obj->scale && done != 0) {
                obj->scale = obj->pclass->scale * 0.8f;
                moby_set_state(obj, 0, 3);
            }
            break;
        }
        obj->scale = obj->pclass->scale * 0.8f;
        moby_set_state(obj, 0, 3);
        /* fallthrough */
    case 3:
        if (v->unk_440 == 0) {
            ((s32 (*)(void *))vehicle_drift_update_us)(obj);
        }
        if ((v->unk_440 != 0 && v->unk_444 == 3.0f) ||
            jet_distance(obj, (void *)hero_moby[0]) < v->unk_444) {
            if (D_L18_001DFCC0 >= 4 && D_L18_001DFCC8 >= 4 && hero_us.body_kind == 0 &&
                hero_us.state != 0x31 && v->unk_30 > 0.0f &&
                hero_us.guise_timer == 0) {
                if (v->unk_440 == 0) {
                    r = message_slot_show(0, 8, 0x855, 1, 0, 0, 0) != 0;
                }
                if (v->unk_440 != 0 || ((hero_pad_us->pressed & 0x10) && r)) {
                    hero_change_state_us(0x31, 0);
                    hero_anim_set(0xD, 0, 15.0f);
                    vehicle_update_riding_hero(obj);
                    hero_us.vehicle_moby = obj;
                    hero_us.body_moby->ray_coll = -1;
                    hero_us.camera_request = 0x1D;
                    moby_set_state(obj, 0, 4);
                    if (D_001A8B50[0] == 0) {
                        if (level_current_us == 0x12 || level_current_us == 0x1A) {
                            v->unk_448 = 420;
                        } else if (level_current_us == 0x1D) {
                            v->unk_448 = 360;
                        } else {
                            help_queue_add(0x14D0, 0x11A);
                        }
                    }
                    D_L18_001DFD10 = 2;
                }
            }
        }
        break;
    case 4:
        ((s32 (*)(void *))vehicle_drift_update_us)(obj);
        vehicle_update_riding_hero(obj);
        moby_set_state(obj, 0, 5);
        break;
    case 5:
        vehicle_drive_update_us(obj);
        vehicle_update_riding_hero(obj);
        if ((hero_pad_us->pressed & 0x10) && level_current_us != 11 && level_current_us != 20 &&
            v->unk_80 == 0) {
            moby_set_state(obj, 0, 6);
        } else if (v->group != -1) {
            moby_group_count(v->group, -1, 0);
            D_00142703[0] = 1;
            moby_set_state(obj, 0, 7);
        } else {
            vehicle_weapon_update_us(obj);
        }
        D_L18_001DFD10 = 2;
        break;
    case 6:
        vehicle_hero_dismount_us((Moby *)obj);
        ((s32 (*)(void *))vehicle_drift_update_us)(obj);
        moby_set_state(obj, 0, 3);
        break;
    case 7:
        vehicle_hero_dismount_second_us(obj);
        ((s32 (*)(void *))vehicle_drift_update_us)(obj);
        moby_set_state(obj, 0, 3);
        break;
    case 8:
        if (v->unk_80 != 0) {
            D_L18_001DFD10 = 2;
        }
        if (obj->class_byte == 0) {
            if (hero_state_us[0] == 0x31) {
                vehicle_hero_dismount_us((Moby *)obj);
                hero_death_done_us();
            }
            moby_set_state(obj, 0, 3);
        }
        break;
    }
    vehicle_damage_update_us(obj);
    if (obj->class_byte != 10) {
        vehicle_hover_bob_us(obj);
        vehicle_animate_parts_us(obj);
    }
    (obj->state_time)++;
    if (v->unk_448 != 0 && timer_tick_us(&v->unk_448) != 0) {
        help_queue_add(0x14D0, 0x11A);
    }
    vehicle_sound_update(obj);
    if (obj->class_byte != 10 && obj->in_view != 0) {
        if (vec_distance_squared(game_camera_block_l18_us, &obj->position) < 484.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 20;
        }
    }
    if (v->unk_382 != 0) {
        if (hero_us.ground_frames != 0 && hero_us.state_type != 20) {
            v->unk_382 = 0;
            D_L18_001DFD10 = 0;
        } else {
            D_L18_001DFD10 = 2;
        }
    }
}
/* localdecomp:end func_L18_003539B0 */
