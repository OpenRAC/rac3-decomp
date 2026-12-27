#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003EE908 */
#include "vu0.h"

/*
 * EABI gives the same registers either way; the L03 definition with that order still matches
 * (checked).
 */

typedef struct {
    s32 unk_00;
    s32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    s32 unk_10;
} IntermittentEmitterVars;

extern s32 level_current;
extern u8 story_flags[];
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(void *);
extern s32 rand_int(s32, s32);
extern s32 sphere_frustum_classify(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern u8 *particle_spawn_spin(vu0_q *, vu0_q *, f32, s32, s32, s32);

/*
 * Update of an emitter moby: in state 1 it releases drifting particles along its axis while in
 * view and plays a sound at random intervals; in state 2 it only plays a sound at random
 * intervals. Temporaries, inline args: no change. - callee prototype with the float third (pos,
 * vel, size, life, a3, color): MATCH.
 */
void intermittent_emitter_update(struct Moby *moby) {
    struct IntermittentEmitterVars *pvars = moby->pvar;

    if (level_current == 10 && (story_flags[2] == 0 || story_flags[0x7A] != 0)) {
        return;
    }
    switch (moby->state) {
    case 0:
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        vu0_v4 pos;
        vu0_v4 a;
        vu0_v4 b;
        vu0_q *p;
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
        }
        if (timer_tick(&pvars->timer)) {
            pvars->timer = (rand_int(pvars->unk_04 >> 1, pvars->unk_04 << 1) * 5 + 2) / 6;
            if (pvars->timer < 50) {
                pvars->timer = 50;
            }
            moby_set_state(moby, 2, -1);
        }
        p = (vu0_q *)&moby->position;
        *(vu0_q *)&pos = *p;
        pos.w = 0.3f;
        if (sphere_frustum_classify(&pos, 5.0f)) {
            f32 size;
            s32 life;
            vec_set_length(&a, moby->matrix, -(pvars->unk_08 * 0.020000001f));
            vec_random_direction_length(&b, 0.0f, pvars->unk_08 * 0.2f * 0.020000001f);
            vec_add_ab(&a, &b, &a);
            size = pvars->unk_0C * rand_range(0.6f, 1.3f);
            life = (rand_int(40, 80) * 5 + 2) / 6;
            particle_spawn_spin(p, (vu0_q *)&a, size, life, rand_int(-4, 4), 0x30FFFFFF);
        }
        break;
    }
    case 2:
        if (timer_tick(&pvars->timer)) {
            pvars->timer = (rand_int(pvars->unk_00 >> 1, pvars->unk_00 << 1) * 5 + 2) / 6;
            if (pvars->timer < 50) {
                pvars->timer = 50;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L09_003EE908 */
