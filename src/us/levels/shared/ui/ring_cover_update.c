#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/ui_types.h"

/* NTSC-U version of `ring_cover_update`: frame step 0.02f -> 1/60.0f, data 0x40 higher. */
/* localdecomp:start func_L03_003B7D18 */


extern s32 ring_cover_swing_angle_0_us;
extern f32 ring_cover_swing_step_us;
extern f32 ring_cover_slide_distance_us;
extern f32 ring_cover_slide_speed_us;
extern s32 ring_cover_swing_angle_1_us;
extern s32 ring_cover_swing_angle_2_us;
__asm__(".extern D_L03_001DEB00, 4");
__asm__(".extern D_L03_001DEAF4, 4");
__asm__(".extern D_L03_001DEAF8, 4");
__asm__(".extern D_L03_001DEAF0, 4");

extern RingCoverSegmentMobyUs *ring_cover_segment_spawn(void *);
extern void ring_cover_sync_segments(struct Moby *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void mat3_from_euler_vu0_us(u8 *, u8 *);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void moby_remove_us(void *);


/* Update of the ring's cover (class 0x1C4F): creates four segments and follows the ring; once
   triggered it opens them one at a time, three by swinging and the last by sliding out, then
   removes them. */
void ring_cover_update_us(void *self) {
    struct Moby *o = self;
    RingCoverUpdateView *st;
    RingCoverSegmentMobyUs **pp;
    vu0_v4 tmp;
    s32 n;
    s32 m;

    st = o->pvar;
    switch (o->state) {
    case 0:
        o->update_dist = 0xFF;
        for (n = 0; n < 4; n++) {
            st->u.w10[n] = 0;
            st->p[n] = ring_cover_segment_spawn(o);
            if (st->p[n] != 0) st->p[n]->bangles = 1 << n;
        }
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (o->parent != 0 && o->parent->oclass == 0x1AE0) {
            o->rotation.x = ((RingCoverUpdateVarsUnk20 *)((RingCoverUpdateVars *)st)->unk_20)->rotation_x;
            mat3_from_euler_vu0_us(o->matrix, &o->rotation);
            ring_cover_sync_segments(o);
        }
        if (moby_is_triggered(o) != 0) {
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if ((f32)ring_cover_swing_angle_0_us <= st->u.f.f10) {
            st->p[0]->bangles = 0;
            moby_set_state(o, 3, -1);
        } else if (st->p[0] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f10 = st->u.f.f10 + ring_cover_swing_step_us;
            st->p[0]->angle = angle_add_us(o->rotation.x, st->u.f.f10 * DEG_TO_RAD(1.0f));
            mat3_from_euler_vu0_us((u8 *)st->p[0] + 0xC0, (u8 *)st->p[0] + 0xF0);
        }
        break;
    case 3:
        if ((f32)ring_cover_swing_angle_1_us <= st->u.f.f14) {
            st->p[1]->bangles = 0;
            moby_set_state(o, 4, -1);
        } else if (st->p[1] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f14 = st->u.f.f14 + ring_cover_swing_step_us;
            st->p[1]->angle = angle_add_us(o->rotation.x, st->u.f.f14 * DEG_TO_RAD(1.0f));
            mat3_from_euler_vu0_us((u8 *)st->p[1] + 0xC0, (u8 *)st->p[1] + 0xF0);
        }
        break;
    case 4:
        ring_cover_sync_segments(o);
        if ((f32)ring_cover_swing_angle_2_us <= st->u.f.f18) {
            st->p[2]->bangles = 0;
            moby_set_state(o, 5, -1);
        } else if (st->p[2] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f18 = st->u.f.f18 + ring_cover_swing_step_us;
            st->p[2]->angle = angle_add_us(o->rotation.x, st->u.f.f18 * DEG_TO_RAD(1.0f));
            mat3_from_euler_vu0_us((u8 *)st->p[2] + 0xC0, (u8 *)st->p[2] + 0xF0);
        }
        break;
    case 5:
        if (ring_cover_slide_distance_us <= vec_distance_us((u8 *)st->p[3] + 0x10, &o->position)) {
            moby_set_state(o, 6, -1);
        } else if (st->p[3] != 0) {
            st->u.f.f1C = st->u.f.f1C + ring_cover_slide_speed_us * NTSC_FRAME_TIME;
            vec_set_length_us(&tmp, (u8 *)st->p[3] + 0xD0, st->u.f.f1C);
            vec_add_ba((u8 *)st->p[3] + 0x10, &o->position, &tmp);
        }
        break;
    case 6:
        pp = st->p;
        for (m = 3; m >= 0; m--) {
            if (*pp != 0) moby_remove_us(*pp);
            pp++;
        }
        break;
    }
}
/* localdecomp:end func_L03_003B7D18 */
