#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_00332920 (src/levels/shared/L23_00332920.c) */
/* localdecomp:start func_L23_00332138 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} TriggeredRiserMobyClass;
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x40];
    vu0_q v70;
    union {
        vu0_q q;
        f32 f[4];
    } v80;
    s32 w90;
    s32 w94;
    s32 w98;
    s32 w9C;
    s32 wA0;
} S_00332920;
typedef struct {
    u8 pad0[0x10];
    vu0_q v10;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    TriggeredRiserMobyClass *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    S_00332920 *p68;
    u8 pad6C[0x84];
    u8 bF0[1];
} TriggeredRiserMoby;

__asm__(".extern D_L23_001DCCB4, 4");
__asm__(".extern D_L23_001DCCB8, 4");
extern f32 triggered_riser_ground_offset_us;
extern f32 triggered_riser_extra_ground_offset_us;
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 sound_slots_base_us[];
extern s32 moby_is_triggered(void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_0039FB08(s32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_00388398(void *);
extern void func_003BF838(void *, void *, void *, void *);

void triggered_riser_update(TriggeredRiserMoby *a) {
    S_00332920 *s;
    vu0_q old[1];
    vu0_q delta[1];
    vu0_q *pos;
    f32 r;
    f32 k;

    pos = &a->v10;
    s = a->p68;
    old[0] = *pos;
    if (a->b21 != 0xFF) {
        s->w98 = moby_is_triggered(a);
    }
    switch (a->b20) {
    case 0:
        s->w9C = -1;
        s->v70 = a->v10;
        s->v80.q = a->v10;
        r = func_003BE7F0(pos, 0, 0, 0.5f);
        s->v80.f[2] = r + triggered_riser_ground_offset_us * a->f2C / a->w24->f24;
        if (level_current_us == 0x17) {
            s->v80.f[2] = s->v80.f[2] + triggered_riser_extra_ground_offset_us;
        }
        s->w98 = s->w90;
        s->w94 = (s32)((f32)s->w94 * 60.0f);
        if (s->w98 != 0) {
            a->v10 = s->v70;
            s->wA0 = s->w94;
        } else {
            a->v10 = s->v80.q;
            s->wA0 = 0;
        }
        moby_set_state(a, 1, -1);
        break;
    case 1:
        if (s->w98 != 0 && s->wA0 < s->w94) {
            moby_set_state(a, 2, -1);
        } else if (s->w98 == 0 && s->wA0 > 0) {
            moby_set_state(a, 3, -1);
        }
        break;
    case 2: {
        s32 id = s->w9C;
        u8 *e;
        if (id == -1 || (e = sound_slots_base_us + (id << 7), *(void **)(e + 0xDC) != a) || e[0xD0] == 0) {
            s->w9C = func_0039FE80(0, 4, a);
        }
        s->wA0 = s->wA0 + 1;
        k = (f32)s->wA0 / (f32)s->w94;
        vec_sub_ab(delta, &s->v70, &s->v80);
        func_003886E8(delta, delta, k);
        vec_add_ba(&a->v10, delta, &s->v80);
        if (s->w98 == 0) {
            moby_set_state(a, 3, -1);
        } else if (s->wA0 >= s->w94) {
            s32 id2;
            u8 *e2;
            s->wA0 = s->w94;
            id2 = s->w9C;
            if (id2 != -1) {
                e2 = sound_slots_base_us + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == a && e2[0xD0] != 0) {
                    func_0039FB08(id2);
                }
            }
            s->w9C = -1;
            func_0039FE80(1, 0, a);
            moby_set_state(a, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id = s->w9C;
        u8 *e;
        if (id == -1 || (e = sound_slots_base_us + (id << 7), *(void **)(e + 0xDC) != a) || e[0xD0] == 0) {
            s->w9C = func_0039FE80(0, 4, a);
        }
        func_00388398(&s->wA0);
        k = (f32)s->wA0 / (f32)s->w94;
        vec_sub_ab(delta, &s->v70, &s->v80);
        func_003886E8(delta, delta, k);
        vec_add_ba(&a->v10, delta, &s->v80);
        if (s->w98 != 0) {
            moby_set_state(a, 2, -1);
        } else if (s->wA0 <= 0) {
            s32 id2;
            u8 *e2;
            s->wA0 = 0;
            id2 = s->w9C;
            if (id2 != -1) {
                e2 = sound_slots_base_us + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == a && e2[0xD0] != 0) {
                    func_0039FB08(id2);
                }
            }
            s->w9C = -1;
            func_0039FE80(1, 0, a);
            moby_set_state(a, 1, -1);
        }
        break;
    }
    }
    vec_sub_ba(delta, &a->v10, old);
    func_003BF838(s->b30, delta, a->bF0, a->bF0);
}
/* localdecomp:end func_L23_00332138 */
