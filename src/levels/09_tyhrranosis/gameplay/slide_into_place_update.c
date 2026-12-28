#include "common.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"

/* localdecomp:start func_L09_003CD268 */
#include "vu0.h"

typedef struct {
    s16 other_side;
    s16 stay_put;
    s32 timer;
    f32 rate;
    s32 watched_index;
    vu0_v4 to;
    vu0_v4 from;
} SlideIntoPlaceVars;

extern u8 *moby_array;
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_is_triggered(void *);
extern void moby_set_triggered(struct Moby *, s32);
extern s32 moby_state_entered(void *);
extern s32 timer_tick(void *);
extern void vec_lerp_cosine_eased(void *, void *, void *, f32);

/* Update of a moby that starts 20 units to one side of its placed position and, once the moby it
   watches is triggered, eases back into place over 180 ticks. */
void slide_into_place_update(struct Moby *moby) {
    struct SlideIntoPlaceVars *pvars;
    vu0_v4 offset;
    f32 angle;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        if (pvars->stay_put != 0) {
            moby_set_state(moby, 3, -1);
            break;
        }
        pvars->from = moby->position;
        angle = angle_add(moby->rotation.z, pvars->other_side != 0 ? DEG_TO_RAD(270.0f) : DEG_TO_RAD(90.0f));
        offset.x = fast_cos(angle) * 20.0f;
        offset.y = fast_sin(angle) * 20.0f;
        offset.z = 0.0f;
        vec_add_ab(&moby->position, &moby->position, &offset);
        pvars->position = moby->position;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->watched_index != -1 && moby_is_triggered(moby_array + (pvars->watched_index << 8)) != 0) {
            moby_set_triggered(moby, 1);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 0xB4;
            pvars->rate = 0.0055555557f;
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            vec_lerp_cosine_eased(&moby->position, &pvars->from, &pvars->position, (f32)pvars->timer * pvars->rate);
        }
        break;
    }
}
/* localdecomp:end func_L09_003CD268 */
