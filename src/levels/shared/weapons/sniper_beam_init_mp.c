#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00551F68 */
#include "vu0.h"

typedef int u128_00551F68 __attribute__((mode(TI)));

typedef struct {
    u128_00551F68 v0;
    vu0_v4 v10;
    u128_00551F68 v20;
    u128_00551F68 v30;
    u8 v40[0x10];
    s16 h50;
    s16 h52;
    s32 i54;
    s32 i58;
    f32 f5C;
} E_00551F68;

extern u8 sniper_beams_mp[];
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Sets up the beam of a new shot in its trail slot: head at the shot's position, tail one
   velocity step ahead, its axes from the flight direction and a timer of 33 ticks. */
void sniper_beam_init_mp(u8 *moby) {
    u8 *shot = *(u8 **)(moby + 0x68);
    E_00551F68 *beam = (E_00551F68 *)sniper_beams_mp + shot[0x3A];
    vu0_v4 forward;
    vu0_v4 up;
    vu0_v4 side;
    s32 count;

    vec_set_length(&forward, shot, 1.0f);
    *(u128_00551F68 *)&up = 0;
    up.z = 1.0f;
    up.w = 1.0f;
    vec3_cross(&side, &forward, &up);
    vec_set_length(&side, &side, 1.0f);
    vec3_cross(beam->v40, &side, &forward);
    beam->v30 = *(u128_00551F68 *)&forward;
    beam->v0 = *(u128_00551F68 *)(moby + 0x10);
    vec_add_ab(&beam->v10, moby + 0x10, shot);
    beam->v20 = *(u128_00551F68 *)&beam->v10;
    count = 0x21;
    beam->h50 = 1;
    beam->h52 = count;
    beam->f5C = 1.0f / count;
    beam->i58 = 0;
    beam->i54 = 0;
}
/* localdecomp:end func_L39_00551F68 */

/* localdecomp:start func_L39_00552070 */
typedef int Q_552070 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_552070;
extern u8 sniper_beams_mp[];
extern s32 timer_tick_short(void *);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);

/* Advances the beam of the shot: moves its head and tail along the flight direction by the
   distance the shot has covered, scrolls its textures and ticks its timer. Returns 0 once the
   beam is over, else 1. */
s32 sniper_beam_update_mp(u8 *moby) {
    V4_552070 step;
    u8 *shot = *(u8 **)(moby + 0x68);
    u8 *beam = sniper_beams_mp + shot[0x3A] * 0x60;
    f32 travelled;
    f32 tail_step;
    Q_552070 x, y;

    if (*(s16 *)(beam + 0x50) == 0) {
        return 0;
    }
    if (timer_tick_short(beam + 0x52) != 0) {
        *(s16 *)(beam + 0x50) = 0;
        return 0;
    }
    *(Q_552070 *)(beam + 0x20) = *(Q_552070 *)(moby + 0x10);
    travelled = vec_distance(beam, beam + 0x20);
    tail_step = vec_distance(beam, beam + 0x10);
    if (travelled < tail_step) {
        *(Q_552070 *)(beam + 0x10) = *(Q_552070 *)(moby + 0x10);
        tail_step = 0.0f;
    } else {
        tail_step = travelled - tail_step;
    }
    *(f32 *)(beam + 0x54) += 0.05f;
    if (*(f32 *)(beam + 0x54) >= 4.0f) {
        *(f32 *)(beam + 0x54) -= 4.0f;
    }
    *(f32 *)(beam + 0x58) += 0.075f;
    if (*(f32 *)(beam + 0x58) >= 4.0f) {
        *(f32 *)(beam + 0x58) -= 4.0f;
    }
    vec_set_length(&step, shot, 0.32000002f);
    clamp_vector_length(&step, &step, travelled);
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_552070 *)(beam + 0)));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_552070 *)(beam + 0)) : "j"(x));
    clamp_vector_length(&step, &step, tail_step);
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_552070 *)(beam + 16)));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*(V4_552070 *)(beam + 16)) : "j"(x));
    return 1;
}
/* localdecomp:end func_L39_00552070 */

/* localdecomp:start func_L39_005521F8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_5521F8;
typedef int Q_5521F8 __attribute__((mode(TI)));

typedef struct {
    V4_5521F8 v[4];
    u32 col[4];
    f32 uv[4][2];
    u8 pad70[0x20];
} SniperBeamQuad;

typedef struct {
    V4_5521F8 v[3];
    V4_5521F8 axis0;
    V4_5521F8 axis2;
    s16 active;
    s16 timer;
    f32 scroll0;
    f32 scroll1;
    f32 scale;
} SniperBeam;

extern u8 sniper_beams_mp[];
extern V4_5521F8 sniper_beam_ring_points_mp[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void fx_quad_draw(void *, s32, s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Draws the shot's beam: a textured tube of 20 sides through its three points, then a wide and a
   thin camera-facing strip along them, all fading with the beam's timer. */
