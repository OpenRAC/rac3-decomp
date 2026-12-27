#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B4BE0 */
extern f32 jumping_boss_lead_yaw(void *, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Sets a moby's animation for a numeric state: a switch that calls moby_anim_blend with that
 * state's animation index and blend time unless it is already playing (state 8 picks between
 * animations 7 and 8). */
void jumping_boss_set_state_us(struct Moby *a0, s32 a1) {
    u8 *p = a0->pvar;

    switch (a1) {
    case 1:
        break;
    case 2:
        if (a0->cur_seq != 0x16) moby_anim_blend_us(a0, 0x16, 0, 0);
        break;
    case 4:
        if (a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 8);
        break;
    case 5:
        if (a0->cur_seq != 0) moby_anim_blend_us(a0, 0, 0, 10);
        break;
    case 6:
        if (a0->cur_seq != 0x11) moby_anim_blend_us(a0, 0x11, 0, 8);
        break;
    case 7:
        if (a0->cur_seq != 5) moby_anim_blend_us(a0, 5, 0, 4);
        break;
    case 8:
        if (jumping_boss_lead_yaw(a0, p + 0x80) > 0.0f) {
            if (a0->cur_seq != 7) moby_anim_blend_us(a0, 7, 0, 3);
        } else {
            if (a0->cur_seq != 8) moby_anim_blend_us(a0, 8, 0, 3);
        }
        break;
    case 9:
        if (a0->cur_seq != 9) moby_anim_blend_us(a0, 9, 0, 4);
        break;
    case 10:
        if (a0->cur_seq != 10) moby_anim_blend_us(a0, 10, 0, 4);
        break;
    case 11:
        if (a0->cur_seq != 0x13) moby_anim_blend_us(a0, 0x13, 0, 4);
        break;
    case 12:
        if (a0->cur_seq != 0xB) moby_anim_blend_us(a0, 0xB, 0, 4);
        break;
    case 13:
        if (a0->cur_seq != 0xC) moby_anim_blend_us(a0, 0xC, 0, 4);
        break;
    case 14:
        if (a0->cur_seq != 0xD) moby_anim_blend_us(a0, 0xD, 0, 4);
        break;
    case 15:
        if (a0->cur_seq != 0x12) moby_anim_blend_us(a0, 0x12, 0, 4);
        break;
    case 17:
        if (a0->cur_seq != 0xE) moby_anim_blend_us(a0, 0xE, 0, 0x1E);
        break;
    case 18:
        if (a0->cur_seq != 0x18) moby_anim_blend_us(a0, 0x18, 0, 4);
        break;
    case 19:
        if (a0->cur_seq != 2) moby_anim_blend_us(a0, 2, 0, 4);
        a0->anim_speed = 0.5f;
        break;
    case 20:
        if (a0->cur_seq != 3) moby_anim_blend_us(a0, 3, 0, 4);
        break;
    case 21:
        if (a0->cur_seq != 4) moby_anim_blend_us(a0, 4, 0, 4);
        a0->anim_speed = 0.5f;
        break;
    case 22:
        if (a0->cur_seq != 0x16) moby_anim_blend_us(a0, 0x16, 0, 4);
        break;
    case 23:
        if (a0->cur_seq != 0x17) moby_anim_blend_us(a0, 0x17, 0, 4);
        break;
    case 24:
        if (a0->cur_seq != 0x14) moby_anim_blend_us(a0, 0x14, 0, 4);
        break;
    case 25:
        if (a0->cur_seq != 0x19) moby_anim_blend_us(a0, 0x19, 0, 4);
        break;
    }
    moby_set_state(a0, a1, -1);
}
/* localdecomp:end func_L07_003B4BE0 */
