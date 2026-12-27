#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

void blade_bot_set_state_us(void *, s32);

/* localdecomp:start func_L07_003CB8D0 */
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void blade_trail_reset(void *);
extern void moby_set_state(void *, s32, s32);

/* Changes the bladed robot's state, setting the walker speeds or animation that go with it. */
void blade_bot_set_state_us(void *moby, s32 state) {
    struct Moby *a0 = moby;
    struct BladeBotRecord *p = a0->pvar;

    switch (state) {
    case 1:
    case 2:
    case 4:
        break;
    case 3:
        if (a0->cur_seq != 0) {
            moby_anim_blend_us(a0, 0, 0, 0);
        }
        break;
    case 5:
    case 6:
        if (a0->cur_seq != 0) {
            moby_anim_blend_us(a0, 0, 0, 5);
        }
        break;
    case 7:
        p->walker.accel = 0.002222222276031971f;
        p->walker.max_speed = 0.0416666679084301f;
        p->walker.brake = 0.002222222276031971f;
        if (a0->cur_seq != 2) {
            moby_anim_blend_us(a0, 2, 0, 3);
        }
        break;
    case 8:
        p->walker.accel = 0.0055555556900799274f;
        p->walker.max_speed = 0.0833333358168602f;
        p->walker.brake = 0.0055555556900799274f;
        if (a0->cur_seq != 3) {
            moby_anim_blend_us(a0, 3, 0, 3);
        }
        break;
    case 9:
        p->walker.accel = 0.004999999888241291f;
        p->walker.max_speed = 0.13333334028720856f;
        p->walker.brake = 0.004999999888241291f;
        if (a0->cur_seq != 4) {
            moby_anim_blend_us(a0, 4, 0, 3);
        }
        break;
    case 10:
        if (a0->cur_seq != 5) {
            moby_anim_blend_us(a0, 5, 0, 3);
        }
        break;
    case 11:
        if (a0->cur_seq != 6) {
            moby_anim_blend_us(a0, 6, 0, 8);
        }
        break;
    case 12:
        if (a0->cur_seq != 0xA) {
            moby_anim_blend_us(a0, 0xA, 0, 3);
        }
        break;
    case 13:
        if (a0->cur_seq != 0xB) {
            moby_anim_blend_us(a0, 0xB, 0, 3);
        }
        break;
    case 14:
        blade_trail_reset(a0);
        p->unk_407 = 1;
        if (a0->cur_seq != 0xC) {
            moby_anim_blend_us(a0, 0xC, 0, 3);
        }
        break;
    case 15:
        blade_trail_reset(a0);
        p->unk_407 = 1;
        if (a0->cur_seq != 0xD) {
            moby_anim_blend_us(a0, 0xD, 0, 3);
        }
        break;
    case 16:
        blade_trail_reset(a0);
        p->unk_407 = 1;
        if (a0->cur_seq != 0xD) {
            moby_anim_blend_us(a0, 0xD, 0, 3);
        }
        break;
    case 17:
        if (a0->cur_seq != 0xE) {
            moby_anim_blend_us(a0, 0xE, 0, 3);
        }
        break;
    case 18:
        if (a0->cur_seq != 8) {
            moby_anim_blend_us(a0, 8, 0, 3);
        }
        break;
    case 19:
        if (a0->cur_seq != 7) {
            moby_anim_blend_us(a0, 7, 0, 3);
        }
        break;
    case 20:
        if (a0->cur_seq != 9) {
            moby_anim_blend_us(a0, 9, 0, 3);
        }
        break;
    case 21:
        blade_trail_reset(a0);
        p->unk_407 = 1;
        if (a0->cur_seq != 0xF) {
            moby_anim_blend_us(a0, 0xF, 0, 3);
        }
        break;
    case 22:
        if (a0->cur_seq != 0x10) {
            moby_anim_blend_us(a0, 0x10, 0, 3);
        }
        break;
    case 23:
        if (a0->cur_seq != 0x11) {
            moby_anim_blend_us(a0, 0x11, 0, 3);
        }
        break;
    }
    moby_set_state(a0, state, -1);
}
/* localdecomp:end func_L07_003CB8D0 */
