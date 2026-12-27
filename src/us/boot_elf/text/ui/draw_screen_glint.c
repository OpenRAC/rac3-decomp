#include "common.h"
#include "names/us/boot_elf.h"
#include "vu0.h"

/*
 * NTSC-U version of `draw_screen_glint`: the 30..120 frame delay is used as is, not scaled by 5/6
 * for 50 Hz.
 */
/* localdecomp:start func_U_00388610 */
typedef struct { vu0_v4 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } GlintPacket;
typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 unk_2C[8];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ s32 unk_3C;
} GlintDisplay;
__asm__(".extern D_U_001D59B0, 4");
__asm__(".extern D_U_001D59B4, 4");
__asm__(".extern D_U_001D59B8, 4");
__asm__(".extern D_U_001D59BC, 4");
__asm__(".extern D_U_001D5948, 4");
__asm__(".extern D_U_001D5958, 4");
extern f32 D_U_001D59B0, D_U_001D59B4, D_U_001D59BC;
extern s32 D_U_001D59B8;
extern f32 D_U_001D5948;
extern f32 D_U_001D594C;
extern f32 D_U_001D5950;
extern f32 D_U_001D5954;
extern f32 D_U_001D5958;
extern f32 D_U_001D595C;
extern f32 D_U_001D5960;
extern f32 D_U_001D5964;
extern vu0_v4 camera_view_slots_us;
extern s32 timer_tick(void *);
extern void math_lerp_vec4(vu0_v4 *, vu0_v4, vu0_v4, f32);
extern void vec3_cross(vu0_v4 *, vu0_v4, vu0_v4);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(s32 a, s32 b, f32 x);
extern f32 lerp(f32, f32, f32);
extern void fx_quad_draw();
extern s32 rand_int(s32, s32);
static __inline__ void vaddA_00388610(vu0_v4 *d, vu0_v4 *a, vu0_v4 *b) {
    vu0_q x, y;
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*a));
    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*b));
    __asm__("vadd.xyz %0, %0, %1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(*d) : "j"(x));
}
/* Draws a textured band across the surface spanned by the four corners, lifted slightly towards
   the camera, and slides it along by the object's speed; probably a glint sweeping over a screen.
   When the band reaches the end it wraps around and waits a random delay, and nothing is drawn
   while that timer runs. */
void draw_screen_glint_boot_us(GlintDisplay *o, vu0_v4 *v, long tex) {
    GlintPacket s;
    vu0_v4 a, b;
    vu0_q x0, x1, x2, x3, y0, y2;
    f32 sc, dot;
    if (timer_tick(&o->unk_3C) == 0) return;
    s.c = 0xFF9000000260UL;
    s.tex = tex;
    s.a = 5;
    s.d = 0x8000000044UL;
    s.rgba[0] = s.rgba[1] = s.rgba[2] = s.rgba[3] = D_U_001D59B8;
    a = v[0];
    b = v[1];
    math_lerp_vec4(&s.pos[0], a, b, o->unk_38 - D_U_001D59B0);
    a = v[0];
    b = v[1];
    math_lerp_vec4(&s.pos[1], a, b, o->unk_38 + D_U_001D59B0);
    a = v[2];
    b = v[3];
    math_lerp_vec4(&s.pos[2], a, b, o->unk_38 - D_U_001D59B0);
    a = v[2];
    b = v[3];
    math_lerp_vec4(&s.pos[3], a, b, o->unk_38 + D_U_001D59B0);
    {
    vu0_v4 n;
    vu0_v4 d;
    __asm__("lqc2 %0, %1" : "=j"(x0) : "m"(v[1]));
    __asm__("lqc2 %0, %1" : "=j"(x1) : "m"(v[0]));
    __asm__("lqc2 %0, %1" : "=j"(x2) : "m"(v[2]));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(y0) : "j"(x0), "j"(x1));
    __asm__("lqc2 %0, %1" : "=j"(x3) : "m"(v[0]));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(y2) : "j"(x2), "j"(x3));
    __asm__("sqc2 %1, %0" : "=m"(a) : "j"(y0));
    __asm__("sqc2 %1, %0" : "=m"(b) : "j"(y2));
    vec3_cross(&n, a, b);
    __asm__("lqc2 %0, %1" : "=j"(x0) : "m"(v[0]));
    __asm__("lqc2 %0, %1" : "=j"(x1) : "m"(camera_view_slots_us));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(x1) : "j"(x1), "j"(x0));
    __asm__("sqc2 %1, %0" : "=m"(d) : "j"(x1));
    dot = vec3_dot(&n, &d);
    sc = D_U_001D59BC;
    if (!(0.0f < dot)) sc = -sc;
    vec_set_length((s32)&n, (s32)&n, sc);
    vaddA_00388610(&s.pos[0], &s.pos[0], &n);
    vaddA_00388610(&s.pos[1], &s.pos[1], &n);
    vaddA_00388610(&s.pos[2], &s.pos[2], &n);
    vaddA_00388610(&s.pos[3], &s.pos[3], &n);
    }
    s.uv[0][0] = o->unk_24 * D_U_001D5948 + 0.5f + D_U_001D59B4;
    s.uv[1][0] = o->unk_24 * D_U_001D594C + 0.5f + D_U_001D59B4;
    s.uv[2][0] = o->unk_24 * D_U_001D5950 + 0.5f - D_U_001D59B4;
    s.uv[3][0] = o->unk_24 * D_U_001D5954 + 0.5f - D_U_001D59B4;
    s.uv[0][1] = o->unk_28 * lerp(D_U_001D5958, D_U_001D595C, o->unk_38 - D_U_001D59B0) + 0.5f;
    s.uv[1][1] = o->unk_28 * lerp(D_U_001D595C, D_U_001D5958, o->unk_38 - D_U_001D59B0) + 0.5f;
    s.uv[2][1] = o->unk_28 * lerp(D_U_001D5960, D_U_001D5964, o->unk_38 - D_U_001D59B0) + 0.5f;
    s.uv[3][1] = o->unk_28 * lerp(D_U_001D5964, D_U_001D5960, o->unk_38 - D_U_001D59B0) + 0.5f;
    fx_quad_draw(&s, 0, 0);
    o->unk_38 += o->unk_34;
    if (0.0f < o->unk_34) {
        if (1.0f - D_U_001D59B0 <= o->unk_38) {
            o->unk_38 -= 1.0f;
            o->unk_3C = rand_int(0x1E, 0x78);
        }
        if (o->unk_38 < D_U_001D59B0) o->unk_38 = D_U_001D59B0;
    } else {
        if (o->unk_38 <= D_U_001D59B0) {
            o->unk_38 += 1.0f;
            o->unk_3C = rand_int(0x1E, 0x78);
        }
        if (1.0f - D_U_001D59B0 <= o->unk_38) o->unk_38 = 1.0f - D_U_001D59B0;
    }
}
/* localdecomp:end func_U_00388610 */
