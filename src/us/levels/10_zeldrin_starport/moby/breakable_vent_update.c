#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"

/* localdecomp:start func_L10_00358E38 */
__asm__(".extern D_L10_001DD794, 4");
extern s32 vent_jet_frames_us;
extern u8 sound_slots_base_us[];
extern u8 D_L10_001D66B0_00358E38[8];
extern void moby_emit_jet_us(struct Moby *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void sound_stop_us(s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_us(void *);

/* Steps a breakable moby's state machine: waits for a hit, then breaks with a sound,
 * `crate_debris_spawn_us` (probably crate_debris_spawn) and `bolts_drop_level` (probably
 * bolts_drop_level), plays a looping sound while active and removes the moby at the end. */
void breakable_vent_update_us(struct Moby *m) {
    struct BreakableVentVars *v = m->pvar;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    vu0_q z;
    f32 s;
    s32 h;
    struct SoundSlot *q;

    switch (m->state) {
    case 0: {
        s32 t = vent_jet_frames_us;
        v->playing_slot = -1;
        v->frames_left = t;
        moby_set_state(m, 1, -1);
        break;
    }
    case 1:
        if (damage_queue_get(m, -1, 0) != 0) {
            moby_play_sound_us(0, 0, m);
            crate_debris_spawn_us(m, 0x7FF, D_L10_001D66B0_00358E38, 2.0f, 0xFF, 0xB4, 0, 3.5f, 2.0f, 0, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3);
            m->in_view = 0;
            m->collision = 0;
            m->mode_flags |= 1;
            bolts_drop_level(m, 1, 0.0f);
            moby_set_state(m, 2, -1);
        }
        break;
    case 2:
        {
            s32 k = v->playing_slot;
            if (k == -1 || (q = (struct SoundSlot *)(sound_slots_base_us + (k << 7)))->owner != m || q->state == 0) {
                v->playing_slot = moby_play_sound_us(1, 4, m);
            }
        }
        z = 0;
        *(vu0_q *)&a = z;
        *(vu0_q *)&b = z;
        *(vu0_q *)&c = z;
        *(vu0_q *)&d = z;
        a.z = -1.0f;
        b.z = 1.0f;
        c.z = 3.0f;
        d.z = -4.15f;
        s = m->scale / m->pclass->scale;
        vec_scale_us(&e, &c, s);
        vec_add_ab(&c, &e, &m->position);
        vec_scale_us(&e, &d, s);
        vec_add_ab(&d, &e, &m->position);
        moby_emit_jet_us(m, &c, &a, s);
        moby_emit_jet_us(m, &d, &b, s);
        if (timer_tick_us(v) != 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    case 3:
        h = v->playing_slot;
        if (h != -1) {
            q = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
            if (q->owner == m && q->state != 0) {
                sound_stop_us(h);
            }
        }
        v->playing_slot = -1;
        moby_remove_us(m);
        return;
    }
    m->hit = 0xFF;
}
/* localdecomp:end func_L10_00358E38 */
