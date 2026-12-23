#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L32_00334BD0 (src/levels/shared/L32_00334BD0.c) */
/* localdecomp:start func_L32_00334220 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x3C];
    s32 f6C;
    vu0_v4 home;
    u8 pad80[0x10];
    s32 f90;
    s32 f94;
    s32 snd;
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
extern s32 level_current_us;
extern u8 moby_kill_counts_us[];
extern u8 progress_flags_us[];
extern u8 sound_slots_base_us[];
extern u8 hero_us[];
typedef struct { u8 pad0[0x464]; u8 f464[1]; } T_00334BD0;
extern T_00334BD0 D_L32_00236080_00334220;
extern s32 hero_is_on_moby(void *);
extern void moby_set_state(void *, s32, s32);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern f32 func_003887C8(void *, void *);
extern void func_003BEC60(f32 *, void *, f32, f32, f32, f32);
extern void func_0039FB08(s32);
extern s32 moby_state_entered(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern void func_003BF838(void *, void *, void *, void *);

static __inline__ f32 heroZ_00334BD0(void) {
    u8 *hero = hero_us;
    return *(f32 *)(hero + 0x88);
}

void elevator_update(ElevatorMoby *self) {
    ElevatorVars *v = self->v;
    vu0_v4 *pp;
    vu0_v4 pos, rot, t;
    s32 s;
    u8 *p;

    pp = &self->pos;
    pos = *pp;
    rot = self->rot;
    switch (self->state) {
    case 0:
        v->fAC = 0;
        v->f6C |= 1;
        v->home = self->pos;
        self->state = 1;
        if (v->fA0 == 0) {
            v->fA4 = v->home.z;
            v->fA8 = v->f9C;
            v->f90 = 0;
        } else {
            v->f90 = 1;
            v->fA4 = v->f9C;
            v->fA8 = v->home.z;
        }
        v->f94 = 0;
        v->snd = -1;
        break;
    case 1: {
        s32 b;
        if (hero_is_on_moby(self)) {
            v->fAC = 1;
            if (self->fB2 & 1) {
                p = &moby_kill_counts_us[((s16)self->fB2 >> 1) + level_current_us * 1024];
                if (((*p >> 4) & 7) != 7) *p += 0x10;
            } else {
                p = &moby_kill_counts_us[((s16)self->fB2 >> 1) + level_current_us * 1024];
                if ((*p & 7) != 7) *p += 1;
            }
            if (v->f90 == 0) {
                moby_set_state(self, 3, -1);
                if (!sound_slot_active_for_moby(self, v->snd)) {
                    v->snd = func_0039FE80(0, 4, self);
                }
            } else {
                moby_set_state(self, 2, -1);
                if (!sound_slot_active_for_moby(self, v->snd)) {
                    v->snd = func_0039FE80(0, 4, self);
                }
            }
        }
        if (fabs_asm(self->pos.z - heroZ_00334BD0()) > 3.0f && v->f90 == 0 && heroZ_00334BD0() < self->pos.z && (v->fAC == 1 || (progress_flags_us[self->fB0 + level_current_us * 16] & 0x80)
                || D_L32_00236080_00334220.f464[(s16)self->fB2] != 0 || (b = moby_kill_counts_us[((s16)self->fB2 >> 1) + level_current_us * 1024], (self->fB2 & 1) ? ((b >> 4) & 7) : (b & 7)))) {
            if (!sound_slot_active_for_moby(self, v->snd)) {
                v->snd = func_0039FE80(0, 4, self);
            }
            moby_set_state(self, 3, -1);
        } else if (fabs_asm(self->pos.z - heroZ_00334BD0()) > 3.0f && v->f90 == 1 && self->pos.z < heroZ_00334BD0() && (v->fAC == 1 || (progress_flags_us[self->fB0 + level_current_us * 16] & 0x80)
                || D_L32_00236080_00334220.f464[(s16)self->fB2] != 0 || (b = moby_kill_counts_us[((s16)self->fB2 >> 1) + level_current_us * 1024], (self->fB2 & 1) ? ((b >> 4) & 7) : (b & 7)))) {
            if (!sound_slot_active_for_moby(self, v->snd)) {
                v->snd = func_0039FE80(0, 4, self);
            }
            moby_set_state(self, 2, -1);
        }
        break;
    }
    case 2:
        t = pos;
        t.z = v->fA4;
        if (func_003887C8(pp, &t) > 0.04f) {
            func_003BEC60(&self->pos.z, v->bB0, t.z, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
            v->f94++;
        } else if (!hero_is_on_moby(self)) {
            v->f90 = 0;
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if (*(void **)(p + 0xDC) == self && p[0xD0] != 0) func_0039FB08(s);
            }
            v->snd = -1;
            moby_set_state(self, 1, -1);
            self->pos = t;
            v->f94 = 0;
        } else {
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if (*(void **)(p + 0xDC) == self && p[0xD0] != 0) func_0039FB08(s);
            }
            v->snd = -1;
        }
        break;
    case 3:
        moby_state_entered(self);
        if (v->fA8 < self->pos.z) {
            u8 *hero = hero_us;
            f32 hz = *(f32 *)(hero + 0x88);
            if (self->pos.z - hz < 2.8f && hz < self->pos.z) {
                if (func_0037E0F0(hero + 0x80, v->fB4, 0) == 0) {
                    func_003BEC60(&self->pos.z, v->bB0, v->fA8, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
                    v->f94++;
                }
            } else {
                func_003BEC60(&self->pos.z, v->bB0, v->fA8, 0.0019444444915279746f, 0.0016666667070239782f, 0.10000000894069672f);
                v->f94++;
            }
        } else if (!hero_is_on_moby(self) && self->pos.z <= v->fA8) {
            s = v->snd;
            v->f90 = 1;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if (*(void **)(p + 0xDC) == self && p[0xD0] != 0) func_0039FB08(s);
            }
            v->snd = -1;
            moby_set_state(self, 1, -1);
            v->f94 = 0;
        } else {
            s = v->snd;
            if (s != -1) {
                p = sound_slots_base_us + (s << 7);
                if (*(void **)(p + 0xDC) == self && p[0xD0] != 0) func_0039FB08(s);
            }
            v->snd = -1;
        }
        break;
    }
    vec_sub_ba(&t, &self->pos, &pos);
    func_003BF838(v->b30, &t, &rot, &self->rot);
}
/* localdecomp:end func_L32_00334220 */
