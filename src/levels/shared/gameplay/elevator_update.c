#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_00334BD0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x30];
    u8 unk_30[0x3C];
    s32 unk_6C;
    vu0_v4 home;
    u8 pad80[0x10];
    s32 at_far_end;
    s32 counter;
    s32 sound_slot;
    f32 home_z2;
    s32 unk_A0;
    f32 home_z;
    f32 home_z3;
    s32 unk_AC;
    u8 vel[4];
    s32 cuboid_index;
} ElevatorVars;
extern s32 level_current;
extern u8 moby_kill_counts[];
extern u8 progress_flags[];
extern u8 sound_slots_base[];
extern struct Hero hero;
extern ElevatorUpdateView D_L32_00236080;
extern s32 hero_is_on_moby(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern f32 vec_distance(void *, void *);
extern void approach_eased(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop(s32);
extern s32 moby_state_entered(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);

static __inline__ f32 heroZ_00334BD0(void) {
    struct Hero *ratchet = &hero;
    return ratchet->pos.z;
}

/* Update of an elevator that travels between two heights: it sets off when the hero stands on
   it, counting the use in the saved counters, and can be called over when the hero is at the
   other end. It plays a sound while moving and records its motion so riders are carried. */
void elevator_update(struct Moby *moby) {
    ElevatorVars *vars = moby->pvar;
    vu0_v4 *position;
    vu0_v4 old_pos, old_angles, goal;
    s32 sound_slot;
    struct ElevatorRecord *slot;

    position = &moby->position;
    old_pos = *position;
    old_angles = moby->rotation;
    switch (moby->state) {
    case 0:
        vars->unk_AC = 0;
        vars->unk_6C |= 1;
        vars->home = moby->position;
        moby->state = 1;
        if (vars->unk_A0 == 0) {
            vars->home_z = vars->home.z;
            vars->home_z3 = vars->home_z2;
            vars->at_far_end = 0;
        } else {
            vars->at_far_end = 1;
            vars->home_z = vars->home_z2;
            vars->home_z3 = vars->home.z;
        }
        vars->counter = 0;
        vars->sound_slot = -1;
        break;
    case 1: {
        s32 uses;
        if (hero_is_on_moby(moby)) {
            vars->unk_AC = 1;
            if (moby->uid & 1) {
                slot = &moby_kill_counts[((s16)moby->uid >> 1) + level_current * 1024];
                if (((slot->counter >> 4) & 7) != 7) slot->counter += 0x10;
            } else {
                slot = &moby_kill_counts[((s16)moby->uid >> 1) + level_current * 1024];
                if ((slot->counter & 7) != 7) slot->counter += 1;
            }
            if (vars->at_far_end == 0) {
                moby_set_state(moby, 3, -1);
                if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                    vars->sound_slot = moby_play_sound(0, 4, moby);
                }
            } else {
                moby_set_state(moby, 2, -1);
                if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                    vars->sound_slot = moby_play_sound(0, 4, moby);
                }
            }
        }
        if (fabs_asm(moby->position.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 0 && heroZ_00334BD0() < moby->position.z && (vars->unk_AC == 1 || (progress_flags[moby->mission + level_current * 16] & 0x80)
                || D_L32_00236080.unk_464[(s16)moby->uid] != 0 || (uses = moby_kill_counts[((s16)moby->uid >> 1) + level_current * 1024], (moby->uid & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                vars->sound_slot = moby_play_sound(0, 4, moby);
            }
            moby_set_state(moby, 3, -1);
        } else if (fabs_asm(moby->position.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 1 && moby->position.z < heroZ_00334BD0() && (vars->unk_AC == 1 || (progress_flags[moby->mission + level_current * 16] & 0x80)
                || D_L32_00236080.unk_464[(s16)moby->uid] != 0 || (uses = moby_kill_counts[((s16)moby->uid >> 1) + level_current * 1024], (moby->uid & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                vars->sound_slot = moby_play_sound(0, 4, moby);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2:
        goal = old_pos;
        goal.z = vars->home_z;
        if (vec_distance(position, &goal) > 0.04f) {
            approach_eased(&moby->position.z, vars->vel, goal.z, 0.00280000013f, 0.0024f, 0.120000005f);
            vars->counter++;
        } else if (!hero_is_on_moby(moby)) {
            vars->at_far_end = 0;
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (slot->unk_DC == moby && slot->unk_D0 != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            moby->position = goal;
            vars->counter = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (slot->unk_DC == moby && slot->unk_D0 != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    case 3:
        moby_state_entered(moby);
        if (vars->home_z3 < moby->position.z) {
            struct Hero *ratchet = &hero;
            f32 hero_z = ratchet->pos.z;
            if (moby->position.z - hero_z < 2.8f && hero_z < moby->position.z) {
                if (point_in_cuboid(&ratchet->pos, vars->cuboid_index, 0) == 0) {
                    approach_eased(&moby->position.z, vars->vel, vars->home_z3, 0.00280000013f, 0.0024f, 0.120000005f);
                    vars->counter++;
                }
            } else {
                approach_eased(&moby->position.z, vars->vel, vars->home_z3, 0.00280000013f, 0.0024f, 0.120000005f);
                vars->counter++;
            }
        } else if (!hero_is_on_moby(moby) && moby->position.z <= vars->home_z3) {
            sound_slot = vars->sound_slot;
            vars->at_far_end = 1;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (slot->unk_DC == moby && slot->unk_D0 != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            vars->counter = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (slot->unk_DC == moby && slot->unk_D0 != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    }
    vec_sub_ba(&goal, &moby->position, &old_pos);
    moby_record_motion(vars->unk_30, &goal, &old_angles, &moby->rotation);
}
/* localdecomp:end func_L32_00334BD0 */
