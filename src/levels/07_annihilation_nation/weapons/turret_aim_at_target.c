#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/weapons/turret_aim_at_target.h"
#include "pvars/annihilation_nation.h"
#include "pvars/shared_effects.h"
#include "structs/annihilation_nation_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/vector.h"
#include "structs/sound.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_003AF600 */
void fill_words(s32, s32, s32);
void joint_layer_hook(void *, s32, s32);
void moby_set_state(void *, s32, s32);
void class_sounds_stop(s32, void *);

/* Sets up the moby in state 0: clears a 0x40-byte block at pvars+0x90, hooks it to joint 0,
   stops the class's sounds and moves to state 1. */
void arena_turret_init(struct Moby *moby) {
    s32 joint_layer;

    if ((moby->state) == 0) {
        joint_layer = ((s32)moby->pvar) + 0x90;
        fill_words(joint_layer, 0, 0x40);
        joint_layer_hook(moby, 0, joint_layer);
        class_sounds_stop(1, moby);
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L07_003AF600 */

/* localdecomp:start func_L07_003AF678 */
extern u8 annihilation_camera[];

extern s32 moby_is_triggered(void *);
extern void enemy_find_target(void *, f32, f32, f32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32);
extern void draw_callback_add(void *, void *);
extern void turret_draw_rings(void *);

/* Per-frame bookkeeping for the moby: looks for a target in states 2 and 3 or when triggered,
   queues its effect draw while drawn, and claims the slot at camera+0x144 in states 2 to 5
   (releasing it otherwise). */
void arena_turret_update_common(struct Moby *moby) {
    struct ArenaTurretVars *pvars = moby->pvar;

    if ((u32)(moby->state - 2) < 2 || moby_is_triggered(moby) != 0) {
        enemy_find_target(moby, 0.0f, 0.0f, 1.0f, pvars->exclude_hero, 0, 1, 0, 0, 1,
                          0, 0, 0);
    }
    if (moby->in_view != 0) {
        draw_callback_add(turret_draw_rings, moby);
    }
    if ((u32)(moby->state - 2) < 4) {
        if (((struct AnnihilationCamera *)annihilation_camera)->moby == 0) {
            ((struct AnnihilationCamera *)annihilation_camera)->moby = moby;
            ((struct AnnihilationCamera *)annihilation_camera)->count = 0;
        }
    } else {
        if (((struct AnnihilationCamera *)annihilation_camera)->moby == moby) {
            ((struct AnnihilationCamera *)annihilation_camera)->moby = 0;
        }
    }
}
/* localdecomp:end func_L07_003AF678 */

/* localdecomp:start func_L07_003AF758 */
extern s32 hero_state[];
/* Returns 1 when the halfword at pvars+0x44 is 1 and the moby is triggered, otherwise 0. Always
   0 while the hero is in state 0x74. */
s32 arena_turret_should_fire(struct Moby *moby) {
    struct ArenaTurretVars *pvars = moby->pvar;
    s32 result;
    if (hero_state[0] == 0x74) {
        return 0;
    }
    result = pvars->target_info.valid;
    if (result != 1) {
        return 0;
    }
    if (moby_is_triggered(moby) == 0) {
        result = 0;
    }
    return result;
}
/* localdecomp:end func_L07_003AF758 */

/* localdecomp:start func_L07_003AF7B8 */
extern void quat_from_axis_rotation(void *, s32, f32);
extern void quat_multiply(void *, void *, void *);
/* Builds a rotation about axis 1 and multiplies it into the quaternion at pvars+0xA0; the angle
   is probably passed through from the caller. */
void arena_turret_spin(struct Moby *moby) {
    struct ArenaTurretVars *pvars = moby->pvar;
    f32 quat[4];
    ((void (*)(void *, s32))quat_from_axis_rotation)(quat, 1);
    quat_multiply(pvars->unk_A0, pvars->unk_A0, quat);
}
/* localdecomp:end func_L07_003AF7B8 */

/* localdecomp:start func_L07_003AF7F8 */
/* Turns the moby's yaw and pitch smoothly towards the point at pvars+0x30, taken 0.75 lower than
   stored. */
void turret_aim_at_target(struct Moby *moby) {
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
    vu0_q target;
    struct ArenaTurretVars *pvars = moby->pvar;
    f32 yaw, pitch;
    target = *(vu0_q *)&pvars->target_info.position;
    ((vu0_v4 *) &target)->z += -0.75f;
    yaw = angle_sub(fast_atan2(((vu0_v4 *) &target)->x - moby->position.x,
                                  ((vu0_v4 *) &target)->y - moby->position.y), 1.57079637f);
    pitch = fast_atan2(vec_distance_xy(&moby->position, &target),
                         ((vu0_v4 *) &target)->z - moby->position.z);
    angle_spring((s32)&moby->rotation.z, yaw, (s32)(pvars->direction2), 0.000720000069f, 0.0144000007f, 0.0f, 0);
    angle_spring((s32)&moby->rotation, pitch, (s32)(pvars->direction), 0.000720000069f, 0.0144000007f, 0.0f, 0);
}
/* localdecomp:end func_L07_003AF7F8 */

/* localdecomp:start func_L07_003AF920 */
#include "vu0.h"
extern f32 turret_bolt_speed_scale, D_L07_001DE43C, turret_muzzle_flash_scale;
extern u8 zero_vector[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE438, 4");
__asm__(".extern D_L07_001DE43C, 4");
__asm__(".extern D_L07_001DE440, 4");
/* Fires one bolt from joint 1 along the joint's axis and draws the muzzle flash: four glows and
   three particle bursts. */
void turret_fire_bolt(struct Moby *moby) {
    extern void moby_joint_matrix(void *, s32, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void laser_bolt_spawn(void *, void *, void *, s32, s32, s32, u32, f32, f32);
    extern void particle_spawn_sparkle(void *, s32, u32, s32, s32, void *, s32, f32, f32, f32);
    extern void particle_spawn_burst(void *, s32, u32, s32, s32, void *, s32, s32, s32, s32, f32, f32);
    vu0_v4 matrix[4], velocity, joint_position, bolt_target, bolt_start, flash_position;
    struct ArenaTurretVars *pvars = moby->pvar;
    moby_joint_matrix(moby, 1, matrix);
    velocity = matrix[1];
    joint_position = matrix[3];
    vec_set_length(&velocity, &velocity, turret_bolt_speed_scale * 0.020000001415610313f);
    bolt_start = matrix[3];
    flash_position = matrix[3];
    vec_add_ab(&bolt_target, &bolt_start, &velocity);
    laser_bolt_spawn(&bolt_start, &velocity, moby, 0, 0, -1, 0xFFFFFFFFu, D_L07_001DE43C, (f32)pvars->damage_record.damage);
    particle_spawn_sparkle(&flash_position, 7, 0xBF204080, 2, 1, zero_vector, 1, turret_muzzle_flash_scale * 7.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&flash_position, 7, 0xBF2040A0, 2, -1, zero_vector, 1, turret_muzzle_flash_scale * 5.0f, 0.1f, 0.0f);
    particle_spawn_sparkle(&flash_position, 7, 0xC0FFFFFF, 2, 1, zero_vector, 1, turret_muzzle_flash_scale * 3.5f, 0.1f, 0.0f);
    particle_spawn_sparkle(&flash_position, 7, 0xB0FFFFFF, 2, -1, zero_vector, 1, turret_muzzle_flash_scale * 2.5f, 0.1f, 0.0f);
    particle_spawn_burst(&flash_position, 6, 0x46787878, 2, 2, zero_vector, 0, 2, 6, 1, 1.08f, 0.8400000333786011f);
    particle_spawn_burst(&flash_position, 8, 0x46787878, 2, -1, zero_vector, 1, 2, 6, 1, 2.0400002002716064f, 0.8400000333786011f);
    particle_spawn_burst(&flash_position, 8, 0x2D787878, 2, 1, zero_vector, 1, 2, 6, 1, 2.4000000953674316f, 1.8000000715255737f);
}
/* localdecomp:end func_L07_003AF920 */

/* localdecomp:start func_L07_003AFC10 */
/* Draw callback: scrolls the phase at pvars+0xE0 (wrapping at 7) and draws two rings around the
   moby, scaled 2.2 times. */
void turret_draw_rings(void *moby) {
    extern void copy_memory_aligned(void *, void *, s32);
    extern void vec_scale(void *, void *, f32);
    extern void fx_ring_fan(void *, s32, u32, s32, s32, f32);
    vu0_q matrix[4];
    struct Moby *moby_bytes = moby;
    struct TurretVars *pvars = moby_bytes->pvar;
    *(f32 *)&pvars->timer_E0 += 0.066f;
    if (*(f32 *)&pvars->timer_E0 >= 7.0f)
        *(f32 *)&pvars->timer_E0 -= 7.0f;
    copy_memory_aligned(matrix, moby_bytes->matrix, 0x30);
    matrix[3] = *(vu0_q *)&moby_bytes->position;
    vec_scale(matrix, matrix, 2.2f);
    vec_scale(matrix + 1, matrix + 1, 2.2f);
    vec_scale(matrix + 2, matrix + 2, 2.2f);
    fx_ring_fan(matrix, 0x15, 0x20FF8080, 8, 1, *(f32 *)&pvars->timer_E0);
    fx_ring_fan(matrix, 0x2B, 0x20FF8080, 8, 1, *(f32 *)&pvars->timer_E0);
}
/* localdecomp:end func_L07_003AFC10 */

/* localdecomp:start func_L07_003AFD10 */
extern struct Hero hero_003AFD10;
extern u8 hero_position[];
extern u8 sound_slots_base[];
extern s32 beam_turret_pre_update(struct Moby *);
extern void moby_remove(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern f32 angle_between(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void angle_approach(char *a0, char *a1, int a2, float f12, float f13,
                              float f14, float f15);
extern void beam_turret_charge_sparks(struct Moby *);
extern void beam_turret_draw_charge(struct Moby *);
extern s32 timer_tick(void *);
extern void vec_set_length_003AFD10(void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern void mecha_beam_spawn(void *, void *, void *, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void beam_turret_smoke(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ u8 unk_70;
} TurretAimAtTargetData;


static __inline__ void release_003AFD10(u8 *self, struct BeamTurretVars *p) {
    s32 index = p->unk_7C;
    if (index != -1) {
        struct SoundSlot *slot = (struct SoundSlot *)(sound_slots_base + index * 128);
        if (slot->owner == self && slot->state)
            sound_stop(index);
    }
    p->unk_7C = -1;
}

/* State machine of a turret that wakes when the hero comes near, turns towards him (at most 45
   degrees either side of its home yaw), charges for 50 frames and fires a beam, then recovers.
   It goes back to rest when the hero leaves its range or shape group. */
void beam_turret_update(struct Moby *moby) {
    vu0_v4 muzzle_position, beam_direction;
    struct BeamTurretVars *pvars = moby->pvar;
    f32 aim_angle;

    if (beam_turret_pre_update(moby)) {
        moby_remove(moby);
        return;
    }
    /* pvars+0x7C is the handle of the sound playing for the current state, -1 for none;
       pvars+0xA0 is a frame timer. */
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) && moby->cur_seq != 0)
            moby_anim_blend(moby, 0, 0, 8);
        if (pvars->zone_80 != -1 ? point_in_shape_group(hero_position, pvars->zone_80)
                                     : vec_distance_xy(&moby->position, hero_position) < pvars->unk_84)
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            s32 index = pvars->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base + index * 128), slot->owner != moby) || !slot->state)
                pvars->unk_7C = ((s32 (*)(s32, s32, void *))moby_play_sound)(3, 4, moby);
            if (moby->cur_seq != 1)
                moby_anim_blend(moby, 1, 0, 0);
        }
        if (moby->anim_flags & 2) {
            release_003AFD10(moby, pvars);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby->cur_seq != 2)
            moby_anim_blend(moby, 2, 0, 0);
        if (angle_between(moby->rotation.z, pvars->unk_90) <= 0.017453292f)
            moby_set_state(moby, 7, -1);
        else
            ((void (*)(void *, void *, f32, f32, f32, f32, s32))angle_approach)(&moby->rotation.z, &pvars->unk_94, pvars->unk_90, 0.004f, 0.004f, 0.6f, 0);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            s32 index = pvars->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base + index * 128), slot->owner != moby) || !slot->state)
                pvars->unk_7C = ((s32 (*)(s32, s32, void *))moby_play_sound)(0, 4, moby);
            if (moby->cur_seq != 2)
                moby_anim_blend(moby, 2, 0, 0);
            pvars->timer = 50;
        }
        aim_angle = angle_sub(fast_atan2(hero_003AFD10.pos.x - moby->position.x,
                                            hero_003AFD10.pos.y - moby->position.y),
                              pvars->unk_90);
        if (aim_angle > 0.7853982f)
            aim_angle = 0.7853982f;
        else if (aim_angle < -0.7853982f)
            aim_angle = -0.7853982f;
        aim_angle = angle_add(pvars->unk_90, aim_angle);
        ((void (*)(void *, void *, f32, f32, f32, f32, s32))angle_approach)(&moby->rotation.z, &pvars->unk_94, aim_angle, 0.004f, 0.004f, 0.6f, 0);
        beam_turret_charge_sparks(moby);
        draw_callback_add(beam_turret_draw_charge, moby);
        if (timer_tick(&pvars->timer)) {
            release_003AFD10(moby, pvars);
            moby_set_state(moby, 5, -1);
        } else {
            aim_angle = angle_between(fast_atan2(hero_003AFD10.pos.x - moby->position.x,
                                                hero_003AFD10.pos.y - moby->position.y),
                                  pvars->unk_90);
            if (aim_angle > 1.5707964f || pvars->zone_88 != -1) {
                if (point_in_shape_group(&hero_003AFD10.pos.x, pvars->zone_88))
                    break;
            } else if (!(vec_distance_xy(&moby->position, &hero_003AFD10.pos.x) > pvars->unk_8C)) {
                break;
            }
            release_003AFD10(moby, pvars);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby)) {
            s32 index = pvars->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base + index * 128), slot->owner != moby) || !slot->state)
                pvars->unk_7C = ((s32 (*)(s32, s32, void *))moby_play_sound)(1, 4, moby);
            if (moby->cur_seq != 3)
                moby_anim_blend(moby, 3, 0, 0);
            pvars->timer = 50;
            vec_set_length_003AFD10(&beam_direction, moby->matrix, 1.0000001f);
            moby_point_position(moby, 1, &muzzle_position);
            mecha_beam_spawn(moby, &beam_direction, &muzzle_position, 1, (f32)pvars->damage);
        }
        if (timer_tick(&pvars->timer)) {
            release_003AFD10(moby, pvars);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        if (moby_state_entered(moby)) {
            pvars->unk_A8 = 1;
            if (moby->cur_seq != 4)
                moby_anim_blend(moby, 4, 0, 0);
        }
        if (moby->anim_flags & 2)
            moby_set_state(moby, 7, -1);
        break;
    case 7:
        if (moby_state_entered(moby)) {
            s32 index = pvars->unk_7C;
            struct SoundSlot *slot;
            if (index == -1 || (slot = (struct SoundSlot *)(sound_slots_base + index * 128), slot->owner != moby) || !slot->state)
                pvars->unk_7C = ((s32 (*)(s32, s32, void *))moby_play_sound)(3, 4, moby);
            if (moby->cur_seq != 0)
                moby_anim_blend(moby, 0, 0, 8);
            pvars->timer = 10;
        }
        if (pvars->unk_A8)
            beam_turret_smoke(moby);
        if (timer_tick(&pvars->timer)) {
            release_003AFD10(moby, pvars);
        }
        break;
    }
}
/* localdecomp:end func_L07_003AFD10 */

