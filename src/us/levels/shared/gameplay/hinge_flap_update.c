#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0039AFF0 (src/levels/shared/L03_0039AFF0.c): 0.012 -> 0.01 */
/* localdecomp:start func_L03_003998F0 */
typedef struct {
    u8 pad0[8];
    f32 x8;
} HingeFlapVars;

typedef struct {
    u8 pad0[0x20];
    u8 b20;
    u8 pad21[0x68 - 0x21];
    HingeFlapVars *x68;
    u8 pad6C[0xF4 - 0x6C];
    f32 xF4;
} HingeFlapMoby;

extern void hinge_flap_init(void *);
extern s32 hinge_flap_trigger_occupied(void *);
extern void class_sounds_stop(s32, void *);
extern void class_sound_play(s32, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_003BE6A8(f32, f32, f32);

void hinge_flap_update_us(HingeFlapMoby *o) {
    HingeFlapVars *m;

    hinge_flap_init(o);
    m = o->x68;
    switch (o->b20) {
    case 1:
        m->x8 += 0.00999999978f;
        if (1.0f <= m->x8) {
            class_sounds_stop(0, o);
            m->x8 = 1.0f;
            moby_set_state(o, 2, -1);
        }
        o->xF4 = func_003BE6A8(0.0f, 0.87266463f, m->x8);
        if (hinge_flap_trigger_occupied(o) == 0) {
            class_sounds_stop(0, o);
            class_sound_play(1, 4, o, 0x1910);
            moby_set_state(o, 3, -1);
        }
        break;
    case 2:
        if (hinge_flap_trigger_occupied(o) == 0) {
            class_sounds_stop(0, o);
            class_sound_play(1, 4, o, 0x1910);
            moby_set_state(o, 3, -1);
        }
        break;
    case 3:
        m->x8 -= 0.00999999978f;
        if (m->x8 <= 0.0f) {
            class_sounds_stop(1, o);
            m->x8 = 0.0f;
            moby_set_state(o, 4, -1);
        }
        o->xF4 = func_003BE6A8(0.0f, 0.87266463f, m->x8);
        if (hinge_flap_trigger_occupied(o) != 0) {
            class_sounds_stop(1, o);
            class_sound_play(0, 4, o, 0x1910);
            moby_set_state(o, 1, -1);
        }
        break;
    case 4:
        if (hinge_flap_trigger_occupied(o) != 0) {
            class_sound_play(0, 4, o, 0x1910);
            moby_set_state(o, 1, -1);
        }
        break;
    case 5:
        m->x8 -= 0.00999999978f;
        if (m->x8 <= 0.0f) {
            m->x8 = 0.0f;
            moby_set_state(o, 6, -1);
        }
        o->xF4 = func_003BE6A8(0.0f, 0.87266463f, m->x8);
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L03_003998F0 */
