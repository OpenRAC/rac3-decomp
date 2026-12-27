#include "common.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `guise_talk_read_button`: the call's time 12.0f (PAL 10.0f, 60 Hz against 50
 * Hz).
 */
/* localdecomp:start func_L22_003B5980 */
extern struct Pad *hero_pad_us;
extern u8 mirror_mode_active_us __attribute__((section(".data")));

extern s32 guise_talk_held_button_us;
__asm__(".extern D_L22_001E2080, 16");
extern void hero_anim_set(s32, s32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x480];
    /* 0x480 */ s32 unk_480;
} GuiseTalkReadButtonSub;


/* Turns the held pad buttons into a conversation button code (1 triangle, 2 circle, 3 cross, 4
   square, 5 up, 7 down, 6 and 8 left and right, swapped by `mirror_mode_active`; 0 for none) and,
   when it differs from the last one, plays the matching hero animation. Returns the code. */
s32 guise_talk_read_button_us(struct Moby *obj, struct Moby *other) {
    GuiseTalkReadButtonSub *sub = obj->pvar;
    s32 r = 0;
    s32 b;

    if (sub->unk_480 != 0) {
        if (other->anim_flags & 2) {
            sub->unk_480 = 0;
        }
    }
    b = hero_pad_us->held;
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
        if (sub->unk_480 == 0 || r > 0) {
            hero_anim_set(r == 0 ? 1 : r + 5, 0, 12.0f);
        }
    }
    return r;
}
/* localdecomp:end func_L22_003B5980 */
