#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* NTSC-U effect update with unscaled frame steps. */
/* localdecomp:start func_L07_003DBBB8 */
extern f32 selector_wheel_spin_step_us;
extern f32 selector_wheel_pulse_step_us;
extern void *selector_wheel_base_color_us;
extern s32 selector_wheel_pulse_color_us;
extern u8 *annihilation_moby_base_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ u8 unk_08;
} SelectorWheelUpdateUnk1C;

__asm__(".extern D_L07_001DE9A0, 4");
__asm__(".extern D_L07_001DE9B0, 4");
__asm__(".extern D_L07_001DE9A8, 4");
__asm__(".extern D_L07_001DE9AC, 4");
__asm__(".extern D_L07_001DF41C, 16");
/* Update for a selector wheel, probably part of a puzzle or game. Once triggered it spins to the
   angle set for it, sets a flag on one of two linked mobys and then pulses its color. */
void selector_wheel_update_us(struct Moby *obj) {
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void class_sounds_stop(s32, void *);
    extern f32 cosine_ease_us(f32, f32, f32);
    extern f32 angle_wrap_us(f32);
    extern void *colour_lerp_us(void *, s32, f32);
    struct SelectorWheelVars *v = obj->pvar;
    if (obj->state == 0) {
        *(void * *)&obj->glow_color = selector_wheel_base_color_us;
        obj->mode_flags |= 0x10;
        moby_set_state(obj, 1, -1);
    }
    switch (obj->state) {
    case 2:
        if (obj->pending_flags & 4) moby_set_state(obj, 3, -1);
        break;
    case 3:
        if (moby_state_entered(obj)) class_sound_play(0, 0x114, obj, 0x1D6B);
        v->unk_10 += selector_wheel_spin_step_us;
        if (v->unk_10 >= 1.0f) {
            v->unk_10 = 1.0f;
            class_sounds_stop(0, obj);
            moby_set_state(obj, 4, -1);
        }
        obj->rotation.x = angle_wrap_us(cosine_ease_us(0.0f, v->unk_18, v->unk_10));
        break;
    case 4: {
        s32 index;
        u8 *m;
        m = annihilation_moby_base_us + ((((SelectorWheelUpdateUnk1C *)((s32)v + v->unk_1C))->unk_08 == 1 ? v->unk_00 : v->unk_04) << 8);
        m[0xBE] |= 4;
        v->phase = 0.0f;
        moby_set_state(obj, 5, -1);
        break;
    }
    case 1:
        break;
    case 5: {
        f32 phase;
        v->phase += selector_wheel_pulse_step_us;
        if (v->phase >= 2.0f) v->phase -= 2.0f;
        if (!(v->phase > 1.0f)) {
            phase = v->phase;
        } else {
            phase = 2.0f - v->phase;
        }
        *(void * *)&obj->glow_color = colour_lerp_us(selector_wheel_base_color_us, selector_wheel_pulse_color_us, phase);
        break;
    }
    }
}
/* localdecomp:end func_L07_003DBBB8 */
