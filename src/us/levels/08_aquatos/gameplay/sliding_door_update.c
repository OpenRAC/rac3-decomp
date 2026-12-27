#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L08_003C5360 */
#include "vu0.h"

extern u8 sound_slots_base_us[];
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sprite_jet_emit_us(void *, void *, void *);
extern s32 timer_tick_us(void *);
extern void sound_stop_us(s32);

/* Updates a timed emitter: in state 1 it throws spinning sprites along the reverse of its +0xD0
   axis until its timer of 90 to 170 sixtieths of a second runs out. */
void sprite_jet_timed_update_us(struct Moby *m) {
    struct SpriteJetTimedVars *v = m->pvar;
    vu0_v4 a;
    s32 idx;
    struct SoundSlot *e;

    switch (m->state) {
    case 0:
        v->unk_14 = m->scale / m->pclass->scale;
        vec_scale_us(v, &m->matrix[1], -1.0f);
        v->timer = rand_int_us(0x5A, 0xAA);
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        s32 i = v->sound;
        if (i == -1 || (e = sound_slots_base_us + (i << 7), e->owner != m) || e->state == 0) {
            v->sound = moby_play_sound_us(0, 4, m);
        }
        vec_scale_us(&a, &m->matrix[1], v->unk_14 * -0.75199997f);
        vec_add_ba(&a, &m->position, &a);
        sprite_jet_emit_us(m, &a, v);
        if (timer_tick_us(&v->timer) != 0) {
            moby_set_state(m, 2, -1);
        }
    }
    case 2:
        idx = v->sound;
        if (idx != -1) {
            e = sound_slots_base_us + (idx << 7);
            if (e->owner == m && e->state != 0) {
                sound_stop_us(idx);
            }
        }
        v->sound = -1;
        break;
    }
    m->hit = 0xFF;
}
/* localdecomp:end func_L08_003C5360 */