/* localdecomp:start func_L07_003B0458 */
void beam_turret_deactivate(struct Moby *);

/* One-time setup in state 0: remembers the current yaw as the home yaw, initializes a few flags
   and counters, then switches the turret off. */
void beam_turret_init(struct Moby *moby) {
    if (moby->state == 0) {
        struct BeamTurretVars *pvars;
        u8 *flag_byte;
        s32 i;

        f32 yaw;
        u8 enabled;

        pvars = (moby->pvar);
        yaw = moby->rotation.z;
        enabled = 1;
        pvars->unk_00[62] = 3;
        pvars->unk_90 = yaw;
        flag_byte = &pvars->damage;
        pvars->unk_00[63] = 0;
        pvars->unk_45[31] = 0;
        pvars->unk_94 = 0;
        i = 0;
        do {
            *flag_byte = enabled;
            flag_byte--;
            i--;
        } while (i >= 0);
        beam_turret_deactivate(moby);
    }
}
/* localdecomp:end func_L07_003B0458 */

/* localdecomp:start func_L07_003B04C8 */
/* If the flag byte at pvars+0x70+a1 is set, switches the turret on: makes it visible and solid
   again and moves it to state 1. */
void beam_turret_activate(struct Moby *moby, s32 a1) {
    struct ArenaL07Vars *pvars;
    struct MobyClass *moby_class;
    s32 old_mode;
    s32 mode;
    s32 collision;

    pvars = moby->pvar;
    if (((TurretAimAtTargetData *)((u8 *)pvars + a1))->unk_70 != 0) {
        old_mode = moby->mode_flags;
        moby_class = moby->pclass;
        mode = old_mode & 0xFFBE;
        moby->mode_flags = mode;
        mode = mode | (moby_class->mode_flags & 0x1000);
        moby->mode_flags = mode;
        mode = mode & 0xFFFD;
        collision = moby_class->collision;
        moby->mode_flags = mode;
        moby->collision = collision;
        pvars->unk_A8 = 0;
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L07_003B04C8 */

/* localdecomp:start func_L07_003B0530 */
void moby_sounds_stop(void *, s32);
void moby_set_state(void *, s32, s32);

/* Switches the turret off: removes its collision, hides it, stops its sounds, restores the home
   yaw and moves it to state 8. */
void beam_turret_deactivate(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    struct BeamTurretVars *pvars;

    moby->collision = 0;
    pvars = moby->pvar;
    moby->mode_flags = (moby->mode_flags | 0x43) & 0xEFFF;
    moby->hit = 0xFF;
    moby_sounds_stop(moby, 1);
    moby->rotation.z = pvars->unk_90;
    pvars->unk_94 = 0;
    moby_set_state(moby, 8, -1);
}
/* localdecomp:end func_L07_003B0530 */

/* localdecomp:start func_L07_003B05A0 */
/* Returns 1 when the moby is in state 7 or 8. */
s32 beam_turret_is_inactive(struct Moby *moby) {
    return (u32) ((moby->state) - 7) < 2U;
}
/* localdecomp:end func_L07_003B05A0 */

/* localdecomp:start func_L07_003B05B0 */
s32 damage_queue_get(void *, s32, s32);
void enemy_roster_add(void *, s32);
void beam_turret_init(struct Moby *);

/* Shared start of the turret's update: initializes it in state 0, and in states 4 and 5
   (charging and firing) lets it be hit, which sends it to state 6. Always returns 0. */
s32 beam_turret_pre_update(struct Moby *moby) {
    s32 state = moby->state;

    if (state == 0) {
        beam_turret_init(moby);
        return 0;
    }
    state -= 4;
    if ((u8)state >= 2) {
        moby->hit = 0xFF;
        moby->mode_flags &= 0xEFFF;
        return 0;
    }
    {
        s32 damage;

        moby->mode_flags |= 0x1000;
        damage = damage_queue_get(moby, 0x30000, 0);
        if (damage != 0) {
            moby->hit = 0xFF;
            moby_set_state(moby, 6, -1);
        }
        enemy_roster_add(moby, 3);
        return 0;
    }
}
/* localdecomp:end func_L07_003B05B0 */

/* localdecomp:start func_L07_003B0660 */

extern f32 rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, f32, f32, f32);

/* Draw callback: draws two glows at joint 1 that grow as the charge timer at pvars+0xA0 runs
   down from 50. */
void beam_turret_draw_charge(struct Moby *moby) {
    struct BeamTurretVars *pvars = moby->pvar;
    vu0_v4 muzzle_position;
    f32 size;
    f32 inner_size;

    size = (1.0f - (f32) pvars->timer / 50.0f) * 3.0f;
    moby_point_position(moby, 1, &muzzle_position);
    fx_billboard(&muzzle_position, 0x31, 0x60208040, 1, size, 0.5f, rand_angle());
    inner_size = size * 0.4f;
    fx_billboard(&muzzle_position, 0x31, 0x7F208040, 1, inner_size, 0.5f, rand_angle());
}
/* localdecomp:end func_L07_003B0660 */

/* localdecomp:start func_L07_003B0738 */
#include "vu0.h"

extern f32 rand_range(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 rand_int(s32, s32);
extern void vec_scale(void *, void *, f32);
extern void particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Spawns the charge-up sparks: rays starting around joint 1 and flying into it, more of them and
   from farther out as the timer at pvars+0xA0 runs down. */
void beam_turret_charge_sparks(struct Moby *moby) {
    vu0_v4 offset;
    vu0_v4 position;
    struct BeamTurretVars *pvars;
    f32 charge;
    f32 radius;
    f32 yaw;
    s32 count;
    s32 i;
    s32 lifetime;

    pvars = moby->pvar;
    charge = 1.0f - (f32) pvars->timer / 50.0f;
    count = (s32)(charge * 4.0f + 2.0f);
    radius = (charge * 0.8f + 0.2f) * 12.0f;
    for (i = 0; i < count; i++) {
        {
            yaw = angle_add(moby->rotation.z, rand_range(-0.7853982f, 0.7853982f));
            dir_from_angles(&offset, radius, yaw, rand_range(-0.7853982f, 0.7853982f));
            moby_point_position(moby, 1, &position);
            if (pvars->timer < (rand_int(0x14, 0x28) * 5 + 2) / 6) {
                lifetime = pvars->timer;
            } else {
                lifetime = (rand_int(0x14, 0x28) * 5 + 2) / 6;
            }
            vec_add_ab(&position, &position, &offset);
            vec_scale(&offset, &offset, -1.0f / (f32)lifetime);
            particle_spawn_moving_ray(&position, &offset, lifetime, 0.15f, 0.75f, 1.2f, 1.0f, 0x8020FF40, 0x40A0FFA0, 0, 0);
        }
    }
}
/* localdecomp:end func_L07_003B0738 */

/* localdecomp:start func_L07_003B0970 */
#include "vu0.h"
extern s32 annihilation_frame_counter;
/* Every fourth frame, puts out one drifting particle from a random point within half a unit of
   the moby, a little above it; probably smoke. */
void beam_turret_smoke(struct Moby *moby) {
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern s32 rand_int(s32, s32);
    extern void particle_spawn_growing_puff(void *, void *, u32, s32, f32, s32);
    vu0_v4 position, puff_velocity, new_velocity;
    f32 angle, radius, speed, height, size;
    u32 color, green;
    vu0_v4 *velocity;
    s32 shade;
    s32 unused_life;
    if (annihilation_frame_counter & 3) {
        position = moby->position;
        position.z += 0.5f;
        angle = rand_angle();
        radius = rand_range(0.0f, 0.5f);
        position.x += fast_cos(angle) * radius;
        position.y += fast_sin(angle) * radius;
        speed = rand_range(0.010000000707805157f, 0.04000000283122063f);
        height = rand_range(0.04000000283122063f, 0.08000000566244125f);
        *(vu0_q *)&new_velocity = 0;
        new_velocity.x = speed * fast_cos(angle);
        new_velocity.y = speed * fast_sin(angle);
        new_velocity.z = height;
        puff_velocity = new_velocity;
        shade = rand_int(8, 16) & 0xFF;
        green = (shade << 8) | 0x80000000;
        color = (shade << 16) | green | shade;
        velocity = &puff_velocity;
        size = rand_range(315000.0f, 630000.0f);
        particle_spawn_growing_puff(&position, velocity, color, 0x101010, size, rand_int(50, 67));
    }
}
/* localdecomp:end func_L07_003B0970 */

/* localdecomp:start func_L07_003B0B08 */
/* State machine of an enemy spawner: state 3 releases the enemies, state 4 swings the lid open,
   state 2 waits until the opening is clear, state 5 closes the lid and state 6 damages anything
   still inside before going back to rest (state 1). */
void enemy_l07_spawner_update(struct Moby *moby)
{
    extern void enemy_l07_spawner_init(struct Moby *);
    extern void class_sounds_stop(s32, void *);
    extern void enemy_spawner_release(struct Moby *);
    extern void enemy_spawner_follow_parts(struct Moby *);
    extern void enemy_spawner_set_state(void *, s32);
    extern s32 enemy_spawner_is_clear(struct Moby *);
    extern void enemy_spawner_crush(struct Moby *);
    extern f32 cosine_ease(f32, f32, f32);
    extern void moby_update_bounds(void *);
    struct EnemySpawnerVars *pvars;
    enemy_l07_spawner_init(moby);
    pvars=moby->pvar;
    switch (moby->state) {
    case 3:
        if(moby->anim_flags&2) {
            class_sounds_stop(0,moby);
            enemy_spawner_release(moby);
            enemy_spawner_set_state(moby,4);
        } else enemy_spawner_follow_parts(moby);
        break;
    /* pvars+0x48 is how far the lid is open, 0 to 1; pvars+0x44 is the lid moby. */
    case 4:
        pvars->unk_48+=0.012f;
        if(pvars->unk_48>=1.0f) {
            pvars->unk_48=1.0f;
            class_sounds_stop(1,moby);
            enemy_spawner_set_state(moby,2);
        }
        ((struct EnemyL07SpawnerRecord *)pvars->attached_44)->unk_F0=cosine_ease(0.0f,-1.5707964f,pvars->unk_48);
        moby_update_bounds(pvars->attached_44);
        break;
    case 2:
        if(enemy_spawner_is_clear(moby)) enemy_spawner_set_state(moby,5);
        break;
    case 5: {
        f32 zero;
        if(!enemy_spawner_is_clear(moby)) {
            enemy_spawner_set_state(moby,4);
            break;
        }
        zero = 0.0f;
        pvars->unk_48-=0.012f;
        if(pvars->unk_48<=zero) {
            pvars->unk_48=zero;
            class_sounds_stop(1,moby);
            enemy_spawner_set_state(moby,6);
        }
        ((struct EnemyL07SpawnerRecord *)pvars->attached_44)->unk_F0=cosine_ease(zero,-1.5707964f,pvars->unk_48);
        moby_update_bounds(pvars->attached_44);
        break;
    }
    case 6:
        if(moby->anim_flags&2) {
            class_sounds_stop(0,moby);
            enemy_spawner_crush(moby);
            enemy_spawner_set_state(moby,1);
        } else enemy_spawner_follow_parts(moby);
        break;
    case 1: break;
    }
}
/* localdecomp:end func_L07_003B0B08 */

/* localdecomp:start func_L07_003B0CF8 */
#include "vu0.h"
/* One-time setup of the spawner in state 0: spawns its two attached mobys (classes 0x1172 and
   0x1D6D) at joint 0, stores them and the reset and activate callbacks in pvars, then resets. */
void enemy_l07_spawner_init(struct Moby *moby) {
    extern void moby_point_position(void *, s32, void *);
    extern struct Moby *moby_spawn(s32, s32);
    extern void moby_update_bounds(void *);
    extern void enemy_spawner_reset(void *);
    extern void enemy_l07_spawner_activate(void *);
    vu0_q joint_position;
    struct Moby *attached;
    struct EnemySpawnerVars *pvars;
    if (moby->state == 0) {
        pvars = moby->pvar;
        moby_point_position(moby, 0, &joint_position);
        attached = moby_spawn(0x1172, 0x80);
        if (attached) {
            attached->mode_flags |= 7;
            attached->update_dist = moby->update_dist;
            attached->draw_dist = 0;
            *(vu0_q *)&attached->position = joint_position;
            attached->rotation.z = moby->rotation.z;
            moby_update_bounds(attached);
        }
        pvars->attached_40 = attached;
        attached = moby_spawn(0x1D6D, 0x80);
        if (attached) {
            attached->mode_flags |= 6;
            attached->update_dist = moby->update_dist;
            attached->draw_dist = moby->draw_dist;
            attached->in_view = 1;
            attached->light = moby->light;
            *(vu0_q *)&attached->position = joint_position;
            attached->rotation.z = moby->rotation.z;
            moby_update_bounds(attached);
        }
        pvars->attached_44 = attached;
        pvars->unk_04 = enemy_spawner_reset;
        pvars->unk_08 = enemy_l07_spawner_activate;
        enemy_spawner_reset(moby);
    }
}
/* localdecomp:end func_L07_003B0CF8 */

/* localdecomp:start func_L07_003B0E08 */
/* Moves the spawner to a new state, starting the matching animation and playing or stopping its
   sound. */
void enemy_spawner_set_state(void *moby,s32 state) {
 extern void class_sound_play(s32,s32,void *,s32);
 extern void moby_anim_blend(void *,s32,s32,s32);
 extern void moby_set_state(void *,s32,s32);
 u8 *moby_bytes=moby;
 switch(state) {
 case 1:
  if(moby_bytes[0x43]!=0)moby_anim_blend(moby_bytes,0,0,0);
  break;
 case 3:
  class_sound_play(0,4,moby_bytes,0x19E7);
  if(moby_bytes[0x43]!=1)moby_anim_blend(moby_bytes,1,0,0);
  break;
 case 4:case 5:
  class_sound_play(1,4,moby_bytes,0x19E7);
 case 2:
  if(moby_bytes[0x43]!=2)moby_anim_blend(moby_bytes,2,0,0);
  break;
 case 6:
  class_sound_play(0,4,moby_bytes,0x19E7);
  if(moby_bytes[0x43]!=3)moby_anim_blend(moby_bytes,3,0,0);
  break;
 }
 moby_set_state(moby_bytes,state,-1);
}
/* localdecomp:end func_L07_003B0E08 */

/* localdecomp:start func_L07_003B0F20 */
extern void moby_update_bounds(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ s32 unk_F0;
} EnemySpawnerResetVarsUnk44;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 joint_position;
} EnemySpawnerVarsAttached40;


/* Moves both attached mobys to the spawner's joint 0 and updates their bounds. */
void enemy_spawner_follow_parts(struct Moby *moby) {
    struct EnemySpawnerVars *pvars = moby->pvar;
    vu0_v4 joint_position;
    moby_point_position(moby, 0, &joint_position);
    ((EnemySpawnerVarsAttached40 *)pvars->attached_40)->joint_position = joint_position;
    moby_update_bounds(pvars->attached_40);
    ((struct EnemyL07SpawnerRecord *)pvars->attached_44)->joint_position = joint_position;
    moby_update_bounds(pvars->attached_44);
}
/* localdecomp:end func_L07_003B0F20 */

/* localdecomp:start func_L07_003B0F78 */
void moby_update_bounds(void *);
void enemy_spawner_set_state(void *, s32);

/* Resets the spawner: closes the lid and goes to state 1. */
void enemy_spawner_reset(struct Moby *moby) {
    struct EnemySpawnerResetVars *pvars;

    pvars = moby->pvar;
    pvars->unk_48 = 0;
    ((EnemySpawnerResetVarsUnk44 *)pvars->unk_44)->unk_F0 = 0;
    moby_update_bounds((pvars->unk_44));
    enemy_spawner_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B0F78 */

/* localdecomp:start func_L07_003B0FC0 */
/* from rac4-decomp's func_01EEBC54 */
void enemy_l07_spawner_activate(struct Moby *moby) {
    enemy_spawner_set_state(moby, 3);
}
/* localdecomp:end func_L07_003B0FC0 */

/* localdecomp:start func_L07_003B0FE0 */
#include "vu0.h"
extern u8 *annihilation_moby_base;
extern s32 annihilation_last_group_id;
extern s16 *annihilation_group_members[];
/* Releases the queued enemies from the spawner's group: places each idle one 2 units out from a
   point 2.5 below joint 1 (the second kind 3 higher), turning the direction by 90 degrees each
   time, faces it, and records it in one of two lists in pvars by kind. */
void enemy_spawner_release(struct Moby *moby) {
    extern void moby_point_position(void *, s32, void *);
    extern s32 arena_enemy_group_id(void *, s32);
    extern struct EnemySpawnerReleaseGroupBlock *enemy_group_block(void *);
    extern s32 rand_int(s32, s32);
    extern s32 arena_wave_type_group(s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 angle_add(f32, f32);
    extern void arena_call_moby_callback(void *, void *);
    extern f32 fast_atan2(f32, f32);
    EnemySpawnerReleaseEnemySpawnerVars *pvars=moby->pvar;
    vu0_v4 spawn_position, offset;
    f32 special_angle, normal_angle;
    u8 **group=pvars->group;
    u8 **out;
    s32 special_count;
    s32 clear=3;
    s32 *slot=(s32 *)(group+3);
    s16 *list;
    struct Moby *enemy;
    struct EnemySpawnerReleaseGroupBlock *group_block;
    f32 *angle;
    s32 i;
    do { *slot=0; clear--; slot--; } while(clear>=0);
    moby_point_position(moby,1,&spawn_position);
    out=group;
    special_count=0;
    spawn_position.z += -2.5f;
    special_angle=normal_angle=moby->rotation.z;
    for(i=0;i<7;i++) {
        if (pvars->counts[i]) {
            list=annihilation_group_members[arena_enemy_group_id(pvars->owner,i)];
            goto test;
            do {
body:
                enemy=annihilation_moby_base+((*(u16 *)list & 0x7FFF)<<8);
                if (!enemy) break;
                if(enemy->state==1) {
                    group_block=enemy_group_block(enemy);
                    angle=0;
                    group_block->unk_0E=((rand_int(-10,10)+20)*5+2)/6;
                    group_block->unk_1E=0;
                    group_block->unk_1D=i;
                    qzero(&offset);
                    if(arena_wave_type_group(i)==1) {
                        pvars->special[special_count]=enemy;
                        special_count++;
                        offset.z=3.0f;
                        angle=&special_angle;
                    } else if(arena_wave_type_group(i)==0) {
                        *out++=enemy;
                        angle=&normal_angle;
                    }
                    offset.x=fast_cos(*angle)*2.0f;
                    offset.y=fast_sin(*angle)*2.0f;
                    *angle=angle_add(*angle,1.5707963705062866f);
                    vec_add_ab(&enemy->position,&spawn_position,&offset);
                    arena_call_moby_callback(group_block->callback,enemy);
                    enemy->rotation.z=fast_atan2(((struct BeamShotVars *)*(u8 **)pvars)->scale-enemy->position.x,((struct BeamShotVars *)*(u8 **)pvars)->unk_14-enemy->position.y);
                    if(--pvars->counts[i]==0) break;
                }
                list++;
test:
                if ((u8)arena_enemy_group_id(pvars->owner,i)==255) break;
                if (arena_enemy_group_id(pvars->owner,i)>annihilation_last_group_id) break;
                if (!list) break;
                if (list[-1]>=0) goto body;
            } while (list==annihilation_group_members[arena_enemy_group_id(pvars->owner,i)]);
        }
    }
}
/* localdecomp:end func_L07_003B0FE0 */

/* localdecomp:start func_L07_003B12D8 */
extern s32 hero_ground_moby[];
extern u8 *moby_get_walker(u8 *);
extern f32 vec_distance_squared(void *, void *);

/* Returns 1 when the spawner may close: the hero is not standing on the attached moby at
   pvars+0x40, no listed enemy stands on it, and no enemy of the second list is within 6 units of
   joint 1. */
s32 enemy_spawner_is_clear(struct Moby *moby) {
    struct EnemySpawnerVars *pvars = moby->pvar;
    f32 joint_position[4];
    s32 i;
    s32 j;
    u8 *enemy;

    if (hero_ground_moby[0] == (s32)pvars->attached_40) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        enemy = ((u8 **)(&pvars->unk_0C[20]))[i];
        if (enemy != 0 && enemy[0x20] >= 2 &&
            *(s32 *)&((struct Moby *)moby_get_walker(enemy))->bsphere_class.z == (s32)pvars->attached_40) {
            return 0;
        }
    }
    moby_point_position(moby, 1, joint_position);
    for (j = 0; j < 4; j++) {
        enemy = ((u8 **)(&pvars->unk_0C[36]))[j];
        if (enemy != 0 && enemy[0x20] >= 2 &&
            vec_distance_squared(enemy + 0x10, joint_position) < 36.0f) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L07_003B12D8 */

/* localdecomp:start func_L07_003B13E8 */
#include "vu0.h"
extern u8 *sphere_hit_mobys_l07[];
/* Damages every enemy still inside the spawner: those within 3.5 units of joint 1 along the
   spawner's axis and 4.4 units across it take their own damage-record amount. */
void enemy_spawner_crush(u8 *spawner) {
    extern void moby_point_position(void *, s32, void *);
    extern s32 ball_damage(void *, s32, f32, void *, void *);
    extern s32 arena_is_group_enemy(struct Moby *);
    extern f32 vec3_dot(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 lensq_cc2e8(void *);
    extern struct DamageRecord *moby_damage_record(struct Moby *);
    extern void damage_queue_add(void *, u8 *, s32, void *, void *, f32);
    vu0_v4 center, offset, along_axis;
    s32 found;
    s32 count;
    u8 **entry;
    moby_point_position(spawner, 1, &center);
    found = ball_damage(&center, 9, 6.0f, 0, 0);
    if (found <= 0) return;
    entry = sphere_hit_mobys_l07;
    count = found;
    do {
        struct Moby *enemy = *entry;
        if (arena_is_group_enemy(enemy) && enemy->state != 1) {
            f32 axial_distance;
            vec_sub_ab(&offset, &enemy->position, &center);
            axial_distance = vec3_dot(&offset, spawner + 0xC0);
            if (fabs_asm(axial_distance) < 3.5f) {
                vec_scale(&along_axis, spawner + 0xC0, axial_distance);
                vec_sub_ab(&offset, &offset, &along_axis);
                if (lensq_cc2e8(&offset) < 19.36000061f) {
                    struct DamageRecord *damage = moby_damage_record(enemy);
                    damage_queue_add(enemy, spawner, 0x10000, &enemy->position, zero_vector, (f32)damage->max_health);
                }
            }
        }
        --count;
        ++entry;
    } while (count != 0);
}
/* localdecomp:end func_L07_003B13E8 */

/* localdecomp:start func_L07_003B1578 */

/* from rac4-decomp's func_L05_004E00A8, renamed, constants adapted */
s32 enemy_spawner_is_open(struct Moby *moby) {
    s32 result;
    u8 state;
    state = moby->state;
    result = 0;
    if ((state == 4) || (state == 2) || (state == 5)) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L07_003B1578 */

/* localdecomp:start func_L07_003B15A8 */


extern struct CollLineResult coll_line_result;
extern u8 *hero_moby[];
extern void beam_shot_draw(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern void moby_list_coll_off(void);
extern f32 vec_distance(void *, void *);
extern void damage_queue_add(s32, s32, s32, void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern s32 beam_shot_update_blast(struct Moby *);

/* Updates a beam shot (class 0x19F3). State 0 extends the beam until its line test hits or 51
   frames pass, damaging the hero; state 1 fades it and keeps testing for the hero during the
   first half; state 2 waits for the end blast; state 3 removes it. */
void beam_shot_update(struct Moby *moby) {
    extern void vec_set_length(void *, void *, f32);
    vu0_v4 beam_end;
    vu0_v4 impulse;
    struct BeamShotVars *pvars;
    struct Moby *hit_moby;
    s32 hit;
    s32 owner;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        pvars->angle = angle_add(pvars->angle, 0.12566371262073517f);
        pvars->scale = pvars->scale + 1.6000001430511475f;
        vec_scale(&beam_end, moby->matrix, pvars->scale);
        owner = (s32)moby->parent;
        vec_add_ba(&beam_end, &moby->position, &beam_end);
        moby_list_coll_on();
        hit = coll_line(&moby->position, &beam_end, 0, owner, 0);
        if (hit != 0) {
            hit_moby = coll_line_result.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            pvars->scale = vec_distance(&moby->position, &coll_line_result.position);
            if (coll_line_result.surface > 0) {
                *(vu0_q *)&pvars->pos = *(vu0_q *)&coll_line_result.position;
                pvars->unk_24 = 1;
                pvars->pos.z = pvars->pos.z + 0.1f;
            }
            if (coll_line_result.moby == hero_moby[0]) {
                vec_set_length(&impulse, moby->matrix, 0.10000000894069672f);
                damage_queue_add((s32)coll_line_result.moby, (s32)moby->parent, 1, &coll_line_result.position, &impulse, (f32)pvars->damage);
                moby_set_triggered(moby->parent, 1);
            }
            moby_set_state(moby, 1, -1);
        } else {
            moby->state_time += 1;
            if (moby->state_time >= 0x33) {
                moby_set_state(moby, 1, -1);
            }
        }
        draw_callback_add(beam_shot_draw, moby);
        break;
    case 1:
        if (pvars->unk_14 < 0.5f) {
            vec_scale(&beam_end, moby->matrix, pvars->scale);
            vec_add_ba(&beam_end, &moby->position, &beam_end);
            if (coll_line(&moby->position, &beam_end, 0, (s32)moby->parent, 0) != 0) {
                if ((u8 *)coll_line_result.moby == hero_moby[0]) {
                    vec_set_length(&impulse, moby->matrix, 0.10000000894069672f);
                    damage_queue_add((s32)coll_line_result.moby, (s32)moby->parent, 1, &coll_line_result.position, &impulse, (f32)pvars->damage);
                    moby_set_triggered(moby->parent, 1);
                }
            }
        }
        beam_shot_update_blast(moby);
        pvars->angle = angle_add(pvars->angle, 0.12566371262073517f);
        pvars->unk_14 = pvars->unk_14 + 0.09600000083446503f;
        if (pvars->unk_14 >= 1.0f) {
            pvars->unk_14 = 1.0f;
            if (pvars->unk_24 != 0) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_set_state(moby, 3, -1);
            }
        }
        draw_callback_add(beam_shot_draw, moby);
        break;
    case 2:
        if (beam_shot_update_blast(moby) != 0) {
            moby_set_state(moby, 3, -1);
        }
        draw_callback_add(beam_shot_draw, moby);
        break;
    case 3:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L07_003B15A8 */

/* localdecomp:start func_L07_003B1958 */
/* Spawns a beam shot (class 0x19F3) at position with the given yaw and pitch, owned by parent;
   kind is stored as the damage of the beam. Returns the new moby or 0. */
struct Moby *beam_shot_spawn(void *parent, vu0_q *position, f32 yaw, f32 pitch, u8 damage) {
    extern struct Moby *moby_spawn(s32, s32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 rand_angle(void);
    extern f32 rand_range(f32, f32);
    struct Moby *moby;
    struct BeamShotL07Vars *pvars;
    moby = moby_spawn(0x19F3, 0x80);
    if (moby != 0) {
        moby->parent = parent;
        pvars = moby->pvar;
        *(vu0_q *)&moby->position = *position;
        moby->rotation.y = pitch;
        moby->rotation.z = yaw;
        moby->draw_dist = 0;
        moby->update_dist = 0xFF;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        pvars->unk_10 = 0;
        pvars->angle = rand_angle();
        pvars->unk_20 = rand_range(0.0f, 1.0f);
        pvars->damage = damage;
        moby_set_state(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L07_003B1958 */

/* localdecomp:start func_L07_003B1A30 */
extern struct Hero hero;
/*
 * Updates the blast where the beam struck: a damage sphere while the timer at pvars+0x1C is below
 * 1.6, and a scroll value. Returns 1 once the timer has reached 2 or if the beam hit nothing,
 * otherwise 0.
 */
s32 beam_shot_update_blast(struct Moby *moby) {
    extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern void moby_set_triggered(void *, s32);
    struct BeamShotVars *pvars = moby->pvar;
    f32 radius;
    s32 hits, left;
    u8 **entry;
    if (pvars->unk_24) {
    if (pvars->radius < 1.6f) {
        radius = pvars->radius;
        if (radius < 1.0f) radius *= 0.7f;
        else radius = 0.7f;
        hits = ball_damage_pushed(moby->parent, pvars, 1, 0, 1, 0, radius, (f32)pvars->damage, 1.0f);
        if (hits > 0) {
            entry = sphere_hit_mobys_l07;
            left = hits;
            do {
                if (*entry == (u8 *)hero.body_moby)
                    moby_set_triggered(moby->parent, 1);
                --left;
                ++entry;
            } while (left);
        }
    }
    pvars->unk_20 += 0.096f;
    if (pvars->unk_20 > 1.0f) pvars->unk_20 -= 1.0f;
    if (!(pvars->radius < 1.0f)) {
        pvars->radius += 0.036000002175569534f;
        if (pvars->radius >= 2.0f) {
            pvars->radius = 2.0f;
            goto done;
        }
    } else {
        pvars->radius += 0.06000000238418579f;
        if (pvars->radius >= 1.0f) pvars->radius = 1.0f;
    }
    return 0;
    }
done:
    return 1;
}
/* localdecomp:end func_L07_003B1A30 */

/* localdecomp:start func_L07_003B1C08 */
extern vu0_v4 world_up_vector __attribute__((section(".sdata")));
extern Vec3f fx_strip_positions[];
extern u32 fx_strip_colours[];
extern f32 fx_strip_uvs[];
typedef struct {
    /* 0x00 */ f32 u, v;
} BeamShotUv;
extern BeamShotUv quad_corner_uvs[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DE448, 4");

static __inline__ void put_003B1C08(Vec3f *d, vu0_v4 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Draw callback of the beam shot: draws the tapering beam and a ribbon twisting around it while
   they fade, and, if the beam hit something, a flat quad, an upright quad and a scrolling glow
   at the impact point. */
void beam_shot_draw(void *moby_arg) {
    extern void vec_scale(void *, void *, f32);
    extern void vec3_cross(void *, void *, void *);
    extern void vec_set_length(void *, void *, f32);
    extern void copy_memory_aligned(void *, void *, s32);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern f32 angle_wrap_front(f32);
    extern u32 colour_lerp(u32, u32, f32);
    extern long fx_tex0(s32);
    extern void packet_set_gs_register(s32, unsigned long);
    extern void fx_strip_vu1_setup(void);
    extern void fx_strip(s32, void *, void *, void *, s32);
    vu0_v4 beam_end;
    vu0_v4 beam;
    vu0_v4 corner;
    vu0_v4 end_side;
    vu0_v4 start_side;
    vu0_v4 to_camera;
    vu0_v4 quad;
    vu0_v4 ribbon_point;
    vu0_v4 ribbon_offset;
    vu0_v4 vertex;
    vu0_v4 scaled_offset;
    struct BeamShotVars *pvars;
    f32 fade;
    f32 t;
    f32 angle;
    f32 c;
    f32 d;
    f32 width;
    f32 step;
    f32 freq;
    f32 alpha;
    f32 size;
    u32 color;
    u32 color1;
    u32 color2;
    u32 color3;
    u32 edge;
    s32 i;
    s32 j;
    s32 k;
    struct Moby *moby = moby_arg;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD || moby->oclass != 0x19F3) {
        return;
    }
    pvars = moby->pvar;
    if (pvars->unk_14 < 1.0f) {
        corner = moby->position;
        vec_scale(&beam, moby->matrix, pvars->scale);
        vec_add_ba(&beam_end, &corner, &beam);
        fade = 1.0f - pvars->unk_14;
        packet_set_gs_register(6, fx_tex0(0x17));
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x42, 0x8000000044UL);
        fx_strip_vu1_setup();
        vec_sub_ba(&to_camera, annihilation_camera, &beam_end);
        vec3_cross(&end_side, &beam, &to_camera);
        vec_set_length(&end_side, &end_side, fade * 0.2f);
        vec_sub_ba(&to_camera, annihilation_camera, &corner);
        vec3_cross(&start_side, &beam, &to_camera);
        vec_set_length(&start_side, &start_side, fade * 0.05f);
        vec_add_ab(&quad, &beam_end, &end_side);
        put_003B1C08(&fx_strip_positions[0], &quad);
        vec_sub_ab(&quad, &beam_end, &end_side);
        put_003B1C08(&fx_strip_positions[1], &quad);
        vec_add_ab(&quad, &corner, &start_side);
        put_003B1C08(&fx_strip_positions[2], &quad);
        vec_sub_ab(&quad, &corner, &start_side);
        put_003B1C08(&fx_strip_positions[3], &quad);
        color1 = ((s32)(fade * 160.0f) << 24) | 0x806040;
        fx_strip_colours[1] = color1;
        fx_strip_colours[0] = color1;
        fx_strip_colours[3] = 0x800603;
        fx_strip_colours[2] = 0x800603;
        fx_strip(4, fx_strip_positions, fx_strip_colours, quad_corner_uvs, 1);

        packet_set_gs_register(6, fx_tex0(0x15));
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x42, 0x8000000048UL);
        fx_strip_vu1_setup();
        color = ((s32)(fade * 64.0f) << 24) | 0x202020;
        freq = pvars->scale * 6.2831855f * 0.125f;
        width = pvars->unk_14 * 1.5f + 0.5f;
        step = pvars->unk_14 * 0.8f + 0.2f;
        vec_neg(&beam, &beam);
        for (i = 0; i <= 20; i++) {
            t = (f32)i / 20.0f;
            angle = angle_wrap_front(t * freq + pvars->angle);
            vec_scale(&ribbon_point, &beam, t * t);
            vec_add_ab(&ribbon_point, &beam_end, &ribbon_point);
            qzero(&ribbon_offset);
            c = fast_cos(angle);
            if (c != 0.0f) {
                vec_scale(&vertex, &moby->matrix[1], c);
                vec_add_ab(&ribbon_offset, &ribbon_offset, &vertex);
            }
            c = fast_sin(angle);
            if (c != 0.0f) {
                vec_scale(&vertex, &moby->matrix[2], c);
                vec_add_ab(&ribbon_offset, &ribbon_offset, &vertex);
            }
            vec_scale(&scaled_offset, &ribbon_offset, width);
            vec_add_ab(&vertex, &ribbon_point, &scaled_offset);
            put_003B1C08(&fx_strip_positions[i * 2], &vertex);
            vec_scale(&scaled_offset, &ribbon_offset, width + step);
            vec_add_ab(&vertex, &ribbon_point, &scaled_offset);
            put_003B1C08(&fx_strip_positions[i * 2 + 1], &vertex);
            edge = colour_lerp(color, 0xFFFFFF, t);
            fx_strip_colours[i * 2] = edge;
            fx_strip_colours[i * 2 + 1] = edge;
            fx_strip_uvs[i * 4] = t;
            fx_strip_uvs[i * 4 + 2] = t;
            fx_strip_uvs[i * 4 + 3] = 1.0f;
            fx_strip_uvs[i * 4 + 1] = 0.0f;
        }
        fx_strip(0x2A, fx_strip_positions, fx_strip_colours, fx_strip_uvs, 1);
    }
    if (pvars->unk_24 != 0) {
        packet_set_gs_register(6, fx_tex0(0xB));
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x42, 0x8000000048UL);
        fx_strip_vu1_setup();
        if (pvars->radius > 1.0f) {
            size = 1.0f;
            alpha = 2.0f - pvars->radius;
        } else {
            alpha = pvars->radius;
            size = alpha;
        }
        for (j = 0; j < 4; j++) {
            copy_memory_aligned(&fx_strip_positions[j], pvars, 12);
            if (j < 2) {
                d = -size;
            } else {
                d = size;
            }
            if (j == 0 || j == 3) {
                fx_strip_positions[j].x += d;
            } else {
                fx_strip_positions[j].y += d;
            }
        }
        color2 = ((s32)(alpha * 255.0f) << 24) | 0x804020;
        fx_strip_colours[3] = color2;
        fx_strip_colours[2] = color2;
        fx_strip_colours[1] = color2;
        fx_strip_colours[0] = color2;
        fx_strip(4, fx_strip_positions, fx_strip_colours, quad_corner_uvs, 1);

        packet_set_gs_register(6, fx_tex0(0x17));
        packet_set_gs_register(8, 0);
        packet_set_gs_register(0x42, 0x8000000048UL);
        fx_strip_vu1_setup();
        vec_sub_ba(&beam, annihilation_camera, pvars);
        vec3_cross(&beam_end, &beam, &world_up_vector);
        vec_set_length(&beam_end, &beam_end, size * 0.8f);
        vec_add_ba(&corner, pvars, &beam_end);
        put_003B1C08(&fx_strip_positions[0], &corner);
        vec_sub_ba(&corner, pvars, &beam_end);
        put_003B1C08(&fx_strip_positions[1], &corner);
        end_side = pvars->pos;
        end_side.z += size + size;
        vec_add_ba(&corner, &end_side, &beam_end);
        put_003B1C08(&fx_strip_positions[2], &corner);
        vec_sub_ab(&corner, &end_side, &beam_end);
        put_003B1C08(&fx_strip_positions[3], &corner);
        color3 = ((s32)(alpha * 128.0f) << 24) | 0x804020;
        fx_strip_colours[1] = color3;
        fx_strip_colours[0] = color3;
        fx_strip_colours[3] = 0x804020;
        fx_strip_colours[2] = 0x804020;
        for (k = 0; k < 4; k++) {
            ((BeamShotUv *)fx_strip_uvs)[k].u = quad_corner_uvs[k].u - pvars->unk_20;
            ((BeamShotUv *)fx_strip_uvs)[k].v = quad_corner_uvs[k].v;
        }
        fx_strip(4, fx_strip_positions, fx_strip_colours, fx_strip_uvs, 1);
    }
}
/* localdecomp:end func_L07_003B1C08 */

/* localdecomp:start func_L07_003B24C8 */
/*
 * Updates a trigger-driven mechanism: state 1 waits for the hero to enter its cuboid, state 2
 * extends it, state 3 holds it open and state 4 retracts it. Bit 4 of the byte is the on/off
 * request.
 */
void extending_platform_update(struct Moby *moby)
{
    extern void mat3_from_euler_vu0(void *, void *);
    extern void extending_platform_reset(struct Moby *);
    extern s32 point_in_cuboid(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void class_sounds_stop(s32, void *);
    extern void moby_set_state(void *, s32, s32);
    extern void extending_platform_place_parts(struct Moby *);
    struct ExtendingPlatformVars *pvars = moby->pvar;
    if (moby->state == 0) {
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        extending_platform_reset(moby);
    }
    switch (moby->state) {
    case 1:
        if (pvars->cuboid_index != -1 && point_in_cuboid(hero_position, pvars->cuboid_index, 0))
            moby->pending_flags |= 4;
        if (moby->pending_flags & 4) moby_set_state(moby, 2, -1);
        break;
    case 2:
        if (moby_state_entered(moby)) {
            class_sound_play(0, 4, moby, 0x1D79);
            if (pvars->moby_index != -1)
                ((u8 *)(annihilation_moby_base + (pvars->moby_index << 8)))[0xBE] |= 4;
        }
        if (!(moby->pending_flags & 4)) {
            class_sounds_stop(0, moby);
            moby_set_state(moby, 4, -1);
            break;
        }
        pvars->unk_14 += 0.012f;
        if (pvars->unk_14 >= 1.0f) {
            pvars->unk_14 = 1.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 3, -1);
        }
        extending_platform_place_parts(moby);
        break;
    case 3:
        if (!(moby->pending_flags & 4)) moby_set_state(moby, 4, -1);
        break;
    case 4:
        if (moby_state_entered(moby)) {
            class_sound_play(0, 4, moby, 0x1D79);
            if (pvars->moby_index != -1)
                ((u8 *)(annihilation_moby_base + (pvars->moby_index << 8)))[0xBE] &= 0xFB;
        }
        if (moby->pending_flags & 4) {
            class_sounds_stop(0, moby);
            moby_set_state(moby, 2, -1);
            break;
        }
        pvars->unk_14 -= 0.012f;
        if (pvars->unk_14 <= 0.0f) {
            pvars->unk_14 = 0.0f;
            class_sounds_stop(0, moby);
            moby_set_state(moby, 1, -1);
        }
        extending_platform_place_parts(moby);
        break;
    }
}
/* localdecomp:end func_L07_003B24C8 */

/* localdecomp:start func_L07_003B2738 */
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
} TurretAimAtTargetCenterPart;

/* Places the three linked mobys from the progress at pvars+0x14: the first rises from the base
   and the other two sit mirrored to either side of it. */
void extending_platform_place_parts(struct Moby *moby) {
    extern f32 cosine_ease(f32, f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern void moby_update_bounds(void *);
    struct Moby *self = moby;
    struct ExtendingPlatformPlacePartsVars *pvars = self->pvar;
    TurretAimAtTargetCenterPart *center_part = annihilation_moby_base + (pvars->moby_index << 8);
    vu0_v4 side_offset;
    f32 spread;
    center_part->unk_18 = self->position.z + pvars->unk_18 * cosine_ease(2.025f, 6.5f, pvars->unk_14);
    spread = cosine_ease(1.96f, 6.7f, pvars->unk_14);
    vec_scale(&side_offset, &self->matrix[1], pvars->unk_18 * spread);
    side_offset.z = pvars->unk_18 * -0.52f;
    { u8 *a = annihilation_moby_base + (pvars->moby_index2 << 8);
    vec_add_ab(a + 0x10, &self->position, &side_offset);
    moby_update_bounds(a); }
    side_offset.x = -side_offset.x;
    side_offset.y = -side_offset.y;
    { u8 *b = annihilation_moby_base + (pvars->moby_index3 << 8);
    vec_add_ab(b + 0x10, &self->position, &side_offset);
    moby_update_bounds(b); }
}
/* localdecomp:end func_L07_003B2738 */

/* localdecomp:start func_L07_003B2870 */
extern void extending_platform_place_parts(struct Moby *);
/* Resets the mechanism to retracted and switched off, places its parts and goes to state 1. */
void extending_platform_reset(struct Moby *moby) {
    struct ExtendingPlatformResetVars *pvars = moby->pvar;
    moby->pending_flags &= ~4;
    pvars->unk_14 = 0;
    extending_platform_place_parts(moby);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003B2870 */

/* localdecomp:start func_L07_003B28B8 */

/* from rac4-decomp's func_L01_0045B5D8 */
s32 turret_is_idle(struct Moby *moby) {
    return moby->state < 2;
}
/* localdecomp:end func_L07_003B28B8 */

/* localdecomp:start func_L07_003B28C8 */
#include "vu0.h"
extern void wheeled_boss_init(struct Moby *);
extern void wheeled_boss_update_common(struct Moby *);
extern s32 rand_below(s32);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern void wheeled_boss_set_phase(struct Moby *, u8);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short(void *);
extern void wheeled_boss_set_state(struct Moby *, s32);
extern void walker_step_facing_point(void *, void *);
extern void wheeled_boss_spin_wheels(struct Moby *, vu0_v4 *);
extern f32 dist2_xy(void *, void *);
extern void wheeled_boss_choose_attack(struct Moby *);
extern void wheeled_boss_sweep_arms(struct Moby *);
extern void wheeled_boss_flame_jets(void *, s16, f32);
extern void wheeled_boss_drive(struct Moby *, f32);
extern void wheeled_boss_raise_arms(struct Moby *);
extern s32 ball_damage_pushed_at_joint(void *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 anim_frame_reached(void *, f32);
extern void wheeled_boss_fire(struct Moby *);
/* Main update of a wheeled boss. Changes phase at 80, 50 and 25 percent health with a voice
   line, and runs its states: driving in, choosing the next attack, sweeping with flame jets, and
   firing volleys. */
void wheeled_boss_update(struct Moby *moby) {
    vu0_q wheel_positions[6];
    vu0_q *dst, *src;
    struct WheeledBossVars *pvars;
    u8 *position;
    s32 i;
    if (moby->state == 0) wheeled_boss_init(moby);
    wheeled_boss_update_common(moby);
    pvars = moby->pvar;
    /* The byte at +0x95 is the phase, 0 to 3. */
    switch (moby->behavior) {
    case 0:
        if (pvars->damage.health < (f32)pvars->damage.max_health * 0.8f) {
            if (rand_below(2)) {
                sound_stream_queue_add(18, (s32)moby, 0, 100);
                pvars->unk_66B |= 1;
            } else {
                sound_stream_queue_add(19, (s32)moby, 0, 100);
                pvars->unk_66B |= 2;
            }
            wheeled_boss_set_phase(moby, 1);
            pvars->unk_668 = 255;
        }
        break;
    case 1:
        if (pvars->damage.health < (f32)pvars->damage.max_health * 0.5f) {
            sound_stream_queue_add(21, (s32)moby, 0, 100);
            wheeled_boss_set_phase(moby, 2);
            pvars->unk_668 = 255;
        }
        break;
    case 2:
        if (pvars->damage.health < (f32)pvars->damage.max_health * 0.25f) {
            if (pvars->unk_66B & 1) {
                sound_stream_queue_add(19, (s32)moby, 0, 100);
                pvars->unk_66B |= 2;
            } else {
                sound_stream_queue_add(18, (s32)moby, 0, 100);
                pvars->unk_66B |= 1;
            }
            wheeled_boss_set_phase(moby, 3);
            pvars->unk_668 = 255;
        }
        break;
    }
    switch (moby->state) {
    case 1: break;
    case 2:
        walker_step_in_place(moby);
        if (timer_tick_short(pvars->unk_19E)) wheeled_boss_set_state(moby, 3);
        break;
    case 3:
        wheeled_boss_set_state(moby, 4);
        break;
    case 4:
        position = &moby->position;
        dst = wheel_positions;
        src = (vu0_q *)&pvars->unk_1AF[385];
        i = 5;
        do {
            *dst++ = *src++;
        } while (--i >= 0);
        walker_step_facing_point(moby, (u8 *)pvars->controller + 0x10);
        wheeled_boss_spin_wheels(moby, wheel_positions);
        if (dist2_xy(position, (u8 *)pvars->controller + 0x10) < 484.0f) {
            pvars->unk_1AE = 1;
            wheeled_boss_set_state(moby, 5);
        }
        break;
    case 5:
        wheeled_boss_choose_attack(moby);
        break;
    case 6:
        if (timer_tick_short(&pvars->timer_664)) {
            if (timer_tick_short(&pvars->timer_660) ||
                dist2_xy(&moby->position, &pvars->target_info.position) < 196.0f) {
                wheeled_boss_set_state(moby, 7);
                break;
            }
        }
        wheeled_boss_drive(moby, 13.0f);
        break;
    /* State 7 sweeps both arms with flame jets; 9 to 11 are the wait, wind-up and firing of a
       volley; pvars+0x666 counts the shots left. */
    case 7:
        wheeled_boss_sweep_arms(moby);
        wheeled_boss_flame_jets(moby, moby->state_time, 1.0f);
        ++moby->state_time;
        wheeled_boss_drive(moby, 8.0f);
        if (moby_is_triggered(moby)) {
            if (!pvars->timer_66E) {
                if (rand_below(20)) sound_stream_queue_add(22, (s32)moby, 0, 100);
                else sound_stream_queue_add(26, (s32)moby, 0, 100);
                pvars->timer_66E = rand_below(167) + 333;
            }
            wheeled_boss_set_state(moby, 8);
        } else {
            if (pvars->timer_660 == -1 || !timer_tick_short(&pvars->timer_660)) break;
            if (moby->behavior == 3) moby_set_triggered(moby, 1);
            wheeled_boss_set_state(moby, 8);
        }
        break;
    case 8:
        wheeled_boss_sweep_arms(moby);
        wheeled_boss_flame_jets(moby, -1, (f32)pvars->timer_660 / 42.0f);
        if (timer_tick_short(&pvars->timer_660)) {
            if (moby_is_triggered(moby)) wheeled_boss_set_state(moby, 12);
            else wheeled_boss_set_state(moby, 5);
        }
        break;
    case 9:
        if (timer_tick_short(&pvars->timer_664)) {
            if (timer_tick_short(&pvars->timer_660) ||
                dist2_xy(&moby->position, &pvars->target_info.position) > 144.0f) {
                wheeled_boss_set_state(moby, 10);
                break;
            }
        }
        wheeled_boss_drive(moby, 13.0f);
        break;
    case 10:
        if (moby_state_entered(moby)) {
            if (!pvars->timer_66C) {
                if ((*(unsigned long *)&pvars->unk_668 & 0xC000000) == 0xC000000)
                    pvars->unk_66B &= 0xF3;
                if ((*(unsigned long *)&pvars->unk_668 & 0xC000000) == 0x4000000 ||
                    rand_below(2)) {
                    sound_stream_queue_add(24, (s32)moby, 0, 100);
                    pvars->unk_66B |= 8;
                } else {
                    sound_stream_queue_add(23, (s32)moby, 0, 100);
                    pvars->unk_66B |= 4;
                }
                pvars->timer_66C = rand_below(250) + 500;
            }
            if (pvars->unk_667 == 2) pvars->unk_667 = 1;
            else if (pvars->unk_667 == 1) pvars->unk_667 = 2;
        }
        walker_step_in_place(moby);
        wheeled_boss_raise_arms(moby);
        ball_damage_pushed_at_joint(moby, 13, 1.5f, 1, (f32)pvars->damage.damage2, 1.5f, 0, 1, 0);
        if (anim_frame_reached(moby, 19.0f)) {
            wheeled_boss_fire(moby);
            --pvars->unk_666;
            wheeled_boss_set_state(moby, 11);
        }
        break;
    case 11: {
        f32 size, range;
        walker_step_in_place(moby);
        wheeled_boss_raise_arms(moby);
        size = 1.5f;
        range = 1.5f;
        ball_damage_pushed_at_joint(moby, 13, size, 1, (f32)pvars->damage.damage2, range, 0, 1, 0);
        if (moby->anim_flags & 2) {
            if (!pvars->unk_666) {
                ++pvars->unk_668;
                wheeled_boss_set_state(moby, 5);
            } else if (moby_is_triggered(moby)) {
                ++pvars->unk_668;
                wheeled_boss_set_state(moby, 12);
            } else {
                if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 0);
                moby_set_state(moby, 10, -1);
            }
        }
        break;
    }
    case 12:
        wheeled_boss_drive(moby, 17.0f);
        wheeled_boss_raise_arms(moby);
        if (moby->anim_flags & 2) wheeled_boss_set_state(moby, 5);
        break;
    }
}
/* localdecomp:end func_L07_003B28C8 */

/* localdecomp:start func_L07_003B3028 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 moby_get_colour_packed(void *);
extern void wheeled_boss_reset(struct Moby *);
extern void wheeled_boss_start(struct Moby *);

/* One-time setup of the wheeled boss: fills its movement and turning parameters, saves the base
   health values, registers the spawn and reset callbacks and resets it. */
void wheeled_boss_init(struct Moby *moby) {
    struct WheeledBossVars *pvars = moby->pvar;
    u16 base_health;

    pvars->damage.aim_height = 1.0f;
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    pvars->damage.life_state = 3;
    pvars->max_health = (u16)pvars->damage.max_health;
    pvars->damage.suckable = 0;
    pvars->damage.riftable = 0;
    base_health = moby->xp;
    pvars->damage.hit_sound = 0;
    pvars->unk_D4 = 0;
    pvars->walker_radius = 3.0f;
    pvars->clearance = 1.0f;
    pvars->step_up = 1.5f;
    pvars->step_down = 0.25f;
    pvars->max_slope = 3.1415927f;
    pvars->turn_limit = 0.17453292f;
    pvars->gravity = 0.00392f;
    pvars->base_health = base_health;
    walker_set_params(moby, 0.008f, 0.20000002f, 0.0025132743f, 0.06283186f);
    pvars->unk_194 = wheeled_boss_start;
    pvars->unk_198 = wheeled_boss_reset;
    pvars->unk_1AD = 0xFF;
    pvars->unk_19C = -1;
    pvars->colour = moby_get_colour_packed(moby);
    wheeled_boss_reset(moby);
}
/* localdecomp:end func_L07_003B3028 */

/* localdecomp:start func_L07_003B3160 */
extern f32 moby_hit_damage(void *, s32);
extern void item_damage_tally_add(void *, s32, f32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_colour_pulse_update(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void skill_point_award(s32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void crate_debris_spawn(void *, s32, void *, f32, f32, f32, f32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32);
extern void sound_stream_queue_clear(void);
extern void enemy_group_kill(void *);
extern s32 arena_controller_target_zone(s32);
extern void wheeled_boss_exhaust(struct Moby *);
extern void hud_l01_health_gauge_show(s32, s32, f32);
extern void wheeled_boss_update_pose(struct Moby *);

/* Handles damage and per-frame upkeep for the wheeled boss: subtracts health (with an occasional
   voice line on a big hit), blows it up at zero, and otherwise updates the target, exhaust,
   health gauge, pose and timers. */
void wheeled_boss_update_common(struct Moby *moby) {
    struct WheeledBossVars *pvars = moby->pvar;
    WheeledBossDamageData damage_data;
    f32 damage, old_health;
    s32 damage_record;

    if (moby->state == 1) return;
    damage_record = damage_queue_get(moby, -1, 0);
    damage = moby_hit_damage(moby, damage_record);
    moby->hit = 255;
    if ((moby->mode_flags & 0x4000) && damage > 0.0f) {
        moby_play_sound(7, 0, moby);
        old_health = pvars->damage.health;
        pvars->damage.health = old_health - damage;
        item_damage_tally_add(moby, pvars->damage.weapon, damage);
        pvars->pulse.to[0] = 255;
        if (pvars->damage.weapon != 9 && pvars->damage.weapon != 25) pvars->unk_676 = 0;
        moby_hit_flash_start_front(moby, &pvars->pulse);
        if (pvars->damage.health < old_health - (f32)pvars->damage.max_health * 0.1f && pvars->timer_670 == 0) {
            sound_stream_queue_add(20, (s32)moby, 0, 100);
            pvars->timer_670 = rand_below(125) + 250;
        }
    }
    moby_colour_pulse_update(moby, &pvars->pulse);
    if (pvars->pulse.timer == 0) moby_set_colour_packed(moby, pvars->colour);
    if (pvars->damage.health <= 0.0f) {
        if (pvars->unk_676) skill_point_award(8);
        damage_data = *(WheeledBossDamageData *)&pvars->pulse;
        moby_set_colour(moby, damage_data.b[4], damage_data.b[5], damage_data.b[6]);
        crate_debris_spawn(moby, 0x3FFF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                          255, 180, 0, 0, 35, 0, 3);
        sound_stream_queue_clear();
        sound_stream_queue_add(81, (s32)moby, 0, 100);
        enemy_group_kill(moby);
    } else if (pvars->damage.swallowed) {
        enemy_group_kill(moby);
        pvars->damage.swallowed = 0;
    } else if (pvars->damage.sucked_in) {
        enemy_group_kill(moby);
        pvars->damage.sucked_in = 0;
    } else {
        enemy_roster_add(moby, 3);
        damage_record = arena_controller_target_zone(pvars->controller);
        ((s32 (*)(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32))enemy_find_target)(
            moby, 0.0f, 0.0f, 1.0f, damage_record, 0, 0, 0, 0, 1, 0, 0, 0);
        wheeled_boss_exhaust(moby);
        hud_l01_health_gauge_show(6, 0, pvars->damage.health / (f32)pvars->damage.max_health);
        wheeled_boss_update_pose(moby);
        timer_tick_short(&pvars->timer_66C);
        timer_tick_short(&pvars->timer_66E);
        timer_tick_short(&pvars->timer_670);
    }
}
/* localdecomp:end func_L07_003B3160 */

/* localdecomp:start func_L07_003B34A0 */
extern void moby_remove_joint_layer(void *, void *);
extern void arena_enemy_deactivate(void *);

/* Reset callback: detaches the joint layers, clears the tint, releases the camera+0x144 slot and
   goes to state 1. */
void wheeled_boss_reset(struct Moby *moby) {
    struct WheeledBossVars *pvars = moby->pvar;
    u8 *wheel_layer = &pvars->unk_1AF[1];
    u8 *layer_active = &pvars->unk_1AF[2];
    s32 i;

    for (i = 5; i >= 0; i--) {
        if (*layer_active != 0) {
            moby_remove_joint_layer(moby, wheel_layer);
        }
        wheel_layer += 0x40;
        layer_active += 0x40;
    }
    if (pvars->unk_391 != 0) {
        moby_remove_joint_layer(moby, pvars->unk_390);
    }
    pvars->walker_flags &= ~0x10;
    pvars->pulse.to[0] = 0;
    pvars->pulse.to[1] = 0;
    pvars->pulse.to[2] = 0;
    {
        struct AnnihilationCameraRecord *camera = annihilation_camera;

        if ((u8 *)camera->unk_144 == moby) {
            camera->unk_144 = 0;
        }
    }
    arena_enemy_deactivate(moby);
    wheeled_boss_set_state(moby, 1);
}
/* localdecomp:end func_L07_003B34A0 */

/* localdecomp:start func_L07_003B3570 */
extern u8 story_flags[];
extern u8 player_bolts[];
/* Spawn callback: scales health by challenge mode or by the player's level (probably maximum
   health), hooks up the wheel layers and another at joint 13, and starts the fight in state 2. */
void wheeled_boss_start(struct Moby *moby) {
    extern s32 challenge_mode_active(void);
    extern f32 annihilation_scale_curve(s32);
    extern f32 hero_armor_damage_factor(s32);
    extern void fill_words(s32, s32, s32);
    extern void joint_layer_hook(void *, s32, s32);
    extern void wheeled_boss_save_wheel_positions(void *);
    extern void arena_enemy_activate(void *);
    extern void wheeled_boss_set_phase(struct Moby *, u8);
    extern void wheeled_boss_set_state(struct Moby *, s32);
    struct WheeledBossVars *pvars = moby->pvar;
    f32 scale, hit_points;
    s32 i;
    u8 *wheel_layer;
    u8 *turret_layer;
    struct AnnihilationCamera *camera;
    u8 damage;
    /* The level is captured the first time only, so retries keep the same difficulty. */
    if (!story_flags[0x84]) {
        story_flags[0x84] = player_bolts[8];
        story_flags[0xD8] = player_bolts[0x40];
    }
    if (challenge_mode_active()) scale = 5.0f;
    else scale = annihilation_scale_curve(story_flags[0x84]);
    pvars->damage.max_health = (s16)pvars->max_health * scale;
    hit_points = scale * (s16)pvars->base_health;
    pvars->damage.health = pvars->damage.max_health;
    if (hit_points > 65535.0f) hit_points = 65535.0f;
    moby->xp = hit_points;
    i = 0;
    turret_layer = pvars->unk_390;
    damage = (s32)(story_flags[0x84] / hero_armor_damage_factor(story_flags[0xD8]) * 0.125f);
    pvars->damage.damage = damage; pvars->damage.damage2 = damage; pvars->damage.damage3 = damage;
    moby->scale = moby->pclass->scale;
    wheel_layer = &pvars->unk_1AF[1];
    for (; i < 6; i++, wheel_layer += 0x40) {
        fill_words((s32)wheel_layer, 0, 0x40);
        joint_layer_hook(moby, i, (s32)wheel_layer);
    }
    fill_words((s32)turret_layer, 0, 0x40);
    joint_layer_hook(moby, 13, (s32)turret_layer);
    wheeled_boss_save_wheel_positions(moby);
    arena_enemy_activate(moby);
    camera = (struct AnnihilationCamera *)annihilation_camera;
    if (!camera->moby) { camera->moby = moby; camera->count = 0; }
    pvars->unk_668 = 0;
    pvars->unk_66B = 0;
    pvars->timer_66C = 0;
    pvars->timer_66E = 0;
    pvars->timer_670 = 0;
    pvars->unk_676 = 1;
    wheeled_boss_set_phase(moby, 0);
    wheeled_boss_set_state(moby, 2);
}
/* localdecomp:end func_L07_003B3570 */

/* localdecomp:start func_L07_003B3798 */

/* Sets the boss's phase byte and restarts: state 4 (drive in) until it has arrived once, then
   state 5. */
void wheeled_boss_set_phase(struct Moby *moby, u8 phase) {
    struct WheeledBossSetPhaseVars *pvars = moby->pvar;
    s32 state = pvars->unk_1AE == 0 ? 4 : 5;

    moby->behavior = phase;
    wheeled_boss_set_state(moby, state);
}
/* localdecomp:end func_L07_003B3798 */

/* localdecomp:start func_L07_003B37D0 */
/* Moves the wheeled boss to a new state, setting up that state's animation, speed, timers and
   voice. */
void wheeled_boss_set_state(struct Moby *moby, s32 state) {
    extern s32 rand_below(s32);
    extern s32 rand_int(s32, s32);
    extern f32 rand_range(f32, f32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_set_state(void *, s32, s32);
    struct WheeledBossVars *pvars = moby->pvar;
    switch (state) {
    case 1: case 3: break;
    case 2:
        if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 0);
        break;
    case 4:
        pvars->max_speed = 0.20000001788139343f;
        moby->mode_flags |= 0x5000;
        break;
    case 5:
        pvars->timer_664 = ((rand_below(10) + 20) * 5 + 2) / 6;
        if (moby->behavior >= 2) {
            if (moby->cur_seq != 3) moby_anim_blend(moby, 3, 0, 2);
        } else {
            if (moby->cur_seq != 1) moby_anim_blend(moby, 1, 0, 2);
        }
        pvars->max_speed = 0.20000001788139343f;
        pvars->walker_flags |= 0x10;
        break;
    case 6:
        pvars->timer_660 = ((rand_below(30) + 60) * 5 + 2) / 6;
        break;
    case 7:
        moby_set_triggered(moby, 0);
        pvars->unk_66A = 0;
        pvars->max_speed = (rand_range(0.0f, 1.0f) + 3.0f) * 0.020000001415610313f;
        pvars->phase = rand_range(0.0f, 2.0f);
        pvars->unk_65C = rand_range(0.0f, 2.0f);
        if (moby->cur_seq != 0) moby_anim_blend(moby, 0, 0, 3);
        break;
    case 8:
        pvars->timer_660 = 42;
        break;
    case 9:
        pvars->unk_667 = 1 << rand_int(0, 1);
        pvars->timer_660 = ((rand_below(30) + 60) * 5 + 2) / 6;
        break;
    case 10:
        moby_set_triggered(moby, 0);
        if (moby->cur_seq != 4) moby_anim_blend(moby, 4, 0, 0);
        break;
    case 11:
        if (moby->cur_seq != 6) moby_anim_blend(moby, 6, 0, 0);
        break;
    case 12:
        pvars->unk_66A = 0;
        pvars->unk_667 = 3;
        if (moby->cur_seq != 2) moby_anim_blend(moby, 2, 0, 2);
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L07_003B37D0 */

/* localdecomp:start func_L07_003B3A88 */
#include "structs/moby.h"
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_q saved_start[6];
} WheeledBossWheelPositions;
/* Drives the boss one step of at most distance around the point at pvars+0x80, turns it to face
   its travel direction (or the reverse, whichever is nearer the point), spins its wheels and
   damages what it runs into. */
void wheeled_boss_drive(struct Moby *moby, f32 distance) {
    extern void vec_set_length(void *, void *);
    extern f32 arena_steer_turn(void *, void *, void *, f32);
    extern s32 walker_step_weaving(void *, void *, f32);
    extern f32 dist2_xy(void *, void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 angle_add(f32, f32);
    extern void angle_approach(char *, char *, int, float, float, float, float);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void wheeled_boss_spin_wheels(struct Moby *, vu0_v4 *);
    extern void ball_damage_pushed(void *, void *, f32, f32, f32, s32, s32, s32, s32);
    vu0_v4 heading_point;
    vu0_v4 old_position;
    WheeledBossWheelPositions old_wheels;
    struct WheeledBossVars *pvars = moby->pvar;
    f32 yaw;
    vu0_q *source;
    s32 i;
    vu0_q *destination;
    vu0_q *saved_start;
    vec_sub_ab(&heading_point, &moby->position, &pvars->target_info.position);
    vec_set_length(&heading_point, &heading_point);
    vec_add_ab(&heading_point, &pvars->target_info.position, &heading_point);
    old_position = moby->position;
    saved_start = old_wheels.saved_start;
    source = (vu0_q *)&pvars->unk_1AF[385];
    destination = saved_start;
    for (i = 5; i >= 0; i--) {
        *destination++ = *source++;
    }
    walker_step_weaving(moby, &heading_point, arena_steer_turn((void *)pvars->controller, moby, &heading_point, 0.0f));
    if ((pvars->walker_flags & 0x10) && dist2_xy(&old_position, &moby->position) > 1.0000001111620804e-06f) {
        yaw = fast_atan2(moby->position.x - old_position.x, moby->position.y - old_position.y);
        if (fabs_asm(angle_sub(fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y), yaw)) > DEG_TO_RAD(90.0f)) {
            yaw = angle_add(yaw, 3.1415927410125732f);
        }
        angle_approach(&moby->rotation.z, pvars->unk_154, 0, yaw, pvars->accel, pvars->top, pvars->max_turn_speed);
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
    }
    wheeled_boss_spin_wheels(moby, saved_start);
    ball_damage_pushed(moby, &moby->position, 3.0f, 1.0f, 1.0f, 0x08000000, 0, 1, 0);
}
/* localdecomp:end func_L07_003B3A88 */

/* localdecomp:start func_L07_003B3C78 */
/* Advances the arm sweep cycle (period 1.5) and poses each arm, the two moving in opposite phase
   between -9 and 9 units to the sides. */
void wheeled_boss_sweep_arms(struct Moby *moby) {
    extern f32 cosine_ease(f32, f32, f32);
    extern void wheeled_boss_pose_arm(void *, s32, f32);
    struct WheeledBossVars *pvars = moby->pvar;
    f32 phase;
    f32 offset;
    s32 i;
    f32 period;

    period = 1.5f;
    phase = pvars->phase + 0.009000001f;
    pvars->phase = phase;
    if (phase > period) {
        phase -= period;
        pvars->phase = phase;
    }

    for (i = 0; i < 2; i++) {
        /* Each arm turns the shared phase into its own back-and-forth value from 0 to 1. */
        if (i == 0) {
            period = pvars->phase;
            if (period < 1.0f) {
                phase = period;
            } else {
                phase = (1.5f - period) * 2.0f;
            }
        } else {
            f32 b;

            /* the group's loop notes make flow count this read of p at loop depth 2 (9 refs),
               so global alloc gives p $s0 before i, as retail; rac2 precedent for the same effect:
               src/game/0034CEA0-menu-g8.c (do { } while (0) so a register's refs count deeper) */
            do { b = pvars->phase; } while (0);
            if (b < 0.5f) {
                phase = b * 2.0f;
            } else {
                phase = 1.5f - b;
            }
        }
        phase = cosine_ease(-7.0f, 7.0f, phase);
        if (i == 0) {
            offset = phase + -2.0f;
        } else {
            offset = phase + 2.0f;
        }
        wheeled_boss_pose_arm(moby, i, offset);
    }
}
/* localdecomp:end func_L07_003B3C78 */

/* localdecomp:start func_L07_003B3DB0 */
#include "vu0.h"

typedef union {
    vu0_q q;
    vu0_v4 v;
} ArmQuadVector;

typedef struct {
    u8 pad00[0x60];
    vu0_v4 target;
    u8 pad70[0x10];
} WheeledBossArmLayer;

/* `wheeled_boss_update_pose` steps through these shoulder and elbow layers for both sides. */
typedef struct {
    u8 pad00[0x3D0];
    WheeledBossArmLayer shoulder[2];
    WheeledBossArmLayer elbow[2];
} WheeledBossArmLayers;

/* Poses one arm (side 0 or 1) so that it reaches towards a point lateral_offset units to the
   side of the target: solves the shoulder's yaw and pitch, then the elbow's in the shoulder's
   frame, within joint limits. */
void wheeled_boss_pose_arm(struct Moby *moby, s32 side, f32 lateral_offset) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern void vec_set_length(void *, void *, f32);
    extern void moby_point_position(void *, s32, void *);
    extern f32 vec_length_xy(void *);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_wrap_front(f32);
    extern f32 angle_sub(f32, f32);
    extern void dir_from_angles(void *, f32, f32, f32);
    extern f32 vec_length(void *);
    extern f32 vec_distance_xy(void *, void *);
    extern f32 math_soft_clamp(f32, f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void matrix_invert_rotation(void *, void *);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    ArmQuadVector offset, target, joint, delta, aim, point, local;
    vu0_v4 armMatrix[3], yawMatrix[3];
    ArmQuadVector angles;
    struct Moby *moby_bytes = moby;
    struct WheeledBossVars *pvars = (struct WheeledBossVars *)moby_bytes->pvar;
    u8 *side_vars;
    const f32 pitchBias = -0.16f;
    const f32 restAngle = -1.65f;
    f32 sign = -1.0f;
    f32 yaw, pitch, length, difference, blend, weight, bend;

    if (!side) {
        sign = 1.0f;
    }
    yaw = angle_add(moby_bytes->rotation.z, pvars->layer.rotation.z);
    target.q = 0;
    target.v.x = lateral_offset * fast_sin(yaw);
    target.v.y = -lateral_offset * fast_cos(yaw);
    offset = target;
    vec_sub_ba(&target, &pvars->target_info.position, &moby_bytes->position);
    target.v.z = 0.0f;
    vec_set_length(&target, &target, 5.0f);
    vec_add_ba(&target, &moby_bytes->position, &target);
    vec_add_ba(&target, &target, &offset);

    moby_point_position(moby_bytes, side * 3 + 6, &joint);
    vec_sub_ab(&delta, &target, &joint);
    pitch = angle_wrap_front(fast_atan2(vec_length_xy(&delta), delta.v.z) + pitchBias);
    if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    dir_from_angles(&aim, 1.5f, angle_sub(yaw, sign * restAngle), pitch);
    length = vec_length(&aim);
    vec_add_ab(&aim, &joint, &aim);
    length *= 1.3089968f;
    difference = angle_sub(fast_atan2(target.v.x - aim.v.x, target.v.y - aim.v.y), yaw);

    blend = (4.0f - vec_distance_xy(&aim, &target)) / length;
    if (blend > 1.0f) {
        blend = 1.0f;
    } else if (blend < -1.0f) {
        blend = -1.0f;
    }
    if (blend > 0.0f) {
        blend *= 0.5235988f;
    } else {
        blend = -blend * -0.785398f;
    }
    weight = difference / (difference > 0.0f ? 0.5235988f : -0.785398f);
    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < -1.0f) {
        weight = -1.0f;
    }

    side_vars = (u8 *)pvars + side * sizeof(WheeledBossArmLayer);
    bend = angle_wrap_front(sign * difference * weight + blend * (1.0f - weight));
    bend = math_soft_clamp(bend, -0.785398f, 0.5235988f);
    ((WheeledBossArmLayer *)(side_vars + 0x3D0))->target.z = sign * bend;
    ((WheeledBossArmLayer *)(side_vars + 0x3D0))->target.x = sign * pitch;
    dir_from_angles(&point, 1.5f, angle_wrap_front(yaw + sign * (bend - restAngle)), pitch);
    vec_add_ba(&point, &joint, &point);
    vec_sub_ab(&local, &target, &point);

    angles.q = 0;
    angles.v.z = yaw;
    mat3_from_euler_vu0(yawMatrix, &angles);
    mat3_from_euler_vu0(armMatrix, &((WheeledBossArmLayers *)pvars)->shoulder[side].target);
    matrix_multiply(armMatrix, yawMatrix, armMatrix);
    matrix_invert_rotation(armMatrix, armMatrix);
    vec_rotate_by_matrix(&local, &local, armMatrix);

    {
        f32 *elbowYaw = &((WheeledBossArmLayer *)(side_vars + 0x4D0))->target.z;
        ((WheeledBossArmLayer *)(side_vars + 0x4D0))->target.y = -fast_atan2(vec_length_xy(&local), local.v.z);
        *elbowYaw = sign * fast_atan2(local.v.x, local.v.y);
        if (*elbowYaw > 0.785398f) {
            *elbowYaw = 0.785398f;
        } else if (*elbowYaw < -0.5235988f) {
            *elbowYaw = -0.5235988f;
        }
    }
}
/* localdecomp:end func_L07_003B3DB0 */

/* localdecomp:start func_L07_003B4250 */
extern void wheeled_boss_arm_muzzle_flames(void *, u8);

typedef struct {
    /* 0x000 */ u8 pad_00[0x414];
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ u8 pad_418[0x1C];
    /* 0x434 */ f32 unk_434;
} TurretAimAtTargetPvars;


/* For each arm selected by the bits at pvars+0x667, aims the shoulder to -90 degrees and emits
   muzzle flames once it has nearly got there. */
void wheeled_boss_raise_arms(struct Moby *moby) {
    struct WheeledBossVars *pvars = moby->pvar;
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((pvars->unk_667 >> i) & 1) {
            ((TurretAimAtTargetPvars *)((u8 *)pvars + i * 0x80))->unk_434 = -1.5707964f;
            if (angle_between(((TurretAimAtTargetPvars *)((u8 *)pvars + i * 0x80))->unk_414, -1.5707964f) < DEG_TO_RAD(10.0f))
                wheeled_boss_arm_muzzle_flames(moby, i);
        }
    }
}
/* localdecomp:end func_L07_003B4250 */
