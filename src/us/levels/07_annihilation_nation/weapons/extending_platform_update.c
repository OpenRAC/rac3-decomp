#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_003B0C10 */
extern u8 hero_position_us[];
extern u8 *D_001DF41C_sda;
__asm__(".extern D_001DF41C_sda, 4");
extern void func_00388BD0(void *, void *);
extern void extending_platform_reset(void *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void class_sound_play(s32, s32, void *, s32);
extern void class_sounds_stop(s32, void *);
extern void moby_set_state(void *, s32, s32);
extern void extending_platform_place_parts(void *);

/* Steps a switch-controlled moby: in state 0 builds its rotation and calls `extending_platform_reset`;
 * states 1-4 open and close by moving a value at +0x14 by 0.01 per frame, following bit 4 of a flag
 * byte, playing a sound and linking to another moby. */
void extending_platform_update(u8 *a0) {
    u8 *p;

    p = *(u8 **)(a0 + 0x68);
    if (a0[0x20] == 0) {
        func_00388BD0(a0 + 0xC0, a0 + 0xF0);
        extending_platform_reset(a0);
    }
    switch (a0[0x20]) {
    case 1:
        if (*(s32 *)(p + 0xC) != -1) {
            if (func_0037E0F0(hero_position_us, *(s32 *)(p + 0xC), 0) != 0) {
                a0[0xBE] |= 4;
            }
        }
        if (a0[0xBE] & 4) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            class_sound_play(0, 4, a0, 0x1D79);
            if (*(s32 *)(p + 0x10) != -1) {
                (D_001DF41C_sda + (*(s32 *)(p + 0x10) << 8))[0xBE] |= 4;
            }
        }
        if (!(a0[0xBE] & 4)) {
            class_sounds_stop(0, a0);
            moby_set_state(a0, 4, -1);
        } else {
            *(f32 *)(p + 0x14) = *(f32 *)(p + 0x14) + 0.01f;
            if (*(f32 *)(p + 0x14) >= 1.0f) {
                *(f32 *)(p + 0x14) = 1.0f;
                class_sounds_stop(0, a0);
                moby_set_state(a0, 3, -1);
            }
            extending_platform_place_parts(a0);
        }
        break;
    case 3:
        if (!(a0[0xBE] & 4)) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            class_sound_play(0, 4, a0, 0x1D79);
            if (*(s32 *)(p + 0x10) != -1) {
                (D_001DF41C_sda + (*(s32 *)(p + 0x10) << 8))[0xBE] &= 0xFB;
            }
        }
        if (a0[0xBE] & 4) {
            class_sounds_stop(0, a0);
            moby_set_state(a0, 2, -1);
        } else {
            *(f32 *)(p + 0x14) = *(f32 *)(p + 0x14) - 0.01f;
            if (*(f32 *)(p + 0x14) <= 0.0f) {
                *(f32 *)(p + 0x14) = 0.0f;
                class_sounds_stop(0, a0);
                moby_set_state(a0, 1, -1);
            }
            extending_platform_place_parts(a0);
        }
        break;
    }
}
/* localdecomp:end func_L07_003B0C10 */
