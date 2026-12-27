#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"
#include "structs/effects_types.h"

extern void moby_remove_us(RibbonGlowDrawView *);


/* localdecomp:start func_L01_00340458 */
extern f32 materialize_glow_grow_rate_us;
extern f32 materialize_moby_scale_rate_us;
extern void moby_set_state(struct Moby *, s32, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void materialize_burst_us(struct Moby *);
extern void materialize_mobys_update(struct Moby *);
extern void draw_effect_quad(void);
extern void draw_callback2_add(void (*)(void), struct Moby *);
extern void moby_set_colour_packed(char *, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x34];
    /* 0x34 */ unsigned short unk_34;
} UpdateTimedChildEffectsList;


/*
 * Steps the moby's state machine: state 0 switches to state 1; state 1 ramps two timers up to 1.0,
 * then restores its three child mobys' fields and removes itself, drawing each frame with
 * draw_callback2_add.
 */
void UpdateTimedChildEffects_us(struct Moby *obj)
{
    struct UpdateTimedChildEffectsVars2 *sub = obj->pvar;
    char **list;
    int count;
    float one;
    switch (obj->state) {
    case 0:
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        one = 1.0f;
        if (sub->width < one) {
            approach_float_us((float *)&sub->width, one, materialize_glow_grow_rate_us * 0.0166666675f);
        } else {
            list = (char **)((s8 *)sub + 0x10);
            if (!(sub->unk_0C < one))
                goto cleanup;
            if (sub->unk_04 == 0) {
                sub->unk_04 = 1;
                materialize_burst_us(obj);
            }
            materialize_mobys_update(obj);
            approach_float_us((float *)&sub->unk_0C, one, materialize_moby_scale_rate_us * 0.0166666675f);
        }
        goto update;
    cleanup:
        count = 3;
        sub += 3;
        do {
            if (*list) {
                ((UpdateTimedChildEffectsList *)(*list))->unk_34 = ((unsigned short *)sub)[-8];
                moby_set_colour_packed(*list, *(int *)sub);
            }
            sub = (struct UpdateTimedChildEffectsVars2 *)&sub->unk_04;
            count--;
            list++;
        } while (count >= 0);
        moby_remove_us((RibbonGlowDrawView *)obj);
        break;
    update:
        draw_callback2_add(draw_effect_quad, obj);
        break;
    }
}
/* localdecomp:end func_L01_00340458 */
