#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_movie.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern void moby_set_state(struct Moby *, s32, s32);
#include "vu0.h"
#include "structs/movie_types.h"
extern s32 level_current_us;
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
extern s32 galactic_ranger_init_us(struct Moby *, struct Moby *);

/* localdecomp:start func_L01_003C8E40 */
extern f32 challenge_health_scale_alt_us;
extern u8 annihilation_alt_scale_flag_us[];
extern f32 challenge_health_scales_us[];
extern s32 challenge_mode_active(void);
extern void fill_words_us(void *, s32, s32);
extern void moby_follow_parent(void *, void *);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);

/* Sets up a Galactic Ranger from its spawner: collision, tuning values, health (from the
   spawner's +0x7A, scaled in challenge mode, or 30), home position and angles, and the torso moby
   (class 0x19C1) if it has none, then sets state 2. Returns 0 without doing anything when the
   moby's state is already 2 or more. */
s32 galactic_ranger_init_us(struct Moby *self, struct Moby *other) {
    struct GalacticRangerOrderVars *s0;
    GalacticRangerClassData *o;
    GalacticRangerSpawnerVars *t4;
    s32 a1;
    s32 a;
    f32 f20;
    u16 fl;
    s32 v;
    f32 k15;
    f32 k02;


    if (self->state >= 2 || self == 0) {
        return 0;
    }
    t4 = other->pvar;
    fl = self->mode_flags & 0xFFBC;
    o = (GalacticRangerClassData *)self->pclass;
    self->mode_flags = fl;
    s0 = self->pvar;
    self->mode_flags = fl | (o->unk_44 & 0x1000);
    self->collision = o->collision;
    s0->unk_108 = 0;
    s0->unk_118 = 0xFF;
    s0->unk_E1 = 8;
    s0->unk_E2 = 8;
    s0->unk_100 = 0.5f;
    s0->unk_147 = 1;
    s0->unk_148 = 0;
    s0->unk_149 = 0;
    s0->unk_14A = 0;
    s0->unk_E0 = 0x1B;
    s0->unk_F4 = 0.0069444445f;
    k15 = 0.15f;
    k02 = 0.0166666675f;
    s0->unk_E6 = 8;
    s0->unk_104 = 0.5f;
    s0->unk_10C = k15;
    s0->unk_F8 = 0.00972222257f;
    s0->unk_F0 = k02;
    s0->unk_FC = 0.000555555569f;
    s0->unk_14B = 0xFF;
    s0->unk_142 = 6;
    s0->unk_143 = 0x10;
    s0->unk_119 = 1;
    s0->unk_190 = 0.4f;
    s0->unk_194 = 0.3f;
    s0->unk_198 = 2.2f;
    s0->unk_19C = 2.0f;
    s0->unk_1A0 = 1.5707964f;
    s0->unk_1C0 = 3.1415927f;
    s0->unk_1BC = 0.00272222236f;
    s0->unk_1C4 = 2.0f;
    if (level_current_us == 4) {
        a = (s16)self->uid;
        if (a == 0x20 || (u16)(self->uid - 0x22B) < 7 || a == 0x4ED) {
            s0->unk_190 = 0.78f;
        }
    }
    s0->damage.unk_08 = 1;
    s0->damage.aim_height = 0.5f;
    s0->damage.unk_09 = 0;
    s0->damage.unk_0F = 0;
    a1 = t4->spawn_health;
    if (a1 != -1) {
        f20 = (f32)a1;
        if (challenge_mode_active() != 0) {
            v = (s32)(f20 * ((level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]));
        } else {
            v = (s32)f20;
        }
        s0->damage.max_health = v;
    } else if (s0->damage.max_health == 0 || s0->damage.health <= 0.0f) {
        if (challenge_mode_active() != 0) {
            s0->damage.max_health = (s32)(((level_current_us == 7 && annihilation_alt_scale_flag_us[0] != 0) ? challenge_health_scale_alt_us : challenge_health_scales_us[level_current_us]) * 30.0f);
        } else {
            s0->damage.max_health = 0x1E;
        }
    }
    s0->damage.unk_28 = 0x14;
    s0->damage.unk_2A = 0xE;
    s0->damage.health = (f32)s0->damage.max_health;
    s0->home_pos = self->position;
    s0->home_rot = self->rotation;
    fill_words_us(&s0->layer, 0, 0x80);
    if (s0->torso == 0) {
        struct Moby *p = moby_spawn_us(0x19C1, 0x80);
        *(s32 *)&s0->torso = (s32)p;
        moby_follow_parent(p, self);
    }
    ((void (*)(u8 *, s32, s32))moby_set_state)(self, 2, -1);
    moby_update_bounds_us(self);
    return 1;
}
/* localdecomp:end func_L01_003C8E40 */
