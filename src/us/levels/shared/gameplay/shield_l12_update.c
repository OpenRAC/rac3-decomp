#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `shield_l12_update`. Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
/* localdecomp:start func_L12_003E3BE8 */


extern s32 func_L12_003E3E68_003E3BE8(u8 *, void *);
extern void shield_l12_remove(u8 *m, s32 b);
extern void shield_l12_draw(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_update_bounds_us(void *);
extern struct Obj_003E6790 *moby_array_rilgar_us;
__asm__(".extern D_L12_001DFD9C, 16");
extern struct Moby *D_L12_001DFD9C_003E3BE8;
__asm__(".extern D_L12_001DFD9C_003E3BE8, 4");
extern f32 shield_l12_grow_speed_us;
__asm__(".extern D_L12_001DF320, 4");
extern f32 D_L12_001DF324_003E3BE8;
__asm__(".extern D_L12_001DF324_003E3BE8, 4");
extern f32 D_L12_001DF328_003E3BE8;
__asm__(".extern D_L12_001DF328_003E3BE8, 4");
extern f32 D_L12_001DF32C_003E3BE8;
__asm__(".extern D_L12_001DF32C_003E3BE8, 4");

/* Update of the shield (class 0x1E6F). It grows when switched on, stays up until its off switch
   says otherwise, then shrinks; it is solid only while large enough. */
void shield_l12_update_us(struct Moby *a0) {
    struct Shield2Vars *v = a0->pvar;

    if (a0->state == 0) {
        if (func_L12_003E3E68_003E3BE8(a0, v) == 0) {
            return;
        }
    }
    switch (a0->state) {
    case 1:
        if (moby_is_triggered((struct Moby *)moby_array_rilgar_us + v->unk_54)) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        v->unk_5C += shield_l12_grow_speed_us * 0.0166666675f;
        if (1.0f <= v->unk_5C) {
            v->unk_5C = 1.0f;
            moby_set_state(a0, 4, -1);
        }
        if (v->unk_5C > D_L12_001DF328_003E3BE8) {
            v->unk_60 = 1;
            if (v->unk_62 == 0) {
                a0->collision = a0->pclass->collision;
            }
        }
        draw_callback_add(shield_l12_draw, a0);
        break;
    case 3:
        v->unk_5C -= D_L12_001DF324_003E3BE8 * 0.0166666675f;
        if (v->unk_5C <= 0.0f) {
            v->unk_5C = 0.0f;
            moby_set_state(a0, 1, -1);
            if (v->unk_61 == 0) {
                shield_l12_remove(a0, 1);
                return;
            }
        }
        if (v->unk_5C < D_L12_001DF32C_003E3BE8) {
            v->unk_60 = 0;
            if (v->unk_62 == 0) {
                a0->collision = 0;
            }
        }
        if (a0->state != 1) {
            draw_callback_add(shield_l12_draw, a0);
        }
        break;
    case 4:
        if (v->off_switch != -1) {
            if (v->unk_54 == v->off_switch) {
                if (!moby_is_triggered(D_L12_001DFD9C_003E3BE8 + v->off_switch)) {
                    moby_set_state(a0, 3, -1);
                }
            } else {
                if (moby_is_triggered(D_L12_001DFD9C_003E3BE8 + v->off_switch)) {
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        draw_callback_add(shield_l12_draw, a0);
        break;
    }
    if (v->unk_60) {
        a0->collision = a0->pclass->collision;
        moby_update_bounds_us(a0);
        a0->collision = 0;
    }
}
/* localdecomp:end func_L12_003E3BE8 */
