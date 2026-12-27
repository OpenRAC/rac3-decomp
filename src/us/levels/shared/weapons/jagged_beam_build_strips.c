#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_17.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/*
 * NTSC-U version of `jagged_beam_update`: the 60 Hz smoothing factor 0.07f (PAL 0.084f = 0.07f *
 * 1.2).
 */
/* localdecomp:start func_L17_003B6840 */
#include "vu0.h"

extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 vec_length_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern s32 light_add(void *, s32, f32, f32);
extern void jagged_beam_reset_points(struct Moby *);
extern void jagged_beam_build_strips(struct Moby *);
extern void draw_object_ribbon_pair_pal_us(u8 *);
extern s32 level_current_us;
extern f32 jagged_beam_segment_length_us;
__asm__(".extern D_L17_001DE604, 4");
extern s32 jagged_beam_point_count_us;
__asm__(".extern D_L17_001DE5A0, 4");
extern s32 jagged_beam_halo_colour_us;
__asm__(".extern D_L17_001DE5E8, 4");
extern s32 jagged_beam_core_colour_us;
__asm__(".extern D_L17_001DE5E4, 4");
static __inline__ void qcopy_003B6840(void *d, void *s) { *(vu0_q *)d = *(vu0_q *)s; }
extern u8 jagged_beam_points_us[];

/* Update of what is probably an electric beam. It sets the start and end points and the number of
   segments, rebuilds the jagged points, stores the last few straight ahead of the moby, queues
   the draw callback and adds its light on the first frame. */
void jagged_beam_update_us(struct Moby *a0) {
    struct JaggedBeamVars *st = a0->pvar;
    struct LaserRecord *t;
    s32 i;
    vu0_v4 v;
    vu0_v4 w;

    mat3_from_euler_vu0_us(a0->matrix, &a0->rotation);
    st->unk_10 = st->position = a0->position;
    t = (struct LaserRecord *)a0->parent;
    if (t != 0 && t->oclass == 0x1AF1) {
        vec_sub_ba(&v, (u8 *)t->settings + 0xD50, &t->position);
        jagged_beam_segment_length_us = vec_length_us(&v) / 15.0f;
    }
    st->unk_20 += (6.0f - st->unk_20) * 0.07f + 12.0f;
    v.x = 0.0f;
    v.y = st->unk_20;
    v.z = 0.0f;
    vec_add_ab(&st->unk_10, st, &v);
    v = st->unk_10;
    if (a0->parent != 0 && a0->parent->oclass == 0x1AF1) {
        jagged_beam_point_count_us = rand_int_us(0xD, 0x14);
        jagged_beam_halo_colour_us = 0x800030;
        jagged_beam_core_colour_us = 0x7F007F;
    } else {
        switch (level_current_us) {
        default:
            jagged_beam_point_count_us = rand_below_us(20);
            break;
        case 4:
            jagged_beam_point_count_us = 20;
            break;
        case 11:
            jagged_beam_point_count_us = 20;
            break;
        }
    }
    jagged_beam_reset_points(a0);
    jagged_beam_build_strips(a0);
    for (i = jagged_beam_point_count_us - 4; i < jagged_beam_point_count_us; i++) {
        vec_set_length_us(&w, a0->matrix, jagged_beam_segment_length_us * (f32)i);
        vec_add_ab(&w, &w, &a0->position);
        qcopy_003B6840(jagged_beam_points_us + st->unk_38 * 0x280 + i * 16, &w);
    }
    draw_callback_add(draw_object_ribbon_pair_pal_us, a0);
    if (a0->state == 0) {
        st->light = light_add(st, 0, 0.0f, 0.0f);
        a0->state = 1;
        st->unk_2C = jagged_beam_point_count_us;
        st->unk_30 = -1;
    }
}
/* localdecomp:end func_L17_003B6840 */
