#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_render.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `linked_hidden_object_update_mp`. Constants changed from PAL to NTSC-U:
 * 0.0628319 -> 0.0523599.
 */
extern u8 *mp_moby_instances_us;
extern f32 angle_add_us(f32, f32);

/* localdecomp:start func_L39_0053CB28 */

extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern s32 D_001D72AC_sda_0053CB28;

extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void draw_callback_add(void (*)(void *), void *);
extern void linked_hidden_object_axis_rings_draw(void *);
extern void linked_hidden_object_ring_draw(void *);

/* Steps a prop moby: unless a global mode is 2, in state 0 sets its flags and colour, spawns
 * helpers and picks state 1 or 2, and in state 1 turns it for a few animation ids. */
void linked_hidden_object_update_mp_us(struct Moby *a0) {
    struct LinkedHiddenObject3Vars *p;
    u8 *e;
    s32 i;
    s32 t;
    u16 f;
    GatlingVec4 v;
    s32 u;
    u8 *g;
    p = a0->pvar;
    if (D_L39_002412A8 == 2) {
        return;
    }
    switch (a0->state) {
    case 0:
        f = a0->mode_flags | 0x1000;
        a0->mode_flags = f;
        if (p->flag_index != -1 ||
            !((t = p->linked_index) == -1 || (e = mp_moby_instances_us + t * 256) == 0 || e[0x20] == 0xFE || e[0x20] == 0xFD)) {
            a0->update_dist = 0xFF;
            a0->mode_flags = f | 0x41;
            a0->state = 2;
        } else {
            moby_set_colour(a0, 0xC0, 0xC0, 0xC0);
            for (i = 0; i < 4; i++) {
                camera_look_up_reset(i);
            }
            if (D_001D72AC_sda_0053CB28 != 0) {
                a0->mode_flags |= 0x100;
                moby_gravity_up(a0, &v, 1);
                matrix_align_to_down(a0->matrix, &v, 0);
            }
            a0->state = 1;
        }
        break;
    case 1:
        if (a0->oclass == 0x323 || a0->oclass == 0x19C4 || a0->oclass == 0x2F6) {
            a0->rotation.z = angle_add_us(a0->rotation.z, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 2:
        u = p->linked_index;
        if (u != -1) {
            g = mp_moby_instances_us + u * 256;
            if (g == 0 || g[0x20] == 0xFE || g[0x20] == 0xFD) {
                a0->mode_flags = (a0->mode_flags | 0x1000) & 0xFFBE;
                class_9bb_call_first_handler(a0, &a0->position, &a0->rotation, 0, 0);
                p->flag_index = -1;
                a0->state = 0;
            }
        }
        break;
    }
    v.q = *(vu0_q *)&a0->position;
    v.f[3] = 2.0f;
    if (sphere_in_view_mp(&v, 0, 64.0f) > 0) {
        if (a0->oclass != 0x2F6) {
            draw_callback_add(linked_hidden_object_axis_rings_draw, a0);
        } else {
            draw_callback_add(linked_hidden_object_ring_draw, a0);
        }
    }
}
/* localdecomp:end func_L39_0053CB28 */
