#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L39_00630BE0 */
extern void hero_turn_towards_mp_us(struct MpHero *, s32, f32, f32, f32);

/* Picks three animation or camera rate constants from the view's speed (clamped, with special
 * values for an alternate view or a special kind 1 or 9 in mode 2) and passes them to
 * `hero_turn_towards_mp_us`. */
void hero_turn_mp_us(struct MpHero *v)
{
    f32 speed = v->stick_mag;
    f32 first;
    f32 second;
    f32 third;
    s32 kind;
    if (speed == 1.0f) {
        first = 0.0219999999f;
    } else {
        first = speed * 0.0199999996f;
        if (first > 0.0219999999f)
            first = 0.0219999999f;
        if (first < 0.00999999978f)
            first = 0.00999999978f;
    }
    if (v->stick_mag == 1.0f) {
        third = DEG_TO_RAD(320.0f) * NTSC_FRAME_TIME;
    } else {
        third = speed * (DEG_TO_RAD(220.0f) * NTSC_FRAME_TIME);
        if (third > (DEG_TO_RAD(320.0f) * NTSC_FRAME_TIME))
            third = DEG_TO_RAD(320.0f) * NTSC_FRAME_TIME;
        if (third < (DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME))
            third = DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME;
    }
    second = 0.270000011f;
    if (v->skid) {
        first = 0.0350000001f;
        third = DEG_TO_RAD(670.0f) * NTSC_FRAME_TIME;
    }
    kind = -1;
    if (v->unk_474 == 2)
        kind = v->item_in_hand;
    if (kind == 1 || kind == 9) {
        if (v->firing && !v->skid) {
            if (speed > 0.95f) {
                first = 0.0170000009f;
                second = 0.180000007f;
                third = DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME;
            } else {
                first = speed * 0.00899999961f;
                second = 0.150000006f;
                third = speed * DEG_TO_RAD(4.5f);
            }
        }
    }
    hero_turn_towards_mp_us(v, 0, first, second, third);
}
/* localdecomp:end func_L39_00630BE0 */
