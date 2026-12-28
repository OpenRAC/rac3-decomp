#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L03_00300930 */

extern s32 D_L03_001D6694_00300930;
extern s32 level_custom_gravity_us_l03;
extern struct Hero hero_us;
extern u8 progress_flags_us[];
extern u8 *D_001DFA1C_sda;
extern s32 D_001D545C_sda_00300930;
__asm__(".extern D_001D545C_sda_00300930, 4");

extern void moby_set_colour(struct Moby *, s32, s32, s32);
extern void camera_look_up_reset(s32);
extern void camera_look_up_offer(s32, void *);
extern void moby_gravity_up(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern f32 angle_add_us(f32, f32);
extern s32 class_9bb_call_first_handler(void *, void *, void *, s32, s32);
extern s32 sphere_in_view(void *, s32, f32);
extern void func_L01_00402560_00300930(void (*)(void *), void *);
extern void linked_hidden_object_axis_rings_draw(void *);
extern void linked_hidden_object_ring_draw(void *);

/* Steps a pickup-like moby's state machine: state 0 tints it grey or marks it active, state 1 spins
 * it slowly, state 2 waits for a flag and resets; also queues a draw callback when the moby is in
 * view. */
void linked_hidden_object_update_us(struct Moby *a0) {
    struct LinkedHiddenObjectVars *p;
    u8 *e;
    s32 t;
    u16 f;
    s32 id;
    s32 u;
    u8 *g;
    GatlingVec4 v;
    f32 m[12];
    p = a0->pvar;
    if (D_L03_001D6694_00300930 == 2) {
        return;
    }
    switch (a0->state) {
    case 0:
        f = a0->mode_flags | 0x1000;
        a0->mode_flags = f;
        if (p->flag_index != -1 ||
            !((t = p->linked_index) == -1 || (e = D_001DFA1C_sda + t * 256) == 0 || e[0x20] == 0xFE || e[0x20] == 0xFD)) {
            a0->update_dist = 0xFF;
            a0->mode_flags = f | 0x41;
            a0->state = 2;
        } else {
            moby_set_colour(a0, 0xC0, 0xC0, 0xC0);
            camera_look_up_reset(0);
            if (level_custom_gravity_us_l03 != 0) {
                a0->mode_flags |= 0x100;
                moby_gravity_up(a0, &v, 1);
                matrix_align_to_down(a0->matrix, &v, 0);
            }
            a0->state = 1;
        }
        break;
    case 1:
        id = a0->oclass;
        if (id == 0x323 || id == 0x19C4 || id == 0x2F6) {
            if (level_custom_gravity_us_l03 != 0) {
                qzero(&v);
                v.f[2] = DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME;
                mat3_from_euler_vu0_us(m, &v);
                matrix_multiply_us(a0->matrix, a0->matrix, m);
            } else {
                a0->rotation.z = angle_add_us(a0->rotation.z, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
            }
        }
        if (hero_us.state != 0x2B) {
            camera_look_up_offer(0, a0);
        }
        break;
    case 2:
        if (progress_flags_us[p->flag_index + D_001D545C_sda_00300930 * 16] != 0 ||
            ((u = p->linked_index) != -1 &&
             ((g = D_001DFA1C_sda + u * 256) == 0 || g[0x20] == 0xFE || g[0x20] == 0xFD))) {
            a0->mode_flags = (a0->mode_flags | 0x1000) & 0xFFBE;
            class_9bb_call_first_handler(a0, &a0->position, &a0->rotation, 0, 0);
            p->flag_index = -1;
            a0->state = 0;
        }
        break;
    }
    v.q = *(vu0_q *)&a0->position;
    v.f[3] = 2.0f;
    if (sphere_in_view(&v, 0, 64.0f) > 0) {
        if (a0->oclass != 0x2F6) {
            func_L01_00402560_00300930(linked_hidden_object_axis_rings_draw, a0);
        } else {
            func_L01_00402560_00300930(linked_hidden_object_ring_draw, a0);
        }
    }
}
/* localdecomp:end func_L03_00300930 */
