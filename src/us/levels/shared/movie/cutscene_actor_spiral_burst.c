#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L07_00421C50 */
#include "vu0.h"

typedef struct {
    /* 0x000 */ u8 pad0[0x34];
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 pad38[0x1A0 - 0x38];
    /* 0x1A0 */ u8 *unk_1A0[1];
} PlayingSceneFrameView;

extern PlayingSceneFrameView D_L07_001E6200_00421C50;
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern void *particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);

/* On one cutscene frame (given as a 60 Hz count, converted to 50 Hz) bursts particles around
   scene moby number actor and winds a spiral of them down around it. */
void cutscene_actor_spiral_burst_us(s32 a0, s32 a1) {
    vu0_v4 p;
    vu0_v4 s;
    vu0_v4 b;
    u8 *m;
    s32 i;
    f32 r;
    f32 f;
    f32 a;

    if (D_L07_001E6200_00421C50.unk_34 == a0) {
        m = D_L07_001E6200_00421C50.unk_1A0[a1];
        qzero(&b);
        b.z = 0.6f;
        vec_add_ab(&b, m + 0x10, &b);
        r = 0.1f;
        for (i = 0; i < 8; i++) {
            p = b;
            vec_jitter_us(&p, 0.6f);
            qzero(&s);
            s.z = rand_range_us(0.0f, 0.008333334f);
            particle_spawn_drift(&p, &s, 0x60008060, rand_range_us(1.5f, 2.5f), 100, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
        qzero(&b);
        b.z = 0.90000004f;
        vec_add_ab(&b, m + 0x10, &b);
        for (i = 0; i < 720; i += 10) {
            f = (f32)i;
            p = b;
            a = f * DEG_TO_RAD(1.0f);
            p.x += r * fast_cos_us(a);
            p.y += r * fast_sin_us(a);
            p.z -= f * 0.003f;
            r += 0.015f;
            qzero(&s);
            s.z = 0.021666666f;
            particle_spawn_drift(&p, &s, 0x50008030, rand_range_us(0.2f, 0.5f), 100, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
}
/* localdecomp:end func_L07_00421C50 */
