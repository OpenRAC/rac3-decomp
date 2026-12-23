#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003EE908 */
#include "vu0.h"

/* `intermittent_emitter_update` log:
   - first draft (switch on state, vec_add_ab, 0.02f): 3 diff; 0.020000001f fixes the constant.
   - needs -mvu0-use-vf0-vf2 --as ps2as (vec_add_ab helper; without ps2as the global goes through $gp).
   - left: move $a3 / mov.s $f12 swapped. Temporaries, inline args: no change.
   - callee prototype with the float third (pos, vel, size, life, a3, color): MATCH. EABI gives the
     same registers either way; the L03 definition with that order still matches (checked).
*/

typedef int u128_003EE908 __attribute__((mode(TI)));
typedef struct {
    s32 i0;
    s32 i4;
    f32 f8;
    f32 fC;
    s32 i10;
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
extern u8 *particle_spawn_spin(u128_003EE908 *, u128_003EE908 *, f32, s32, s32, s32);

/* Update of an emitter moby: in state 1 it releases drifting particles along its axis while in
   view and plays a sound at random intervals; in state 2 it only plays a sound at random
   intervals. */
void intermittent_emitter_update(u8 *moby) {
    IntermittentEmitterVars *pvars = *(IntermittentEmitterVars **)(moby + 0x68);

    if (level_current == 10 && (story_flags[2] == 0 || story_flags[0x7A] != 0)) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        vu0_v4 pos;
        vu0_v4 a;
        vu0_v4 b;
        u128_003EE908 *p;
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
        }
        if (timer_tick(&pvars->i10)) {
            pvars->i10 = (rand_int(pvars->i4 >> 1, pvars->i4 << 1) * 5 + 2) / 6;
            if (pvars->i10 < 50) {
                pvars->i10 = 50;
            }
            moby_set_state(moby, 2, -1);
        }
        p = (u128_003EE908 *)(moby + 0x10);
        *(u128_003EE908 *)&pos = *p;
        pos.w = 0.3f;
        if (sphere_frustum_classify(&pos, 5.0f)) {
            f32 size;
            s32 life;
            vec_set_length(&a, moby + 0xC0, -(pvars->f8 * 0.020000001f));
            vec_random_direction_length(&b, 0.0f, pvars->f8 * 0.2f * 0.020000001f);
            vec_add_ab(&a, &b, &a);
            size = pvars->fC * rand_range(0.6f, 1.3f);
            life = (rand_int(40, 80) * 5 + 2) / 6;
            particle_spawn_spin(p, (u128_003EE908 *)&a, size, life, rand_int(-4, 4), 0x30FFFFFF);
        }
        break;
    }
    case 2:
        if (timer_tick(&pvars->i10)) {
            pvars->i10 = (rand_int(pvars->i0 >> 1, pvars->i0 << 1) * 5 + 2) / 6;
            if (pvars->i10 < 50) {
                pvars->i10 = 50;
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L09_003EE908 */
