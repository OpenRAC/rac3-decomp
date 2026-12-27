#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_ui_records.h"
#include "structs/ui_types.h"


/* localdecomp:start func_L03_003B99B8 */
#include "vu0.h"


extern s32 ring_cover_swing_limit_first;
extern f32 ring_cover_swing_step;
extern f32 ring_cover_slide_distance;
extern f32 ring_cover_slide_accel;
extern s32 ring_cover_swing_limit_second;
extern s32 ring_cover_swing_limit_third;
__asm__(".extern D_L03_001DEAC0, 4");
__asm__(".extern D_L03_001DEAB4, 4");
__asm__(".extern D_L03_001DEAB8, 4");
__asm__(".extern D_L03_001DEAB0, 4");

extern RingCoverSegmentMobyUs *ring_cover_segment_spawn(void *);
extern void ring_cover_sync_segments(struct Moby *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern f32 angle_add(f32, f32);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void moby_remove(void *);


/* Update of the ring's cover (class 0x1C4F): creates four segments and follows the ring; once
   triggered it opens them one at a time, three by swinging and the last by sliding out, then
   removes them. */
void ring_cover_update(void *moby_ptr) {
    struct Moby *moby = moby_ptr;
    RingCoverUpdateView *vars;
    RingCoverSegmentMobyUs **segment;
    vu0_v4 tmp;
    s32 n;
    s32 m;

    vars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        for (n = 0; n < 4; n++) {
            vars->u.w10[n] = 0;
            vars->p[n] = ring_cover_segment_spawn(moby);
            if (vars->p[n] != 0) vars->p[n]->bangles = 1 << n;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby->parent != 0 && moby->parent->oclass == 0x1AE0) {
            moby->rotation.x = ((RingCoverUpdateVarsUnk20 *)((RingCoverUpdateVars *)vars)->unk_20)->rotation_x;
            mat3_from_euler_vu0(moby->matrix, &moby->rotation);
            ring_cover_sync_segments(moby);
        }
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if ((f32)ring_cover_swing_limit_first <= vars->u.f.f10) {
            vars->p[0]->bangles = 0;
            moby_set_state(moby, 3, -1);
        } else if (vars->p[0] != 0) {
            ring_cover_sync_segments(moby);
            vars->u.f.f10 = vars->u.f.f10 + ring_cover_swing_step;
            vars->p[0]->angle = angle_add(moby->rotation.x, vars->u.f.f10 * 0.017453292f);
            mat3_from_euler_vu0((u8 *)vars->p[0] + 0xC0, (u8 *)vars->p[0] + 0xF0);
        }
        break;
    case 3:
        if ((f32)ring_cover_swing_limit_second <= vars->u.f.f14) {
            vars->p[1]->bangles = 0;
            moby_set_state(moby, 4, -1);
        } else if (vars->p[1] != 0) {
            ring_cover_sync_segments(moby);
            vars->u.f.f14 = vars->u.f.f14 + ring_cover_swing_step;
            vars->p[1]->angle = angle_add(moby->rotation.x, vars->u.f.f14 * 0.017453292f);
            mat3_from_euler_vu0((u8 *)vars->p[1] + 0xC0, (u8 *)vars->p[1] + 0xF0);
        }
        break;
    case 4:
        ring_cover_sync_segments(moby);
        if ((f32)ring_cover_swing_limit_third <= vars->u.f.f18) {
            vars->p[2]->bangles = 0;
            moby_set_state(moby, 5, -1);
        } else if (vars->p[2] != 0) {
            ring_cover_sync_segments(moby);
            vars->u.f.f18 = vars->u.f.f18 + ring_cover_swing_step;
            vars->p[2]->angle = angle_add(moby->rotation.x, vars->u.f.f18 * 0.017453292f);
            mat3_from_euler_vu0((u8 *)vars->p[2] + 0xC0, (u8 *)vars->p[2] + 0xF0);
        }
        break;
    case 5:
        if (ring_cover_slide_distance <= vec_distance((u8 *)vars->p[3] + 0x10, &moby->position)) {
            moby_set_state(moby, 6, -1);
        } else if (vars->p[3] != 0) {
            vars->u.f.f1C = vars->u.f.f1C + ring_cover_slide_accel * 0.020000001f;
            vec_set_length(&tmp, (u8 *)vars->p[3] + 0xD0, vars->u.f.f1C);
            vec_add_ba((u8 *)vars->p[3] + 0x10, &moby->position, &tmp);
        }
        break;
    case 6:
        segment = vars->p;
        for (m = 3; m >= 0; m--) {
            if (*segment != 0) moby_remove(*segment);
            segment++;
        }
        break;
    }
}
/* localdecomp:end func_L03_003B99B8 */

/* localdecomp:start func_L03_003B9D08 */


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} RingCoverUpdateSegments;


/* Moves the four cover segments to the moby's position and x rotation. */
void ring_cover_sync_segments(struct Moby *moby) {
    u8 **segments = moby->pvar;
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (*segments != 0) {
            ((struct RingCoverSyncSegments *)*segments)->rotation_x = moby->rotation.x;
            ((RingCoverUpdateSegments *)(*segments))->unk_10 = *(vu0_q *)&moby->position;
            mat3_from_euler_vu0(*segments + 192, *segments + 240);
        }
        segments++;
    }
}
/* localdecomp:end func_L03_003B9D08 */
