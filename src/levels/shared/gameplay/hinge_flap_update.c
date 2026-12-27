#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039AFF0 */
typedef struct {
    u8 pad0[8];
    f32 openness;
} HingeFlapVars;


extern void hinge_flap_init(void *);
extern s32 hinge_flap_trigger_occupied(void *);
extern void class_sounds_stop(s32, void *);
extern void class_sound_play(s32, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 cosine_ease(f32, f32, f32);

/* Updates a hinged part that swings open to 50 degrees while its trigger area is occupied and
   shut again when it is left, with sounds. pvars +8 is how far open it is, 0 to 1. */
void hinge_flap_update(struct Moby *moby) {
    HingeFlapVars *pvars;

    hinge_flap_init(moby);
    pvars = moby->pvar;
    switch (moby->state) {
    case 1:
        pvars->openness += 0.012f;
        if (1.0f <= pvars->openness) {
            class_sounds_stop(0, moby);
            pvars->openness = 1.0f;
            moby_set_state(moby, 2, -1);
        }
        moby->rotation.y = cosine_ease(0.0f, 0.87266463f, pvars->openness);
        if (hinge_flap_trigger_occupied(moby) == 0) {
            class_sounds_stop(0, moby);
            class_sound_play(1, 4, moby, 0x1910);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (hinge_flap_trigger_occupied(moby) == 0) {
            class_sounds_stop(0, moby);
            class_sound_play(1, 4, moby, 0x1910);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        pvars->openness -= 0.012f;
        if (pvars->openness <= 0.0f) {
            class_sounds_stop(1, moby);
            pvars->openness = 0.0f;
            moby_set_state(moby, 4, -1);
        }
        moby->rotation.y = cosine_ease(0.0f, 0.87266463f, pvars->openness);
        if (hinge_flap_trigger_occupied(moby) != 0) {
            class_sounds_stop(1, moby);
            class_sound_play(0, 4, moby, 0x1910);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 4:
        if (hinge_flap_trigger_occupied(moby) != 0) {
            class_sound_play(0, 4, moby, 0x1910);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        pvars->openness -= 0.012f;
        if (pvars->openness <= 0.0f) {
            pvars->openness = 0.0f;
            moby_set_state(moby, 6, -1);
        }
        moby->rotation.y = cosine_ease(0.0f, 0.87266463f, pvars->openness);
        break;
    case 6:
        break;
    }
}
/* localdecomp:end func_L03_0039AFF0 */
