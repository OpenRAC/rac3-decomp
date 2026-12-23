#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U effect update with unscaled frame steps. */
/* localdecomp:start func_L07_003DBBB8 */
extern f32 selector_wheel_spin_step_us;
extern f32 selector_wheel_pulse_step_us;
extern void *selector_wheel_base_color_us;
extern s32 selector_wheel_pulse_color_us;
extern u8 *annihilation_moby_base_us;
__asm__(".extern D_L07_001DE9A0, 4");
__asm__(".extern D_L07_001DE9B0, 4");
__asm__(".extern D_L07_001DE9A8, 4");
__asm__(".extern D_L07_001DE9AC, 4");
__asm__(".extern D_L07_001DF41C, 16");
void selector_wheel_update_us(u8 *obj) {
    extern void moby_set_state(void *, s32, s32);
    extern s32 moby_state_entered(void *);
    extern void class_sound_play(s32, s32, void *, s32);
    extern void class_sounds_stop(s32, void *);
    extern f32 func_003BE6A8(f32, f32, f32);
    extern f32 func_00389410(f32);
    extern void *func_003894A0(void *, s32, f32);
    u8 *v = *(u8 **)(obj + 0x68);
    if (obj[0x20] == 0) {
        *(void **)(obj + 0x78) = selector_wheel_base_color_us;
        *(u16 *)(obj + 0x34) |= 0x10;
        moby_set_state(obj, 1, -1);
    }
    switch (obj[0x20]) {
    case 2:
        if (obj[0xBE] & 4) moby_set_state(obj, 3, -1);
        break;
    case 3:
        if (moby_state_entered(obj)) class_sound_play(0, 0x114, obj, 0x1D6B);
        *(f32 *)(v + 0x10) += selector_wheel_spin_step_us;
        if (*(f32 *)(v + 0x10) >= 1.0f) {
            *(f32 *)(v + 0x10) = 1.0f;
            class_sounds_stop(0, obj);
            moby_set_state(obj, 4, -1);
        }
        *(f32 *)(obj + 0xF0) = func_00389410(func_003BE6A8(0.0f, *(f32 *)(v + 0x18), *(f32 *)(v + 0x10)));
        break;
    case 4: {
        s32 index;
        u8 *m;
        m = annihilation_moby_base_us + ((*(u8 *)((s32)v + v[0x1C] + 8) == 1 ? *(s32 *)v : *(s32 *)(v + 4)) << 8);
        m[0xBE] |= 4;
        *(f32 *)(v + 0x14) = 0.0f;
        moby_set_state(obj, 5, -1);
        break;
    }
    case 1:
        break;
    case 5: {
        f32 phase;
        *(f32 *)(v + 0x14) += selector_wheel_pulse_step_us;
        if (*(f32 *)(v + 0x14) >= 2.0f) *(f32 *)(v + 0x14) -= 2.0f;
        if (*(f32 *)(v + 0x14) > 1.0f) phase = 2.0f - *(f32 *)(v + 0x14);
        else phase = *(f32 *)(v + 0x14);
        *(void **)(obj + 0x78) = func_003894A0(selector_wheel_base_color_us, selector_wheel_pulse_color_us, phase);
        break;
    }
    }
}
/* localdecomp:end func_L07_003DBBB8 */
