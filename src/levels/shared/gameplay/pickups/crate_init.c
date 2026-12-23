#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "vu0.h"

/* localdecomp:start func_L01_0033B530 */
typedef vu0_v4 V4;
typedef int Q16 __attribute__((mode(TI)));
extern s32 level_custom_gravity;
extern u8 coll_hit_point_l01[];
extern void **class_vtable_get_kind0(s32, s32);
extern s32 moby_is_class_500_to_540(s32);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, u8 *, s32);
extern void crate_stack_settle(u8 *);
extern u8 *func_L01_00301798(u8 *, s32, s32, s32, s32);
extern s32 upgrade_pickup_spawn(u8 *);

/* Sets up a crate: drops links to stack neighbors that no longer exist, snaps it to the ground
   along its up axis on curved-gravity levels (probably), settles its stack and prepares class
   extras such as the nanotech holder. */
void crate_init(u8 *moby) {
    Q16 first_frame[4];
    V4 ray_start;
    V4 ray_end;
    Q16 next_frame[4];
    u8 *vars = *(u8 **)(moby + 0x68);
    void **vtable;
    s32 oclass;

    if (*(s32 *)(vars + 0xB0) > 0) {
        vtable = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(vars + 0xB0) = -1;
        vars[0xBE] = 7;
        ((void (*)(u8 *))vtable[0])(moby);
        return;
    }
    if (*(s32 *)(vars + 0xD0) != 0) {
        if (moby_is_class_500_to_540(*(s32 *)(vars + 0xD0)) == 0) {
            *(s32 *)(vars + 0xD0) = 0;
        }
    }
    if (*(s32 *)(vars + 0xD4) != 0) {
        if (moby_is_class_500_to_540(*(s32 *)(vars + 0xD4)) == 0) {
            *(s32 *)(vars + 0xD4) = 0;
        }
    }
    qzero(vars + 0xC0);
    moby[0x20] = 1;
    *(s32 *)(vars + 0xD8) = 0;
    if (*(s16 *)(moby + 0xAA) == 0x1FF) {
        *(s32 *)(vars + 0xE4) = *(s32 *)(vars + 0xE4) + 1;
    }
    if (level_custom_gravity != 0) {
        *(u16 *)(moby + 0x34) |= 0x100;
        gravity_direction(moby + 0x10, first_frame, 0);
        matrix_align_to_down(moby + 0xC0, first_frame, first_frame + 1);
        vec_set_length(&ray_start, moby + 0xE0, 0.5f);
        vec_set_length(&ray_end, moby + 0xE0, -4.0f);
        vec_add_ba(&ray_start, &ray_start, moby + 0x10);
        vec_add_ba(&ray_end, &ray_end, moby + 0x10);
        if (coll_line(&ray_start, &ray_end, 2, moby, 0) != 0) {
            *(Q16 *)(moby + 0x10) = *(Q16 *)coll_hit_point_l01;
            gravity_direction(moby + 0x10, next_frame, 0);
            matrix_align_to_down(moby + 0xC0, next_frame, next_frame + 1);
        }
        *(s32 *)(vars + 0xFC) = 1;
    }
    if (*(s32 *)(vars + 0xFC) == 0) {
        *(s32 *)(vars + 0xDC) = *(s32 *)(vars + 0xDC) | 0x14;
        if (((vars[0xDC] ^ 1) & 1) != 0) {
            crate_stack_settle(moby);
        }
    }
    *(s32 *)(vars + 0x12C) = 0;
    oclass = *(s16 *)(moby + 0xAA);
    if (oclass == 0x1FF) {
        *(s16 *)(vars + 0xF6) = 0x64;
    } else if (oclass == 0x1F5) {
        *(u8 **)(vars + 0x12C) = func_L01_00301798(moby, 0, *(s32 *)(vars + 0x134), *(s32 *)(vars + 0x138), *(s32 *)(vars + 0x13C));
    } else if (oclass == 0x200) {
        *(u8 **)(vars + 0x12C) = func_L01_00301798(moby, 1, *(s32 *)(vars + 0x134), *(s32 *)(vars + 0x138), *(s32 *)(vars + 0x13C));
    } else if (oclass == 0x1FA) {
        *(s32 *)(vars + 0x12C) = upgrade_pickup_spawn(moby);
    }
}
/* localdecomp:end func_L01_0033B530 */
