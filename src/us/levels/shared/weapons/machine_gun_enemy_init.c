#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapon.h"

/* localdecomp:start func_L05_003C42B0 */
struct MachineGunEnemyVars;
typedef struct MachineGunEnemyVars {
    u8 pad0[0x30];
    f32 health;
    s16 max_health;
    u8 pad36[0x3];
    u8 unk_39;
    u8 pad3A[0x4];
    u8 life_state;
    u8 unk_3F;
    f32 aim_height;
    u8 pad44[0x14];
    u8 look_distance;
    u8 pad59[0x1];
    u8 look_height;
    u8 pad5B[0x9];
    u8 unk_64;
    u8 pad65[0xB];
    f32 walker_radius;
    f32 clearance;
    f32 step_up;
    f32 step_down;
    f32 max_slope;
    u8 pad84[0x18];
    union { f32 f; s32 i; } unk_9C;
    f32 turn_limit;
    u8 padA4[0x4];
    s32 walker_flags;
    u8 padAC[0xC4];
    u8 state;
    u8 pad171[0x1F];
    f32 probe_range;
    f32 probe_offset;
    u8 pad198[0x4];
    f32 repel;
    u8 pad1A0[0x8];
    u8 behavior;
    u8 pad1A9[0x2E];
    u8 no_flinch;
    u8 light_hit_key;
    u8 heavy_hit_key;
    u8 death_key;
    u8 finish_frame;
    u8 pad1DC[0x244];
    s32 sound_slot;
    s32 unk_424;
    s16 holds_position;
} MachineGunEnemyVars;
extern s32 has_varying_gravity_us;
extern s32 frame_counter_daxx_us;
extern s32 machine_gun_enemy_kill_count_us;
extern vu0_v4 collision_hit_point_us;
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_sounds_stop(void *, s32);

/* Sets up a new Machine struct WeaponRow Enemy: walker settings, health (100 unless set), a few pvar defaults
   and the first state. In levels with varying gravity it also drops the moby onto the ground
   below along its up axis. Returns 0. */
s32 machine_gun_enemy_init_us(struct Moby *o) {
    MachineGunEnemyVars *v = o->pvar;
    vu0_v4 m[4];
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 m2[4];

    o->bangles = 0x7F;
    if (has_varying_gravity_us != 0) {
        o->draw_dist = 0xFF;
        o->mode_flags |= 0x100;
        gravity_direction_us(&o->position, m, 0);
        matrix_align_to_down(o->matrix, &m[0], &m[1]);
        vec_set_length_us(&a, &o->matrix[2], 0.5f);
        vec_set_length_us(&b, &o->matrix[2], -4.0f);
        vec_add_ba(&a, &a, &o->position);
        vec_add_ba(&b, &b, &o->position);
        if (coll_line_us(&a, &b, 2, o, 0) != 0) {
            o->position = collision_hit_point_us;
            gravity_direction_us(&o->position, m2, 0);
            matrix_align_to_down(o->matrix, &m2[0], &m2[1]);
        }
        v->holds_position = 0;
    }
    v->state = 0xA;
    v->behavior = 3;
    v->no_flinch = 1;
    v->finish_frame = 0xFF;
    v->light_hit_key = 0;
    v->heavy_hit_key = 0;
    v->death_key = 0;
    v->repel = 0.15f;
    v->walker_radius = 0.7f;
    v->step_up = v->clearance = v->probe_offset = v->probe_range = 0.5f;
    v->step_down = 1.0f;
    v->max_slope = DEG_TO_RAD(45.0f);
    v->turn_limit = DEG_TO_RAD(20.0f);
    v->unk_9C.f = 0.0027222224f;
    if (has_varying_gravity_us != 0) {
        v->unk_9C.i = 0;
    }
    v->walker_flags |= 4;
    if (has_varying_gravity_us == 0) {
        v->walker_flags |= 0x14;
    }
    walker_set_params(o, 0.008333334f, 0.16666667f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    v->look_distance = 0x14;
    v->look_height = 0xE;
    if (v->max_health == 0) {
        v->max_health = 0x64;
        v->health = 100.0f;
    }
    v->unk_39 = 1;
    v->life_state = 1;
    v->unk_3F = 0;
    v->unk_64 = 0;
    v->sound_slot = -1;
    v->aim_height = 2.0f;
    moby_set_state(o, 1, 0);
    if (o->cur_seq != 0) {
        moby_anim_blend_us(o, 0, 0, 0);
    }
    if (v->unk_424 != 0) {
        o->collision = 0;
        o->mode_flags = (o->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(o, 1);
    }
    if (v->holds_position != 0) {
        v->walker_flags |= 4;
        o->mode_flags |= 0x100;
        v->max_slope = DEG_TO_RAD(720.0f);
        v->walker_flags |= 1;
    }
    if (frame_counter_daxx_us == 0) {
        machine_gun_enemy_kill_count_us = 0;
    }
    return 0;
}
/* localdecomp:end func_L05_003C42B0 */