void sniper_beam_draw_mp(void *moby) {
    SniperBeamQuad quad;
    V4_5521F8 basis[4];
    V4_5521F8 rings[3][20];
    V4_5521F8 tmp;
    V4_5521F8 side;
    u8 *shot;
    SniperBeam *beam;
    s32 i;
    s32 j;
    s32 n;
    s32 back0;
    s32 back1;
    u32 color;
    u32 c;
    u32 c2;
    f32 fade;
    f32 t;
    f32 u0;
    f32 u1;
    f32 base;

    shot = *(u8 **)((u8 *)moby + 0x68);
    beam = (SniperBeam *)sniper_beams_mp + shot[0x3A];
    fx_quad_setup(&quad, 0x15, 0, 0x80);
    if (beam->active == 0) {
        return;
    }
    *(Q_5521F8 *)&basis[0] = *(Q_5521F8 *)&beam->axis0;
    *(Q_5521F8 *)&basis[2] = *(Q_5521F8 *)&beam->axis2;
    c = 0x804020;
    vec3_cross(&basis[1], &basis[0], &basis[2]);
    fade = (f32)beam->timer * beam->scale;
    color = ((s32)(fade * 64.0f) << 24) | c;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    for (i = 0; i < 3; i++) {
        *(Q_5521F8 *)&basis[3] = *(Q_5521F8 *)&beam->v[i];
        for (j = 0; j < 20; j++) {
            vec_scale(&tmp, &sniper_beam_ring_points_mp[j], 0.12f);
            vec4_transform(&rings[i][j], &tmp, basis);
        }
    }

    u0 = beam->scroll0;
    u1 = u0 + 4.0f;
    c = 0x804020;
    for (j = 1; j < 3; j++) {
        t = 0.0f;
        for (i = 0; i < 20; i++) {
            n = (i + 1) % 20;
            /* byte offsets of points i and n of the previous ring, from ring j */
            back0 = i * sizeof(V4_5521F8) - sizeof(rings[0]);
            back1 = n * sizeof(V4_5521F8) - sizeof(rings[0]);
            *(Q_5521F8 *)&quad.v[0] = *(Q_5521F8 *)&rings[j][i];
            *(Q_5521F8 *)&quad.v[1] = *(Q_5521F8 *)&rings[j][n];
            *(Q_5521F8 *)&quad.v[2] = *(Q_5521F8 *)((u8 *)rings[j] + back0);
            *(Q_5521F8 *)&quad.v[3] = *(Q_5521F8 *)((u8 *)rings[j] + back1);
            quad.col[2] = c;
            quad.col[3] = c;
            quad.uv[0][0] = u0;
            quad.uv[0][1] = t;
            quad.uv[1][0] = u0;
            quad.uv[1][1] = t + 0.05f;
            quad.uv[2][0] = u1;
            quad.uv[2][1] = t;
            quad.uv[3][0] = u1;
            quad.uv[3][1] = t + 0.05f;
            t += 0.05f;
            fx_quad_draw(&quad, 0, 0);
        }
        c = color;
    }

    fx_quad_setup(&quad, 0xE, 1, 0x80);
    c2 = 0x804020;
    color = ((s32)(fade * 80.0f) << 24) | c2;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][1] = 1.0f;
    quad.uv[3][0] = 0.5f;
    quad.uv[2][0] = 0.5f;
    vec_sub_ba(&tmp, *(u8 **)(shot + 0x3C) + 0x23A0, &beam->v[0]);
    vec3_cross(&basis[1], &basis[0], &tmp);
    vec_set_length(&side, &basis[1], 1.0f);
    for (j = 0; j < 2; j++) {
        V4_5521F8 *a = &beam->v[j];
        V4_5521F8 *b = &beam->v[j + 1];
        vec_add_ba(&quad.v[0], b, &side);
        vec_sub_ab(&quad.v[1], b, &side);
        vec_add_ab(&quad.v[2], a, &side);
        vec_sub_ab(&quad.v[3], a, &side);
        quad.col[2] = c2;
        quad.col[3] = c2;
        fx_quad_draw(&quad, 0, 0);
        c2 = color;
        quad.uv[1][0] = quad.uv[2][0];
        quad.uv[0][0] = quad.uv[2][0];
        quad.uv[3][0] = 3.0f;
        quad.uv[2][0] = 3.0f;
    }

    fx_quad_setup(&quad, 0x17, 1, 0x80);
    c2 = 0x804020;
    color = ((s32)(fade * 255.0f) << 24) | c2;
    base = beam->scroll1;
    quad.col[3] = color;
    quad.col[2] = color;
    quad.col[1] = color;
    quad.col[0] = color;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = base + 0.5f;
    quad.uv[3][1] = 1.0f;
    quad.uv[2][0] = base + 0.5f;
    c2 = 0x7F7F7F;
    vec_set_length(&side, &basis[1], 0.1f);
    for (j = 0; j < 2; j++) {
        V4_5521F8 *a = &beam->v[j];
        V4_5521F8 *b = &beam->v[j + 1];
        vec_add_ba(&quad.v[0], b, &side);
        vec_sub_ab(&quad.v[1], b, &side);
        vec_add_ab(&quad.v[2], a, &side);
        vec_sub_ab(&quad.v[3], a, &side);
        quad.col[2] = c2;
        quad.col[3] = c2;
        fx_quad_draw(&quad, 0, 0);
        c2 = color;
        quad.uv[1][0] = quad.uv[2][0];
        quad.uv[0][0] = quad.uv[2][0];
        quad.uv[3][0] = base + 3.0f;
        quad.uv[2][0] = base + 3.0f;
    }
}
/* localdecomp:end func_L39_005521F8 */
