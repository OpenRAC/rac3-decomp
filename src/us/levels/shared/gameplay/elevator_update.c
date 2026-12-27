#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L32_00334220 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x30];
    u8 unk_30[0x3C];
    s32 unk_6C;
    vu0_v4 home;
    u8 pad80[0x10];
    s32 at_far_end;
    s32 counter;
    s32 snd;
    f32 unk_9C;
    s32 unk_A0;
    f32 home_z;
    f32 home2_z;
    s32 unk_AC;
    u8 vel[4];
    s32 cuboid_index;
} ElevatorVars;
extern s32 level_current_us;
extern u8 moby_kill_counts_us[];
extern u8 progress_flags_us[];
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern ElevatorUpdateView D_L32_00236080_00334220;
extern s32 hero_is_on_moby(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern f32 vec_distance_us(void *, void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern void sound_stop_us(s32);
extern s32 moby_state_entered(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_record_motion_us(void *, void *, void *, void *);

static __inline__ f32 heroZ_00334BD0(void) {
    struct Hero *hero = &hero_us;
    return hero->pos.z;
}

/* Update of an elevator that travels between two heights: it sets off when the hero stands on it,
   counting the use in the saved counters, and can be called over when the hero is at the other
   end. It plays a sound while moving and records its motion so riders are carried. */
void elevator_update_us(struct Moby *self) {
    ElevatorVars *v = self->pvar;
    vu0_v4 *pp;
    vu0_v4 pos, rot, t;
    s32 s;
    struct ElevatorRecord *p;

    pp = &self->position;
    pos = *pp;
    rot = self->rotation;
    switch (self->state) {
    case 0:
        v->unk_AC = 0;
        v->unk_6C |= 1;
        v->home = self->position;
        self->state = 1;
        if (v->unk_A0 == 0) {
            v->home_z = v->home.z;
            v->home2_z = v->unk_9C;
            v->at_far_end = 0;
        } else {
            v->at_far_end = 1;
            v->home_z = v->unk_9C;
            v->home2_z = v->home.z;
        }
        v->counter = 0;
        v->snd = -1;
        break;
    case 1: {
        s32 b;
        if (hero_is_on_moby(self)) {
            v->unk_AC = 1;
            if (self->uid & 1) {
                p = &moby_kill_counts_us[((s16)self->uid >> 1) + level_current_us * 1024];
                if (((p->counter >> 4) & 7) != 7) p->counter += 0x10;
            } else {
                p = &moby_kill_counts_us[((s16)self->uid >> 1) + level_current_us * 1024];
                if ((p->counter & 7) != 7) p->counter += 1;
            }
            if (v->at_far_end == 0) {
                moby_set_state(self, 3, -1);
                if (!sound_slot_active_for_moby(self, v->snd)) {
                    v->snd = moby_play_sound_us(0, 4, self);
                }
            } else {
                moby_set_state(self, 2, -1);
                if (!sound_slot_active_for_moby(self, v->snd)) {
                    v->snd = moby_play_sound_us(0, 4, self);
                }
            }
        }
        if (fabs_asm(self->position.z - heroZ_00334BD0()) > 3.0f && v->at_far_end == 0 && heroZ_00334BD0() < self->position.z && (v->unk_AC == 1 || (progress_flags_us[self->mission + level_current_us * 16] & 0x80)
                || D_L32_00236080_00334220.unk_464[(s16)self->uid] != 0 || (b = moby_kill_counts_us[((s16)self->uid >> 1) + level_current_us * 1024], (self->uid & 1) ? ((b >> 4) & 7) : (b & 7)))) {
            if (!sound_slot_active_for_moby(self, v->snd)) {
                v->snd = moby_play_sound_us(0, 4, self);
            }
            moby_set_state(self, 3, -1);
        } else if (fabs_asm(self->position.z - heroZ_00334BD0()) > 3.0f && v->at_far_end == 1 && self->position.z < heroZ_00334BD0() && (v->unk_AC == 1 || (progress_flags_us[self->mission + level_current_us * 16] & 0x80)
                || D_L32_00236080_00334220.unk_464[(s16)self->uid] != 0 || (b = moby_kill_counts_us[((s16)self->uid >> 1) + level_current_us * 1024], (self->uid & 1) ? ((b >> 4) & 7) : (b & 7)))) {
            if (!sound_slot_active_for_moby(self, v->snd)) {
                v->snd = moby_play_sound_us(0, 4, self);
            }
            moby_set_state(self, 2, -1);
        }
        break;
    }
    case 2:
        t = pos;
        t.z = v->home_z;
        if (vec_distance_us(pp, &t) > 0.04f) {
            approach_eased_us(&self->position.z, v->vel, t.z, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
            v->counter++;
        } else if (!hero_is_on_moby(self)) {
            v->at_far_end = 0;
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if ((void *)p->unk_DC == self && p->unk_D0 != 0) sound_stop_us(s);
            }
            v->snd = -1;
            moby_set_state(self, 1, -1);
            self->position = t;
            v->counter = 0;
        } else {
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if ((void *)p->unk_DC == self && p->unk_D0 != 0) sound_stop_us(s);
            }
            v->snd = -1;
        }
        break;
    case 3:
        moby_state_entered(self);
        if (v->home2_z < self->position.z) {
            struct Hero *hero = &hero_us;
            f32 hz = hero->pos.z;
            if (self->position.z - hz < 2.8f && hz < self->position.z) {
                if (point_in_cuboid_us(&hero->pos, v->cuboid_index, 0) == 0) {
                    approach_eased_us(&self->position.z, v->vel, v->home2_z, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
                    v->counter++;
                }
            } else {
                approach_eased_us(&self->position.z, v->vel, v->home2_z, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
                v->counter++;
            }
        } else if (!hero_is_on_moby(self) && self->position.z <= v->home2_z) {
            s = v->snd;
            v->at_far_end = 1;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if ((void *)p->unk_DC == self && p->unk_D0 != 0) sound_stop_us(s);
            }
            v->snd = -1;
            moby_set_state(self, 1, -1);
            v->counter = 0;
        } else {
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if ((void *)p->unk_DC == self && p->unk_D0 != 0) sound_stop_us(s);
            }
            v->snd = -1;
        }
        break;
    }
    vec_sub_ba(&t, &self->position, &pos);
    moby_record_motion_us(v->unk_30, &t, &rot, &self->rotation);
}
/* localdecomp:end func_L32_00334220 */
