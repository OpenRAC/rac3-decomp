#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L12_003E5CA8 (src/levels/shared/L12_003E5CA8.c): 0.02 -> 0.0166667 */
/* localdecomp:start func_L12_003E3BE8 */
typedef struct {
    u8 pad[0x100];
} ShieldSwitchMoby;

typedef struct {
    u8 pad00[0x54];
    s32 i54;
    s32 i58;
    f32 f5C;
    u8 b60;
    u8 b61;
    u8 b62;
} V_003E5CA8;

extern s32 func_L12_003E3E68_003E3BE8(u8 *, void *);
extern void shield_l12_remove(u8 *m, s32 b);
extern void shield_l12_draw(void *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback_add(void *, void *);
extern void func_003C26C8(void *);
extern struct Obj_003E6790 *moby_array_rilgar_us;
__asm__(".extern D_L12_001DFD9C, 16");
extern ShieldSwitchMoby *D_L12_001DFD9C_003E3BE8;
__asm__(".extern D_L12_001DFD9C_003E3BE8, 4");
extern f32 shield_l12_grow_speed_us;
__asm__(".extern D_L12_001DF320, 4");
extern f32 D_L12_001DF324_003E3BE8;
__asm__(".extern D_L12_001DF324_003E3BE8, 4");
extern f32 D_L12_001DF328_003E3BE8;
__asm__(".extern D_L12_001DF328_003E3BE8, 4");
extern f32 D_L12_001DF32C_003E3BE8;
__asm__(".extern D_L12_001DF32C_003E3BE8, 4");

void shield_l12_update(u8 *a0) {
    V_003E5CA8 *v = *(V_003E5CA8 **)(a0 + 0x68);

    if (a0[0x20] == 0) {
        if (func_L12_003E3E68_003E3BE8(a0, v) == 0) {
            return;
        }
    }
    switch (a0[0x20]) {
    case 1:
        if (moby_is_triggered((ShieldSwitchMoby *)moby_array_rilgar_us + v->i54)) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
        v->f5C += shield_l12_grow_speed_us * 0.0166666675f;
        if (1.0f <= v->f5C) {
            v->f5C = 1.0f;
            moby_set_state(a0, 4, -1);
        }
        if (v->f5C > D_L12_001DF328_003E3BE8) {
            v->b60 = 1;
            if (v->b62 == 0) {
                *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
            }
        }
        draw_callback_add(shield_l12_draw, a0);
        break;
    case 3:
        v->f5C -= D_L12_001DF324_003E3BE8 * 0.0166666675f;
        if (v->f5C <= 0.0f) {
            v->f5C = 0.0f;
            moby_set_state(a0, 1, -1);
            if (v->b61 == 0) {
                shield_l12_remove(a0, 1);
                return;
            }
        }
        if (v->f5C < D_L12_001DF32C_003E3BE8) {
            v->b60 = 0;
            if (v->b62 == 0) {
                *(s32 *)(a0 + 0x98) = 0;
            }
        }
        if (a0[0x20] != 1) {
            draw_callback_add(shield_l12_draw, a0);
        }
        break;
    case 4:
        if (v->i58 != -1) {
            if (v->i54 == v->i58) {
                if (!moby_is_triggered(D_L12_001DFD9C_003E3BE8 + v->i58)) {
                    moby_set_state(a0, 3, -1);
                }
            } else {
                if (moby_is_triggered(D_L12_001DFD9C_003E3BE8 + v->i58)) {
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        draw_callback_add(shield_l12_draw, a0);
        break;
    }
    if (v->b60) {
        *(s32 *)(a0 + 0x98) = *(s32 *)(*(u8 **)(a0 + 0x24) + 0x10);
        func_003C26C8(a0);
        *(s32 *)(a0 + 0x98) = 0;
    }
}
/* localdecomp:end func_L12_003E3BE8 */
