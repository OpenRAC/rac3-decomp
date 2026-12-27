#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `phoenix_scene_exhaust_spawn`. Constants changed from PAL to NTSC-U: 0.026 ->
 * 0.0216667.
 */
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_L03_0040E6C8 */
extern CutscenePlayback phoenix_playing_scene_us;
extern SceneExhaustParams D_L03_001D6A90_0040E6C8 __attribute__((section(".sdata")));
__asm__(".extern D_L03_001D6A90_0040E6C8, 4");
extern s32 rand_below_us(s32);
extern void moby_joint_matrix_us(u8 *, s32, f32 *);
extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_jitter_us(f32 *, f32);
extern u8 *particle_spawn_smoke_puff(f32 *, f32 *, s32, s32, s32, s32, s32, s32);

/* Spawns a burst of smoke puff particles (particle_spawn_smoke_puff) at a moby joint's position,
 * with random size and colour; one large puff, one fading puff, and a few small ones. */
void phoenix_scene_exhaust_spawn_us(s32 idx, void *b) {
    f32 vb[4];
    f32 *v = vb;
    SceneExhaustParams a;
    SceneExhaustParams c;
    f32 q[4];
    f32 p[4];
    f32 x[4];
    f32 m[16];
    u8 *o;
    s32 r;
    s32 i;
    f32 sc;
    f32 fw;
    f32 fh;
    o = phoenix_playing_scene_us.actors[idx];
    *(vu0_q *)vb = *(vu0_q *)b;
    a = D_L03_001D6A90_0040E6C8;
    a.w = 300.0f;
    a.rgba = 0x40505570;
    a.end_rgba = 0x202020;
    a.life = 0x78;
    a.h = 200.0f;
    a.spin = 0.0216666665f;
    c = D_L03_001D6A90_0040E6C8;
    c.end_rgba = 0x20;
    c.rgba = 0x80102080;
    c.life = 0x19;
    c.w = 200.0f;
    c.spin = 0.0216666665f;
    c.n = 2;
    c.h = 100.0f;
    r = rand_below_us(100);
    moby_joint_matrix_us(o, 1, m);
    sc = vec_length_us(m);
    vec_scale_us(x, x, sc);
    vec4_transform_us(x, v, m);
    vec_add_ab(p, x, m + 12);
    qzero(q);
    vec_jitter_us(q, a.spin);
    fh = sc * a.h + (f32)r;
    fw = sc * a.w + (f32)r;
    particle_spawn_smoke_puff(p, q, a.rgba, a.end_rgba, (s32)(sc * (f32)a.life), (s32)fh, (s32)fw, rand_below_us(2));
    particle_spawn_smoke_puff(p, q, c.rgba, c.end_rgba, (s32)(sc * 0.5f * (f32)a.life), (s32)fh, (s32)fw, 0);
    for (i = 0; i < c.n; i++) {
        qzero(q);
        vec4_transform_us(x, v, m);
        vec_add_ab(p, x, m + 12);
        r = rand_below_us(0x32);
        vec_jitter_us(q, a.spin);
        c.rgba = ((rand_below_us(100) + 0x3C) << 8) | 0xFF1400FF;
        fh = sc * c.h + (f32)r;
        fw = sc * c.w + (f32)r;
        particle_spawn_smoke_puff(p, q, c.rgba, c.end_rgba, (s32)(sc * (f32)c.life - sc * 0.5f * (f32)rand_below_us(c.life)), (s32)fh, (s32)fw, 1);
    }
}
/* localdecomp:end func_L03_0040E6C8 */
