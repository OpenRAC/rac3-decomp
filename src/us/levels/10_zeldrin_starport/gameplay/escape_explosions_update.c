#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L10_003BABB8. */
/* localdecomp:start func_L10_003B8A88 */
typedef struct {
    s32 period;
    f32 strength;
    s32 chance;
    s32 timer;
    s32 count;
    s32 dist;
} EmitterVars;
extern u8 story_flags_us[];
extern u8 D_L10_001E1BC0_003B8A88[];
extern void func_00388BD0(void *, void *);
extern void moby_set_state(u8 *, s32, s32);
extern s32 func_00388398(s32 *);
extern s32 func_0037E208(s32, s32);
extern s32 point_in_front_of_plane(void *, void *, void *);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern void *func_L01_0032FE90(vu0_q *, s32, s32, s32, s32, s32, s16, s16, f32, f32, f32, f32,
                               s16, s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern void vec_random_direction_length(f32 *out, f32 low, f32 high);
extern s32 func_003894A0(s32, s32, f32);
extern u8 *particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);

void escape_explosions_update_us(u8 *m) {
    EmitterVars *v = *(EmitterVars **)(m + 0x68);
    vu0_v4 p;
    vu0_v4 r;
    vu0_v4 q;
    s32 i;
    s16 a;
    s16 b;
    s16 c;
    f32 f;
    s32 col;

    if (story_flags_us[2] == 0 || story_flags_us[0x7A] != 0) {
        return;
    }
    switch (m[0x20]) {
    case 0:
        func_00388BD0(m + 0xC0, m + 0xF0);
        moby_set_state(m, 1, -1);
        /* Fall through to the active emitter. */
    case 1:
        if (func_00388398(&v->timer) == 0) {
            return;
        }
        v->timer = func_0037E208(v->period >> 1, v->period << 1);
        if (point_in_front_of_plane(m + 0x10, D_L10_001E1BC0_003B8A88, D_L10_001E1BC0_003B8A88 + 0x20) == 0) {
            return;
        }
        if (func_0037E1D8(v->chance - 1) == 0) {
            f = v->strength * func_0037E250(0.5f, 2.0f);
            a = func_0037E1D8(2);
            b = func_0037E1D8(2);
            c = func_0037E1D8(2);
            func_L01_0032FE90((vu0_q *)(m + 0x10), 1, 5, 5, 5, 5, 0x14, 1, f, 0.0f, 0.0f, 0.0f,
                              0, a, b, c, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_0039FE80(1, 0, m);
        } else {
            func_0039FE80(0, 0, m);
        }
        for (i = 0; i < v->count; i++) {
            func_00388830(&p, m + 0xC0, -((f32)v->dist * 0.016666668f));
            vec_random_direction_length(&q.x, 0.0f, (f32)v->dist * 0.65f * 0.016666668f);
            vec_add_ab(&p, &p, &q);
            p.w = v->strength * func_0037E250(0.1f, 0.4f);
            qzero(&r);
            r.z = -(func_0037E250(9.8f, 19.6f) * 0.00027777778f) * 150.0f;
            vec_add_ab(&r, &r, &p);
            col = func_003894A0(0x804080FF, 0x80F02050, func_0037E250(0.0f, 1.0f));
            particle_spawn_three_phase(m + 0x10, &p, &r, col, col & 0xFFFFFF, 5, 0x64, 0x32, 0x1003C);
        }
        break;
    }
}
/* localdecomp:end func_L10_003B8A88 */
