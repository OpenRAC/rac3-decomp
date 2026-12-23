#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_00334BD0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x3C];
    s32 f6C;
    vu0_v4 home;
    u8 pad80[0x10];
    s32 at_far_end;
    s32 f94;
    s32 sound_slot;
    f32 f9C;
    s32 fA0;
    f32 fA4;
    f32 fA8;
    s32 fAC;
    u8 bB0[4];
    s32 fB4;
} ElevatorVars;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    ElevatorVars *v;
    u8 pad6C[0x44];
    u8 fB0;
    u8 padB1;
    u16 fB2;
    u8 padB4[0x3C];
    vu0_v4 rot;
} ElevatorMoby;
extern s32 level_current;
extern u8 moby_kill_counts[];
extern u8 progress_flags[];
extern u8 sound_slots_base[];
extern u8 hero[];
typedef struct { u8 pad0[0x464]; u8 f464[1]; } T_00334BD0;
extern T_00334BD0 D_L32_00236080;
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
    u8 *ratchet = hero;
    return *(f32 *)(ratchet + 0x88);
}

/* Update of an elevator that travels between two heights: it sets off when the hero stands on
   it, counting the use in the saved counters, and can be called over when the hero is at the
   other end. It plays a sound while moving and records its motion so riders are carried. */
void elevator_update(ElevatorMoby *moby) {
    ElevatorVars *vars = moby->v;
    vu0_v4 *position;
    vu0_v4 old_pos, old_angles, goal;
    s32 sound_slot;
    u8 *slot;

    position = &moby->pos;
    old_pos = *position;
    old_angles = moby->rot;
    switch (moby->state) {
    case 0:
        vars->fAC = 0;
        vars->f6C |= 1;
        vars->home = moby->pos;
        moby->state = 1;
        if (vars->fA0 == 0) {
            vars->fA4 = vars->home.z;
            vars->fA8 = vars->f9C;
            vars->at_far_end = 0;
        } else {
            vars->at_far_end = 1;
            vars->fA4 = vars->f9C;
            vars->fA8 = vars->home.z;
        }
        vars->f94 = 0;
        vars->sound_slot = -1;
        break;
    case 1: {
        s32 uses;
        if (hero_is_on_moby(moby)) {
            vars->fAC = 1;
            if (moby->fB2 & 1) {
                slot = &moby_kill_counts[((s16)moby->fB2 >> 1) + level_current * 1024];
                if (((*slot >> 4) & 7) != 7) *slot += 0x10;
            } else {
                slot = &moby_kill_counts[((s16)moby->fB2 >> 1) + level_current * 1024];
                if ((*slot & 7) != 7) *slot += 1;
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
        if (fabs_asm(moby->pos.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 0 && heroZ_00334BD0() < moby->pos.z && (vars->fAC == 1 || (progress_flags[moby->fB0 + level_current * 16] & 0x80)
                || D_L32_00236080.f464[(s16)moby->fB2] != 0 || (uses = moby_kill_counts[((s16)moby->fB2 >> 1) + level_current * 1024], (moby->fB2 & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                vars->sound_slot = moby_play_sound(0, 4, moby);
            }
            moby_set_state(moby, 3, -1);
        } else if (fabs_asm(moby->pos.z - heroZ_00334BD0()) > 3.0f && vars->at_far_end == 1 && moby->pos.z < heroZ_00334BD0() && (vars->fAC == 1 || (progress_flags[moby->fB0 + level_current * 16] & 0x80)
                || D_L32_00236080.f464[(s16)moby->fB2] != 0 || (uses = moby_kill_counts[((s16)moby->fB2 >> 1) + level_current * 1024], (moby->fB2 & 1) ? ((uses >> 4) & 7) : (uses & 7)))) {
            if (!sound_slot_active_for_moby(moby, vars->sound_slot)) {
                vars->sound_slot = moby_play_sound(0, 4, moby);
            }
            moby_set_state(moby, 2, -1);
        }
        break;
    }
    case 2:
        goal = old_pos;
        goal.z = vars->fA4;
        if (vec_distance(position, &goal) > 0.04f) {
            approach_eased(&moby->pos.z, vars->bB0, goal.z, 0.00280000013f, 0.0024f, 0.120000005f);
            vars->f94++;
        } else if (!hero_is_on_moby(moby)) {
            vars->at_far_end = 0;
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            moby->pos = goal;
            vars->f94 = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    case 3:
        moby_state_entered(moby);
        if (vars->fA8 < moby->pos.z) {
            u8 *ratchet = hero;
            f32 hero_z = *(f32 *)(ratchet + 0x88);
            if (moby->pos.z - hero_z < 2.8f && hero_z < moby->pos.z) {
                if (point_in_cuboid(ratchet + 0x80, vars->fB4, 0) == 0) {
                    approach_eased(&moby->pos.z, vars->bB0, vars->fA8, 0.00280000013f, 0.0024f, 0.120000005f);
                    vars->f94++;
                }
            } else {
                approach_eased(&moby->pos.z, vars->bB0, vars->fA8, 0.00280000013f, 0.0024f, 0.120000005f);
                vars->f94++;
            }
        } else if (!hero_is_on_moby(moby) && moby->pos.z <= vars->fA8) {
            sound_slot = vars->sound_slot;
            vars->at_far_end = 1;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            vars->f94 = 0;
        } else {
            sound_slot = vars->sound_slot;
            if (sound_slot != -1) {
                slot = sound_slots_base + (sound_slot << 7);
                if (*(void **)(slot + 0xDC) == moby && slot[0xD0] != 0) sound_stop(sound_slot);
            }
            vars->sound_slot = -1;
        }
        break;
    }
    vec_sub_ba(&goal, &moby->pos, &old_pos);
    moby_record_motion(vars->b30, &goal, &old_angles, &moby->rot);
}
/* localdecomp:end func_L32_00334BD0 */
