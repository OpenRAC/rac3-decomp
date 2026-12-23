#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L22_003B71D0 */
/* from the NTSC-U draft nonmatching/levels/`guise_talk_read_button`.c (func_L22_003B5980) */
extern u8 *hero_pad;
extern u8 mirror_mode_active __attribute__((section(".data")));

extern s32 guise_talk_held_button;
__asm__(".extern D_L22_001E2080, 16");
extern void hero_anim_set(s32, s32, f32);

/* Turns the held pad buttons into a conversation button code (1 triangle, 2 circle, 3 cross, 4
   square, 5 up, 7 down, 6 and 8 left and right, swapped by `mirror_mode_active`; 0 for none) and, when it
   differs from the last one, plays the matching hero animation. Returns the code. */
s32 guise_talk_read_button(u8 *moby, u8 *target) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 button = 0;
    s32 held;

    if (*(s32 *)(pvars + 0x480) != 0) {
        if (target[0x60] & 2) {
            *(s32 *)(pvars + 0x480) = 0;
        }
    }
    held = *(s32 *)(hero_pad + 0x1A0);
    if (held & 0x10) {
        button = 1;
    } else if (held & 0x20) {
        button = 2;
    } else if (held & 0x40) {
        button = 3;
    } else if (held & 0x80) {
        button = 4;
    } else if (held & 0x1000) {
        button = 5;
    } else if (held & 0x4000) {
        button = 7;
    } else if (held & 0x2000) {
        button = mirror_mode_active == 0 ? 6 : 8;
    } else if (held & 0x8000) {
        button = mirror_mode_active == 0 ? 8 : 6;
    }
    if (guise_talk_held_button != button) {
        if (*(s32 *)(pvars + 0x480) == 0 || button > 0) {
            hero_anim_set(button == 0 ? 1 : button + 5, 0, 10.0f);
        }
    }
    return button;
}
/* localdecomp:end func_L22_003B71D0 */
