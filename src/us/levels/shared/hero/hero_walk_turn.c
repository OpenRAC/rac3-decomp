#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"


extern struct Hero hero_us;
extern s32 hero_item_in_slot();
extern void hero_turn_towards(f32 gain, f32 damping, f32 cap, s32 a);
/* localdecomp:start func_L01_004EB0E8 */
extern void hero_turn_towards(f32 x, f32 y, f32 z, s32 a);

/*
 * Picks three turn-rate values from the hero's speed (with other values when the alternate or
 * special flags are set or for certain items) and passes them to hero_turn_towards.
 */
void hero_walk_turn_us(void)
{
    float speed = hero_us.stick_mag;
    float first;
    float second;
    float third;
    if (speed == 1.0f) {
        first = 0.0219999999f;
    } else {
        first = speed * 0.0199999996f;
        if (first > 0.0219999999f)
            first = 0.0219999999f;
        if (first < 0.00999999978f)
            first = 0.00999999978f;
    }
    if (hero_us.stick_mag == 1.0f) {
        third = 0.093084231f;
    } else {
        third = speed * 0.063995406f;
        if (third > 0.093084231f)
            third = 0.093084231f;
        if (third < 0.031997703f)
            third = 0.031997703f;
    }
    second = 0.270000011f;
    if (hero_us.skid) {
        first = 0.0350000001f;
        third = 0.194895104f;
    }
    switch (hero_item_in_slot(0)) {
    case 16:
    case 17:
    case 39:
    case 47:
        if (hero_us.firing && !hero_us.skid) {
            if (speed > 0.95f) {
                first = 0.0170000009f;
                second = 0.180000007f;
                third = 0.14544411f;
            } else {
                first = speed * 0.00899999961f;
                second = 0.150000006f;
                third = speed * 0.0785398185f;
            }
        }
        break;
    default:
        break;
    }
    hero_turn_towards(first, second, third, 0);
}
/* localdecomp:end func_L01_004EB0E8 */
