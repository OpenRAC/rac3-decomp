#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0053D2C0 (src/levels/shared/L39_0053C2A0.c): 0.0628319 -> 0.0523599 */
extern u8 *mp_moby_instances_us;
extern f32 func_00389380(f32, f32);

/* localdecomp:start func_L39_0053CB28 */
typedef int U128_0053D2C0 __attribute__((mode(TI)));
typedef union { U128_0053D2C0 q; f32 f[4]; } Vec4_0053D2C0;

extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern u8 *mp_moby_instances_us;
extern s32 D_001D72AC_sda_0053CB28;

extern void moby_set_colour(u8 *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern f32 func_00389380(f32, f32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void linked_hidden_object_axis_rings_draw(void *);
extern void linked_hidden_object_ring_draw(void *);

/* Steps a prop moby: unless a global mode is 2, in state 0 sets its flags and colour, spawns
 * helpers and picks state 1 or 2, and in state 1 turns it for a few animation ids. */
void linked_hidden_object_update_mp_us(u8 *a0) {
    u8 *p;
    u8 *e;
    s32 i;
    s32 t;
    u16 f;
    Vec4_0053D2C0 v;
    s32 u;
    u8 *g;
    p = *(u8 **)(a0 + 0x68);
    if (D_L39_002412A8 == 2) {
        return;
    }
    switch (a0[0x20]) {
    case 0:
        f = *(u16 *)(a0 + 0x34) | 0x1000;
        *(u16 *)(a0 + 0x34) = f;
        if (*(s32 *)(p + 0x30) != -1 ||
            !((t = *(s32 *)(p + 0x3C)) == -1 || (e = mp_moby_instances_us + t * 256) == 0 || e[0x20] == 0xFE || e[0x20] == 0xFD)) {
            a0[0x30] = 0xFF;
            *(u16 *)(a0 + 0x34) = f | 0x41;
            a0[0x20] = 2;
        } else {
            moby_set_colour(a0, 0xC0, 0xC0, 0xC0);
            for (i = 0; i < 4; i++) {
                camera_look_up_reset(i);
            }
            if (D_001D72AC_sda_0053CB28 != 0) {
                *(u16 *)(a0 + 0x34) |= 0x100;
                moby_gravity_up(a0, &v, 1);
                matrix_align_to_down(a0 + 0xC0, &v, 0);
            }
            a0[0x20] = 1;
        }
        break;
    case 1:
        if (*(s16 *)(a0 + 0xAA) == 0x323 || *(s16 *)(a0 + 0xAA) == 0x19C4 || *(s16 *)(a0 + 0xAA) == 0x2F6) {
            *(f32 *)(a0 + 0xF8) = func_00389380(*(f32 *)(a0 + 0xF8), 0.0523598827f);
        }
        break;
    case 2:
        u = *(s32 *)(p + 0x3C);
        if (u != -1) {
            g = mp_moby_instances_us + u * 256;
            if (g == 0 || g[0x20] == 0xFE || g[0x20] == 0xFD) {
                *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x1000) & 0xFFBE;
                class_9bb_call_first_handler(a0, a0 + 0x10, a0 + 0xF0, 0, 0);
                *(s32 *)(p + 0x30) = -1;
                a0[0x20] = 0;
            }
        }
        break;
    }
    v.q = *(U128_0053D2C0 *)(a0 + 0x10);
    v.f[3] = 2.0f;
    if (sphere_in_view_mp(&v, 0, 64.0f) > 0) {
        if (*(s16 *)(a0 + 0xAA) != 0x2F6) {
            draw_callback_add(linked_hidden_object_axis_rings_draw, a0);
        } else {
            draw_callback_add(linked_hidden_object_ring_draw, a0);
        }
    }
}
/* localdecomp:end func_L39_0053CB28 */
