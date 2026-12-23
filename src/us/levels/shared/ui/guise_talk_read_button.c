#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_003B71D0 (src/levels/shared/L22_003B71D0.c): the call's time 12.0f (PAL 10.0f, 60 Hz against 50 Hz) */
/* localdecomp:start func_L22_003B5980 */
extern u8 *hero_pad_us;
extern u8 mirror_mode_active_us __attribute__((section(".data")));

extern s32 guise_talk_held_button_us;
__asm__(".extern D_L22_001E2080, 16");
extern void hero_anim_set(s32, s32, f32);

s32 guise_talk_read_button_us(u8 *obj, u8 *other) {
    u8 *sub = *(u8 **)(obj + 0x68);
    s32 r = 0;
    s32 b;

    if (*(s32 *)(sub + 0x480) != 0) {
        if (other[0x60] & 2) {
            *(s32 *)(sub + 0x480) = 0;
        }
    }
    b = *(s32 *)(hero_pad_us + 0x1A0);
    if (b & 0x10) {
        r = 1;
    } else if (b & 0x20) {
        r = 2;
    } else if (b & 0x40) {
        r = 3;
    } else if (b & 0x80) {
        r = 4;
    } else if (b & 0x1000) {
        r = 5;
    } else if (b & 0x4000) {
        r = 7;
    } else if (b & 0x2000) {
        r = mirror_mode_active_us == 0 ? 6 : 8;
    } else if (b & 0x8000) {
        r = mirror_mode_active_us == 0 ? 8 : 6;
    }
    if (guise_talk_held_button_us != r) {
        if (*(s32 *)(sub + 0x480) == 0 || r > 0) {
            hero_anim_set(r == 0 ? 1 : r + 5, 0, 12.0f);
        }
    }
    return r;
}
/* localdecomp:end func_L22_003B5980 */
