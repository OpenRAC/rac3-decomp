#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/shared_gameplay_records.h"

/*
 * NTSC-U version of `rig_pulse_update` in src/levels/shared/gameplay/rig_update_lean_and_jets.c.
 * Constants changed from PAL to NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
/* localdecomp:start func_L01_003AC110 */
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Steps a fade state (0 idle, 1 fading in, 3 fading out) of a moby's effect level, then for each
 * entry of its table scales a vector by that level and a sine wobble and drives a joint layer with
 * joint_layer_drive. */
void rig_pulse_update_us(void *a0, struct RiderCarrierVars *m) {
    struct RigSettings *v = m->settings;
    s32 i;
    s32 j;
    struct RigPulseEntry *g;
    struct RigPulseEntry *e;
    u8 *o;
    f32 s;
    switch (m->pulse_state) {
    case 0:
        break;
    case 3:
        m->unk_CFC -= v->unk_40;
        if (m->unk_CFC <= 0.0f) {
            m->pulse_state = 0;
        }
        if (m->unk_CFC < 0.0f) {
            m->unk_CFC = 0.0f;
        }
        break;
    case 1:
        m->unk_CFC += v->unk_3C;
        if (1.0f <= m->unk_CFC) {
            m->pulse_state = 2;
        }
        if (1.0f < m->unk_CFC) {
            m->unk_CFC = 1.0f;
        }
        break;
    case 2:
        break;
    }
    g = v->group;
    for (i = 0; i < v->unk_34; i++) {
        if (g->unk_24 != 0) {
            e = g->unk_28;
            for (j = 0; j < g->unk_24; j++) {
                o = (u8 *)m->unk_A0 + (e->unk_04 << 7);
                s = fast_sin_us(m->unk_D00 + e->unk_20);
                vec_scale_us(o + 0x60, &e->unk_08[8], m->unk_CFC * (s * *(f32 *)&e->unk_24 + 1.0f));
                joint_layer_drive(m->owner, o, *(s32 *)e, 0.0299999993f, 0.300000012f);
                e = (struct RigPulseEntry *)((u8 *)e + 0x30);
            }
        }
        g = (struct RigPulseEntry *)((u8 *)g + 0x30);
    }
}
/* localdecomp:end func_L01_003AC110 */
