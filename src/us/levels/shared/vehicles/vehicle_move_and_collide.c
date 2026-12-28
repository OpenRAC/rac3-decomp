#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/vehicles_types.h"

/* NTSC-U version of `vehicle_state_init`: 60 Hz values (25, 60, pi/72 turn rate). */
/* localdecomp:start func_L18_00350948 */
extern void vec_set_length_us(void *, void *, f32);

extern s32 challenge_mode_active(void);
extern void joint_layer_hook(void *, s32, void *);
extern void mat3_identity_us(void *);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void vehicle_align_to_up(struct Moby *);
extern s32 level_current_us;
extern s32 D_001D545C_00350948;
__asm__(".extern D_001D545C_00350948, 16");
extern u8 annihilation_alt_scale_flag_us[];
extern f32 vehicle_health_scale_annihilation_alt_us;
extern f32 vehicle_health_scale_by_level_us[];
extern vu0_q vehicle_default_up_us __attribute__((section(".sdata")));
extern s32 level_custom_gravity_vehicle_us;
extern VehicleMoveAndCollideView vehicle_gravity_center_us __attribute__((section(".sdata")));

/* Initializes the vehicle: clears its motion, sets health by level (scaled in challenge mode),
   sets up its joints and, on round worlds, its up direction from the planet's center. */
void vehicle_state_init_us(void *arg) {
    struct Moby *o = arg;
    struct VehicleVars *v = o->pvar;
    f32 scale;
    s32 level;
    s32 id;
    s32 i;
    VehicleMoveAndCollideView d;

    scale = 1.0f;
    o->pclass->kind = 13;
    *(s32 *)&v->unk_350 = 0;
    qzero(&v->drift_offset);
    v->unk_354 = 0;
    qzero(&v->unk_2A0);
    qzero(&v->unk_2B0);
    qzero(&v->unk_3F0);
    if (challenge_mode_active() != 0) {
        level = level_current_us;
        scale = level == 7 && annihilation_alt_scale_flag_us[0] ? vehicle_health_scale_annihilation_alt_us : vehicle_health_scale_by_level_us[level];
    }
    id = D_001D545C_00350948;
    if (id == 0x12) {
        s32 n = scale * 400.0f;
        v->damage.max_health = n;
        v->damage.health = n;
    } else if (id == 0x14) {
        v->damage.max_health = 400;
        v->damage.health = 400.0f;
    } else if (id == 0x1A) {
        s32 n = scale * 300.0f;
        v->damage.max_health = n;
        v->damage.health = n;
    } else if (id == 0x1D) {
        s32 n = scale * 100.0f;
        v->damage.max_health = n;
        v->damage.health = n;
    } else {
        s32 n = scale * 150.0f;
        v->damage.max_health = n;
        v->damage.health = n;
    }
    v->damage.life_state = 3;
    v->damage.team = 1;
    v->damage.look_distance = 30;
    v->damage.look_height = 32;
    o->scale = o->pclass->scale * 0.8f;
    v->position_z = o->position.z;
    qzero(&v->angles);
    v->rotor_speed = DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME;
    v->unk_3AC = -1;
    v->count = 8;
    v->timer_3D8 = 25;
    v->unk_3DC = 5;
    v->unk_3E0 = 60;
    v->rotor_angle = 0.0f;
    v->rotor_angle2 = 0.0f;
    v->unk_394 = 0.0f;
    v->unk_39C = 0.0f;
    v->unk_398 = 0.0f;
    v->unk_3A0 = 0.0f;
    v->unk_360 = 0.0f;
    v->unk_364 = 0.0f;
    v->direction_3A4 = 0.0f;
    v->direction_3A8 = 0.0f;
    v->joint = 0;
    v->unk_381 = 0;
    v->unk_3B8 = 0;
    v->timer_37E = 0;
    v->unk_374 = 0;
    v->unk_378 = 0;
    v->unk_37C = 0;
    v->unk_3E4 = 0;
    v->unk_3E8 = 0;
    for (i = 0; i < 2; i++) {
        if (((u8 *)v)[0x91 + i * 0x40] == 0) {
            joint_layer_hook(o, i + 4, (u8 *)v->unk_90 + i * 0x40);
        }
        if (((u8 *)v)[0x111 + i * 0x40] == 0) {
            joint_layer_hook(o, i + 2, (u8 *)&v->unk_E0[48] + i * 0x40);
        }
        if (((u8 *)v)[0x191 + i * 0x40] == 0) {
            joint_layer_hook(o, i + 9, (u8 *)&v->unk_160[48] + i * 0x40);
        }
    }
    mat3_identity_us(&v->unk_2D0);
    *(vu0_q *)&v->unk_3C0 = vehicle_default_up_us;
    v->reversing = level_custom_gravity_vehicle_us == 0;
    if (v->reversing == 0) {
        vec_sub_ab(&d, &o->position, &vehicle_gravity_center_us);
        vec_set_length_us(&d, &d, 1.0f);
        *(vu0_q *)&v->unk_3C0 = *(vu0_q *)&d;
        vehicle_align_to_up(o);
    }
    if (v->unk_444 <= 0.0f) {
        v->unk_444 = 3.0f;
    }
    if (v->unk_80 > 0) {
        void *t = class_vtable_get_kind0(0x19E1, 0x6C);
        v->unk_80 = -1;
        v->unk_8E = 1;
        v->unk_8F = 9;
        ((void (*)(void *))(*(void **)t))(o);
    } else {
        moby_set_state(o, 0, 1);
    }
    v->start_position = o->position;
    v->unk_2D0 = o->matrix[0];
    v->unk_2E0 = o->matrix[1];
    v->unk_2F0 = o->matrix[2];
}
/* localdecomp:end func_L18_00350948 */
