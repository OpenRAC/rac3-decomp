#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0050E9D0 */
extern struct Hero hero_us;
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 color;
} HeroPointInFront2Object;


/*
 * Advances a hero-state angle, derives a 0..1 factor from its sine, blends two grey colours with
 * colour_lerp, and writes the result to the object's colour and to the linked object's.
 */
void hero_model_color_pulse_us(HeroPointInFront2Object *object) {
    struct Hero *state = &hero_us;
    f32 value;
    f32 factor;
    s32 color;
    struct Moby *linked;

    value = angle_add_us(state->unk_2810, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
    state->unk_2810 = value;
    factor = fast_sin_us(value) * 0.5f + 0.5f;
    color = colour_lerp_us(0x808C8C8C, 0x80464646, factor);
    object->color = color;
    linked = state->item_slots[2].moby;
    if (linked != 0) {
        linked->glow_color = color;
    }
}
/* localdecomp:end func_L01_0050E9D0 */
