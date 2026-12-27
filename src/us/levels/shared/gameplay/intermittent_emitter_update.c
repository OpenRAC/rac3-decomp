#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003ECB60 */
#include "vu0.h"


extern s32 level_current_us;
extern u8 story_flags_us[];
extern void mat3_from_euler_vu0_us(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 timer_tick_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 sphere_frustum_classify_us(void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_spin(vu0_q *, vu0_q *, f32, s32, s32, s32);

/* Update of an emitter moby: in state 1 it releases drifting particles along its axis while in
   view and plays a sound at random intervals; in state 2 it only plays a sound at random
   intervals. */
void intermittent_emitter_update_us(struct Moby *self) {
    struct IntermittentEmitterVars *v = self->pvar;

    if (level_current_us == 10 && (story_flags_us[2] == 0 || story_flags_us[0x7A] != 0)) {
        return;
    }
    switch (self->state) {
    case 0:
        mat3_from_euler_vu0_us(self->matrix, &self->rotation);
        moby_set_state(self, 1, -1);
        break;
    case 1: {
        vu0_v4 pos;
        vu0_v4 a;
        vu0_v4 b;
        vu0_q *p;
        if (moby_state_entered(self)) {
            moby_play_sound_us(0, 0, self);
        }
        if (timer_tick_us(&v->timer)) {
            v->timer = rand_int_us(v->unk_04 >> 1, v->unk_04 << 1);
            if (v->timer < 60) {
                v->timer = 60;
            }
            moby_set_state(self, 2, -1);
        }
        p = (vu0_q *)&self->position;
        *(vu0_q *)&pos = *p;
        pos.w = 0.3f;
        if (sphere_frustum_classify_us(&pos, 5.0f)) {
            f32 size;
            s32 life;
            vec_set_length_us(&a, self->matrix, -(v->unk_08 * 0.016666668f));
            vec_random_direction_length(&b, 0.0f, v->unk_08 * 0.2f * 0.016666668f);
            vec_add_ab(&a, &b, &a);
            size = v->unk_0C * rand_range_us(0.6f, 1.3f);
            life = rand_int_us(40, 80);
            particle_spawn_spin(p, (vu0_q *)&a, size, life, rand_int_us(-4, 4), 0x30FFFFFF);
        }
        break;
    }
    case 2:
        if (timer_tick_us(&v->timer)) {
            v->timer = rand_int_us(v->unk_00 >> 1, v->unk_00 << 1);
            if (v->timer < 60) {
                v->timer = 60;
            }
            moby_set_state(self, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L09_003ECB60 */
