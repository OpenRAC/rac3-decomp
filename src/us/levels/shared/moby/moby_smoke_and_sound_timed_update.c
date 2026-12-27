#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/shared_moby_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L03_003CDD50 */
extern void sound_stop_us(s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 rand_below_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern u8 sound_slots_base_us[];

/* Steps a smoke-emitting moby: counts a timer to 300 frames then stops its sound and sets state 1;
 * otherwise keeps a looping sound and spawns a smoke puff with random life each frame. */
void moby_smoke_and_sound_timed_update_us(struct Moby *a0) {
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 off;
    struct MobySmokeAndSoundTimedVars *pv = a0->pvar;
    s32 r;
    struct SoundSlot *e;
    if (a0->state != 0) {
        return;
    }
    (a0->state_time)++;
    if (a0->state_time >= 0x12D) {
        if (pv->sound != -1) {
            e = sound_slots_base_us + (pv->sound << 7);
            if (e->owner == a0 && e->state != 0) {
                sound_stop_us(pv->sound);
            }
        }
        pv->sound = -1;
        moby_set_state(a0, 1, -1);
        return;
    }
    if (pv->sound == -1 || (e = sound_slots_base_us + (pv->sound << 7), e->owner != a0) || e->state == 0) {
        pv->sound = moby_play_sound_us(0, 4, a0);
    }
    r = rand_below_us(30);
    pos = a0->position;
    vec_set_length_us(&off, a0->matrix, -0.3f);
    vec_add_ab(&pos, &pos, &off);
    pos.z += 0.9f;
    qzero(&vel);
    vec_set_length_us(&vel, a0->matrix, -0.025000002f);
    vec_jitter_us(&vel, 0.011666667f);
    vel.z += 0.033333335f;
    particle_spawn_smoke_puff(&pos, &vel, 0x80808080, 0x202020, 0x32, r + 0x1E, r + 0x5A, 1);
}
/* localdecomp:end func_L03_003CDD50 */
