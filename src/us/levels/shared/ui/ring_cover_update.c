#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L03_003B99B8 (src/levels/shared/L03_003B99B8.c): frame step 0.02f -> 1/60.0f, data 0x40 higher */
/* localdecomp:start func_L03_003B7D18 */
typedef struct {
    u8 pad0[0x7C];
    s16 h7C;
    u8 pad7E[0xF0 - 0x7E];
    f32 fF0;
} RingCoverSegmentMobyUs;

typedef struct {
    RingCoverSegmentMobyUs *p[4];
    union { s32 w10[4]; struct { f32 f10; f32 f14; f32 f18; f32 f1C; } f; } u;
} St_003B7D18;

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
extern void ring_cover_sync_segments(u8 *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_00388BD0(u8 *, u8 *);
extern f32 func_00389380(f32, f32);
extern f32 func_003887C8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_003BD360(void *);

void ring_cover_update_us(void *self) {
    u8 *o = self;
    St_003B7D18 *st;
    RingCoverSegmentMobyUs **pp;
    vu0_v4 tmp;
    s32 n;
    s32 m;

    st = *(St_003B7D18 **)(o + 0x68);
    switch (o[0x20]) {
    case 0:
        o[0x30] = 0xFF;
        for (n = 0; n < 4; n++) {
            st->u.w10[n] = 0;
            st->p[n] = ring_cover_segment_spawn(o);
            if (st->p[n] != 0) st->p[n]->h7C = 1 << n;
        }
        moby_set_state(o, 1, -1);
        break;
    case 1:
        if (*(u8 **)(o + 0xB8) != 0 && *(s16 *)(*(u8 **)(o + 0xB8) + 0xAA) == 0x1AE0) {
            *(f32 *)(o + 0xF0) = *(f32 *)(*(u8 **)((u8 *)st + 0x20) + 0xF0);
            func_00388BD0(o + 0xC0, o + 0xF0);
            ring_cover_sync_segments(o);
        }
        if (moby_is_triggered(o) != 0) {
            moby_set_state(o, 2, -1);
        }
        break;
    case 2:
        if ((f32)ring_cover_swing_angle_0_us <= st->u.f.f10) {
            st->p[0]->h7C = 0;
            moby_set_state(o, 3, -1);
        } else if (st->p[0] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f10 = st->u.f.f10 + ring_cover_swing_step_us;
            st->p[0]->fF0 = func_00389380(*(f32 *)(o + 0xF0), st->u.f.f10 * 0.017453292f);
            func_00388BD0((u8 *)st->p[0] + 0xC0, (u8 *)st->p[0] + 0xF0);
        }
        break;
    case 3:
        if ((f32)ring_cover_swing_angle_1_us <= st->u.f.f14) {
            st->p[1]->h7C = 0;
            moby_set_state(o, 4, -1);
        } else if (st->p[1] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f14 = st->u.f.f14 + ring_cover_swing_step_us;
            st->p[1]->fF0 = func_00389380(*(f32 *)(o + 0xF0), st->u.f.f14 * 0.017453292f);
            func_00388BD0((u8 *)st->p[1] + 0xC0, (u8 *)st->p[1] + 0xF0);
        }
        break;
    case 4:
        ring_cover_sync_segments(o);
        if ((f32)ring_cover_swing_angle_2_us <= st->u.f.f18) {
            st->p[2]->h7C = 0;
            moby_set_state(o, 5, -1);
        } else if (st->p[2] != 0) {
            ring_cover_sync_segments(o);
            st->u.f.f18 = st->u.f.f18 + ring_cover_swing_step_us;
            st->p[2]->fF0 = func_00389380(*(f32 *)(o + 0xF0), st->u.f.f18 * 0.017453292f);
            func_00388BD0((u8 *)st->p[2] + 0xC0, (u8 *)st->p[2] + 0xF0);
        }
        break;
    case 5:
        if (ring_cover_slide_distance_us <= func_003887C8((u8 *)st->p[3] + 0x10, o + 0x10)) {
            moby_set_state(o, 6, -1);
        } else if (st->p[3] != 0) {
            st->u.f.f1C = st->u.f.f1C + ring_cover_slide_speed_us * 0.016666668f;
            func_00388830(&tmp, (u8 *)st->p[3] + 0xD0, st->u.f.f1C);
            vec_add_ba((u8 *)st->p[3] + 0x10, o + 0x10, &tmp);
        }
        break;
    case 6:
        pp = st->p;
        for (m = 3; m >= 0; m--) {
            if (*pp != 0) func_003BD360(*pp);
            pp++;
        }
        break;
    }
}
/* localdecomp:end func_L03_003B7D18 */
