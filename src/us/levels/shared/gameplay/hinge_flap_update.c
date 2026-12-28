#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* NTSC-U version of `hinge_flap_update`. Constants changed from PAL to NTSC-U: 0.012 -> 0.01. */
/* localdecomp:start func_L03_003998F0 */
typedef struct {
    u8 pad0[8];
    f32 openness;
} HingeFlapVars;


extern void hinge_flap_init(void *);
extern s32 hinge_flap_trigger_occupied(void *);
extern void class_sounds_stop(s32, void *);
extern void class_sound_play(s32, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease_us(f32, f32, f32);

/* Updates a hinged part that swings open to 50 degrees while its trigger area is occupied and
   shut again when it is left, with sounds. pvars +8 is how far open it is, 0 to 1. */
void hinge_flap_update_us(struct Moby *o) {
    HingeFlapVars *m;

    hinge_flap_init(o);
    m = o->pvar;
    switch (o->state) {
    case 1:
        m->openness += 0.00999999978f;
        if (1.0f <= m->openness) {
            class_sounds_stop(0, o);
            m->openness = 1.0f;
            moby_set_state(o, 2, -1);
        }
        o->rotation.y = cosine_ease_us(0.0f, DEG_TO_RAD(50.0f), m->openness);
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
        m->openness -= 0.00999999978f;
        if (m->openness <= 0.0f) {
            class_sounds_stop(1, o);
            m->openness = 0.0f;
            moby_set_state(o, 4, -1);
        }
        o->rotation.y = cosine_ease_us(0.0f, DEG_TO_RAD(50.0f), m->openness);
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
        m->openness -= 0.00999999978f;
        if (m->openness <= 0.0f) {
            m->openness = 0.0f;
            moby_set_state(o, 6, -1);
        }
        o->rotation.y = cosine_ease_us(0.0f, DEG_TO_RAD(50.0f), m->openness);
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L03_003998F0 */
