#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* NTSC-U counterpart of the L34_003515A0.c function at the same place (src/levels/34_vidcomic_3/gameplay/vidcomic/vidcomic_bolt_spawn.c).
 * Case 2 stores f154 BEFORE w14C (then cross-jumping shares the `moby_set_state` call of the three states); the path test
 * reads self->f10 each time (no local x: retail copies it with mov.s f2,f1 because cse turns the later loads into a copy). */
#include "vu0.h"

/* localdecomp:start func_L34_00350928 */
typedef struct {
    u8 unk_00[0x64];
    f32 unk_64;
    u8 unk_68[0x140 - 0x68];
    s32 vidcomic_splines_index;
    s32 unk_144;
    u8 unk_148[4];
    s32 phase;
    u8 offset[4];
    f32 position_z;
    u8 unk_158[0x168 - 0x158];
    f32 rate;
    f32 target;
    f32 unk_170;
    f32 unk_174;
    u8 unk_178[4];
    s32 unk_17C;
    s32 unk_180;
    s32 timer2;
    s32 timer;
    s32 sound;
} S_00350928;
typedef struct {
    u8 unk_00[0x10];
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    u8 unk_1C[4];
    u8 state;
    u8 unk_21[0x22];
    u8 unk_43;
    u8 unk_44[0x1C];
    u8 unk_60;
    u8 unk_61[7];
    S_00350928 *unk_68;
    u8 unk_6C[0x8C];
    f32 angle_x;
} O_00350928;
typedef struct {
    /* 0x00 */ u8 b[0x80];
} VidcomicGunshipSplinePoint;
typedef struct {
    s32 count;
    u8 unk_04[0xC];
    struct { f32 x, y, z, w; } pts[1];
} Path;
extern struct Hero hero_us;
extern VidcomicGunshipSplinePoint sound_slots_base_us[];
extern Path *vidcomic_splines_l34_us[];
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vidcomic_gunship_upkeep_us(void *);
extern void vidcomic_gunship_strafe_init_us(void *);
extern void vidcomic_gunship_spin_joints_us(void *);
extern void vidcomic_gunship_strafe_us(void *);
extern void vidcomic_bolt_spawn_us(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void angle_approach(f32 *, f32 *, s32, f32, f32, f32, f32);
extern void approach_eased_us(f32 *, f32 *, f32, f32, f32, f32);
extern s32 timer_tick_us(s32 *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 rand_int_us(s32, s32);

/* Steps a path-following moby: keeps its sound playing, then switches on its state to set angles
 * and speeds, follow its path points, use moby_anim_blend and moby_set_state. */
void vidcomic_gunship_update_us(struct Moby *self) {
    S_00350928 *s = self->pvar;
    s32 id;
    VidcomicGunshipSplinePoint *e;
    Path *P;
    f32 x;

    id = s->sound;
    if (id == -1 || (e = &sound_slots_base_us[id], *(O_00350928 **)&e->b[0xDC] != self) || e->b[0xD0] == 0) {
        s->sound = moby_play_sound_us(0, 4, self);
    }
    vidcomic_gunship_upkeep_us(self);
    switch (self->state) {
    case 0:
        vidcomic_gunship_strafe_init_us(self);
        moby_set_state(self, 3, -1);
        break;
    case 1:
        s->unk_64 = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        angle_approach(&self->rotation.z, &s->rate, 0, -DEG_TO_RAD(90.0f), (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
        approach_eased_us(&self->position.z, &s->unk_170, s->target, 0.004166667f, 0.0019444445f, 0.116666675f);
        vidcomic_gunship_spin_joints_us(self);
        if (fabs_asm(self->position.z - s->target) < 2.5f) {
            moby_set_state(self, 2, -1);
        }
        break;
    case 2:
        s->unk_64 = DEG_TO_RAD(45.0f);
        angle_approach(&self->rotation.z, &s->rate, 0, -DEG_TO_RAD(90.0f), (DEG_TO_RAD(1000.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME);
        approach_eased_us(&self->position.z, &s->unk_170, s->target, 0.004166667f, 0.0019444445f, 0.083333336f);
        approach_eased_us(&self->position.y, &s->unk_174, hero_us.pos.y, 0.0019444445f, 0.0013888889f, 0.083333336f);
        vidcomic_gunship_spin_joints_us(self);
        if (fabs_asm(self->position.y - hero_us.pos.y) < 1.5f) {
            s->position_z = self->position.z;
            s->phase = 0;
            moby_set_state(self, 3, -1);
        }
        break;
    case 3:
        approach_eased_us(&self->position.y, &s->unk_174, hero_us.pos.y, 0.0019444445f, 0.0013888889f, 0.083333336f);
        if (s->unk_17C == 0) {
            if (timer_tick_us(&s->timer) != 0) {
                if (angle_between_us(self->rotation.z, fast_atan2_us(hero_us.pos.x - self->position.x, hero_us.pos.y - self->position.y)) < DEG_TO_RAD(90.0f)) {
                    if (fabs_asm(hero_us.pos.x - self->position.x) < 3.0f) {
                        s->unk_17C = 1;
                        s->unk_180 = 3;
                    }
                }
            }
        }
        if (s->unk_17C != 0) {
            if (self->cur_seq == 0) {
                moby_anim_blend_us(self, 1, 0, 3);
            } else if ((self->anim_flags & 2) != 0 && self->cur_seq != 2) {
                moby_anim_blend_us(self, 2, 0, 3);
            }
            if (timer_tick_us(&s->timer2) != 0) {
                vidcomic_bolt_spawn_us(self, 1);
                s->timer2 = rand_int_us(7, 15);
                s->unk_180 = s->unk_180 - 1;
                if (s->unk_180 <= 0) {
                    s->unk_17C = 0;
                    s->timer = 0x78;
                }
            }
        } else {
            if (self->cur_seq == 2) {
                moby_anim_blend_us(self, 3, 0, 3);
            } else if ((self->anim_flags & 2) != 0) {
                if (self->cur_seq != 0) {
                    moby_anim_blend_us(self, 0, 0, 3);
                }
            }
        }
        if (s->vidcomic_splines_index != -1) {
            P = vidcomic_splines_l34_us[s->vidcomic_splines_index];
            if (self->position.x < P->pts[0].x && self->position.x < P->pts[P->count - 1].x) {
                s->unk_144 = 1;
            } else if (P->pts[0].x < self->position.x && P->pts[P->count - 1].x < self->position.x) {
                s->unk_144 = -1;
            }
            vidcomic_gunship_strafe_us(self);
        }
        break;
    }
}
/* localdecomp:end func_L34_00350928 */
