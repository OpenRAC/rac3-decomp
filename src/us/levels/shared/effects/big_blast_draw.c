#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_0034ACD8 (src/levels/shared/L01_00348620.c). */
#include "common.h"

typedef struct {
    char pad0[0x10];
    char pos[0x2];
    s16 active;
    char pad14[0x18 - 0x14];
    f32 unk18;
    f32 unk1C;
    char pad20[0x40 - 0x20];
} Entry;
typedef struct {
    char pad0[0x1A];
    s16 unk1A;
} Vars;
typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;
typedef struct {
    s32 unk0;
    s32 offset;
} Info;
typedef struct {
    u8 pad0[24];
    s32 x18;
    u8 pad1[20];
} S_27F600;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    u8 f10[16];
} ShockDrawTarget;
typedef struct {
    u8 pad0[24];
    ShockDrawTarget *src;
    u8 pad1C[20];
} ShockDrawSlot;
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} ShockArcTip;
typedef struct {
    u8 pad0[48];
    ShockArcTip sub;
} Entry_0034CC80;
typedef int s128 __attribute__((mode(TI)));

#include "vu0.h"
typedef struct { vu0_q a, b; vu0_v4 c; vu0_q d, e; s16 active, timer; f32 u, v, inv; } Row_00348A98;
extern s32 hero_state_us[];
extern s32 level_custom_gravity_us;
extern s32 flux_ribbon_core_start_color_us;
#include "vu0.h"
typedef struct { vu0_q a,b; vu0_v4 c; vu0_q d,e; s16 active,timer; f32 u,v; s32 tail; } Row_00348C88;
extern f32 flux_trail_angle_step_us __attribute__((section(".sdata")));
extern f32 flux_tube_ring_v_step __attribute__((section(".sdata")));
extern f32 flux_ribbon_glow_start_color_us __attribute__((section(".sdata")));
typedef struct {
    f32 pos[4];
    s16 life;
    s16 active;
    f32 per_tick;
    f32 roll;
    f32 spin;
    f32 size_a;
    f32 grow_a;
    f32 size_b;
    f32 grow_b;
    s32 age;
    f32 swing;
    f32 x38;
    u8 pad3C[4];
} FluxTrailSprite;
extern s32 flux_tube_ring_radius;
extern s32 flux_tube_ring_scroll_speed_us;
extern f32 flux_tube_ring_rgb_us;
extern f32 flux_tube_ring_first_color_us;
extern f32 flux_sprite_start_size_min;
extern f32 flux_sprite_start_size_max;
extern f32 flux_sprite_end_size_min;
extern f32 flux_tube_ribbon_width;
extern f32 flux_tube_outer_first_color_us;
extern f32 flux_tube_outer_rgb_us;
extern f32 flux_tube_outer_alpha;
extern f32 flux_tube_glow_scroll_speed_us;
extern char *func_L01_00457480(s32, s32);
extern Info *func_L01_004574B0(s32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_00382538(void);
extern f32 fe_func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern char *func_L01_00457480(s32, s32);
extern Info *func_L01_004574B0(s32, s32);
extern s32 func_003883C8(void *);
extern f32 fe_func_0038DAB8(f32, f32);
#include "vu0.h"
extern s32 flux_tube_outer_width;
extern f32 D_L01_001DD3B8;
extern s32 flux_tube_ribbon_alpha;
extern s32 D_L01_001DD3BC;
extern void *D_L01_001E1A04;
typedef struct { u8 pad0[0x16B0]; s32 w16B0; u8 pad16B4[0x25C4-0x16B4]; s32 w25C4; } Game_003495F0;
extern Game_003495F0 D_001A4BE0_003495F0;
extern f32 D_L01_001E29C0_003495F0[];
extern s32 level_custom_gravity_us;
extern f32 billboard_quad_corners_us[][4];
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vector_00349998;
extern u8 camera_transform_us[];
typedef struct { f32 random[6]; f32 height; s16 a1C, a1E; f32 a20, a24; s16 a28, a2A; f32 a2C, a30; s16 a34, a36; f32 a38, a3C; s32 a40; f32 a44; u8 pad48[8]; s32 owner; } BigBlastPvars;
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_00349C58;
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
#include "vu0.h"
typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} BigBlastCameraShake;
extern BigBlastCameraShake D_L01_001E2A40_0034A3C8[] __asm__("D_L01_001E2AC0");
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
extern u8 *D_L01_00221098[];
extern s32 func_L01_00459590(void *, s32, f32);
extern f32 fe_func_0038CF00(void *, void *);
extern void func_L01_0034C300(u8 *, f32);
extern void func_L01_0044AF78(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_00388830(void *, void *, f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 func_L01_00443A18(f32, f32);
extern f32 fe_func_003824E0(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern void fe_func_00382760(void *, f32, f32, f32);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 hero_gravity_down_us[];
extern void func_003886E8(f32 *, f32 *, f32);


/* localdecomp:start func_L01_0034A280 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} BigBlastQuad;
typedef struct {
    f32 ang[6];
    u8 pad18[4];
    s16 h1C;
    s16 h1E;
    f32 f20;
    f32 f24;
    s16 h28;
    s16 h2A;
    f32 f2C;
    f32 f30;
    s16 h34;
    s16 h36;
    f32 f38;
    f32 f3C;
    s32 n40;
    f32 f44;
} V_0034ACD8;

static __inline__ f32 lerp_0034ACD8(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

void big_blast_draw(u8 *a0) {
    extern f32 func_00388770(void *);
    extern f32 func_00388730(void *, void *);
    extern void func_003BF2F8(void *, void *, f32);
    extern void func_00389118(void *, void *, void *);
    extern void func_003D3E40(void *, s32, s32, s32);
    extern void func_003888F0(void *, void *, void *);
    extern void func_003CD830(void *, s32, s32);
    extern f32 scalar_cubic(f32, f32, f32, f32, f32);
    extern void func_00388758(void *, void *, void *);
    extern s32 func_003883C8(void *);
    extern void func_00381DD0(f32 *, void *);
    extern void func_00389158(void *, void *, void *, f32);
    extern void func_003A3EF0(s32, unsigned long);
    extern void func_00384DA0(void *, f32 *, f32 *);
    extern unsigned long func_00384EC0(s32);
    extern void func_003BFC18(void *, f32 *, s32);
    BigBlastQuad q;
    vu0_v4 m[4];
    vu0_v4 d;
    vu0_v4 r;
    vu0_v4 basis[4];
    vu0_v4 cam;
    vu0_v4 t2;
    V_0034ACD8 *v;
    f32 len;
    f32 fade;
    f32 dot;
    f32 size;
    f32 t;
    f32 k;
    f32 c;
    s32 a;
    s32 i;

    vec_sub_ab(&d, a0 + 0x10, camera_transform_us);
    v = *(V_0034ACD8 **)(a0 + 0x68);
    len = func_00388770(&d);
    if (len != 0.0f) {
        func_003886E8(&d, &d, 1.0f / len);
    }
    fade = 1.0f;
    if (len < 11.0f) {
        if (len <= 7.0f) {
            fade = 0.0f;
        } else {
            fade = (len - 7.0f) * 0.25f;
        }
    }
    dot = func_00388730(&d, a0 + 0xC0);
    t = v->h1C * v->f20;
    size = lerp_0034ACD8(20.0f, 2.0f, t);
    {
        s32 col;

        if (v->h1C < v->h28) {
            c = v->h1C * v->f2C;
            col = (s32)(c * 60.0f * dot * dot) << 24;
        } else {
            col = (s32)(dot * 60.0f * dot) << 24;
        }
        /* 1 */
        if (fabs_asm(v->ang[0]) > 1e-5f) {
            func_003BF2F8(&r, a0 + 0xC0, v->ang[0]);
            func_00389118(&m[1], a0 + 0xD0, &r);
            func_00389118(&m[2], a0 + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(a0 + 0xD0);
            m[2] = *(vu0_v4 *)(a0 + 0xE0);
        }
        m[3] = *(vu0_v4 *)(a0 + 0x10);
        func_003886E8(&m[0], a0 + 0xC0, size);
        func_003886E8(&m[1], &m[1], size);
        func_003886E8(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        func_003D3E40(&q, 0x38, 1, 0x80);
        q.col[3] = col | 0x7F7F7F;
        q.col[2] = col | 0x7F7F7F;
        q.col[1] = col | 0x7F7F7F;
        q.col[0] = col | 0x7F7F7F;
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        /* 2 */
        if (fabs_asm(v->ang[0]) > 1e-5f) {
            func_003BF2F8(&r, a0 + 0xC0, -v->ang[0]);
            func_00389118(&m[1], a0 + 0xD0, &r);
            func_00389118(&m[2], a0 + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(a0 + 0xD0);
            m[2] = *(vu0_v4 *)(a0 + 0xE0);
        }
        m[3] = *(vu0_v4 *)(a0 + 0x10);
        func_003886E8(&m[0], a0 + 0xC0, size);
        func_003886E8(&m[1], &m[1], size);
        func_003886E8(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        t = v->h1E * v->f24;
        size = lerp_0034ACD8(4.0f, 1.0f, t);
        if (v->h1E < v->h2A) {
            c = scalar_cubic(1.0f, 0.0f, 1.0f, 2.0f, v->h1E * v->f30);
        } else {
            c = 1.0f;
        }
        col = (s32)(c * 255.0f * fade);
        a = (s32)(col * 0.2f) << 24;
        col <<= 24;
        q.col[3] = a | 0xFFFFFF;
        q.col[2] = a | 0xFFFFFF;
        q.col[1] = a | 0xFFFFFF;
        q.col[0] = a | 0xFFFFFF;
        /* 3 */
        if (fabs_asm(v->ang[1]) > 1e-5f) {
            func_003BF2F8(&r, a0 + 0xC0, v->ang[1]);
            func_00389118(&m[1], a0 + 0xD0, &r);
            func_00389118(&m[2], a0 + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(a0 + 0xD0);
            m[2] = *(vu0_v4 *)(a0 + 0xE0);
        }
        k = size * 1.5f;
        func_003886E8(&m[0], a0 + 0xC0, k);
        func_003886E8(&m[1], &m[1], k);
        func_003886E8(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        a = (s32)(c * 255.0f * fade * 1.5f);
        if (a > 255) {
            a = 255;
        }
        func_003D3E40(&q, 0x39, 1, 0x80);
        basis[3] = *(vu0_v4 *)(a0 + 0x10);
        q.col[3] = (a << 24) | 0xFFFFFF;
        q.col[2] = (a << 24) | 0xFFFFFF;
        q.col[1] = (a << 24) | 0xFFFFFF;
        q.col[0] = (a << 24) | 0xFFFFFF;
        q.uv[0][0] = 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = 0.0f;
        q.uv[1][1] = 1.0f;
        q.uv[2][0] = 1.0f;
        q.uv[2][1] = 0.0f;
        q.uv[3][0] = 1.0f;
        q.uv[3][1] = 1.0f;
        /* 4 */
        if (fabs_asm(v->ang[2]) > 1e-5f) {
            func_003BF2F8(&r, a0 + 0xC0, v->ang[2]);
            func_00389118(&m[1], a0 + 0xD0, &r);
            func_00389118(&m[2], a0 + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(a0 + 0xD0);
            m[2] = *(vu0_v4 *)(a0 + 0xE0);
        }
        k = size * 1.25f;
        func_003886E8(&m[0], a0 + 0xC0, k);
        func_003886E8(&m[1], &m[1], k);
        func_003886E8(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        /* 5 */
        if (fabs_asm(v->ang[3]) > 1e-5f) {
            func_003BF2F8(&r, a0 + 0xC0, v->ang[3]);
            func_00389118(&m[1], a0 + 0xD0, &r);
            func_00389118(&m[2], a0 + 0xE0, &r);
        } else {
            m[1] = *(vu0_v4 *)(a0 + 0xD0);
            m[2] = *(vu0_v4 *)(a0 + 0xE0);
        }
        m[3] = *(vu0_v4 *)(a0 + 0x10);
        func_003886E8(&m[0], a0 + 0xC0, size);
        func_003886E8(&m[1], &m[1], size);
        func_003886E8(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        q.col[3] = col | 0xFFFFFF;
        q.col[2] = col | 0xFFFFFF;
        q.col[1] = col | 0xFFFFFF;
        q.col[0] = col | 0xFFFFFF;
        vec_sub_ab(&r, camera_transform_us, a0 + 0x10);
        func_00388830(&r, &r, 0.25f);
        vec_add_ba(&m[3], a0 + 0x10, &r);
        {
            vu0_v4 *b = basis;
            func_003BFC18(&b[3], &cam.x, 1);
            vec_sub_ba(&b[0], camera_transform_us, &m[3]);
            func_00388830(&b[0], &b[0], 1.0f);
            func_00388758(&b[1], &b[0], &cam);
            func_00388830(&b[1], &b[1], 1.0f);
            func_00388758(&b[2], &b[1], &b[0]);
        }    /* 6 */
        if (fabs_asm(v->ang[4]) > 1e-5f) {
            func_003BF2F8(&t2, &basis[0], v->ang[4]);
            func_00389118(&m[1], &basis[1], &t2);
            func_00389118(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        func_003886E8(&m[0], &basis[0], size);
        func_003886E8(&m[1], &m[1], size);
        func_003886E8(&m[2], &m[2], size);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);

        /* 7 */
        if (fabs_asm(v->ang[5]) > 1e-5f) {
            func_003BF2F8(&t2, &basis[0], v->ang[5]);
            func_00389118(&m[1], &basis[1], &t2);
            func_00389118(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 0.75f;
        func_003886E8(&m[0], &basis[0], k);
        func_003886E8(&m[1], &m[1], k);
        func_003886E8(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);

        a = (s32)((f32)((col >> 24) & 0xFF) * 0.2f) << 24;
        func_003D3E40(&q, 0x38, 1, 0x80);
        q.col[3] = a | 0xFFFFFF;
        q.col[2] = a | 0xFFFFFF;
        q.col[1] = a | 0xFFFFFF;
        q.col[0] = a | 0xFFFFFF;
        /* 8 */
        if (fabs_asm(v->ang[1]) > 1e-5f) {
            func_003BF2F8(&t2, &basis[0], v->ang[1]);
            func_00389118(&m[1], &basis[1], &t2);
            func_00389118(&m[2], &basis[2], &t2);
        } else {
            m[1] = basis[1];
            m[2] = basis[2];
        }
        k = size * 1.5f;
        func_003886E8(&m[0], &basis[0], k);
        func_003886E8(&m[1], &m[1], k);
        func_003886E8(&m[2], &m[2], k);
        m[0].w = m[1].w = m[2].w = 0.0f;
        m[3].w = 1.0f;
        {
            s32 j;
            for (j = 0; j < 4; j++) {
                func_003888F0(&q.v[j], billboard_quad_corners_us[j], m);
            }
        }
        func_003CD830(&q, 0, 0);
        if (func_003883C8(&v->h36) == 0) {
            func_00381DD0(&t2.x, a0 + 0x10);
            if (28492.0f <= t2.x && t2.x <= 37082.0f && 28492.0f <= t2.y && t2.y <= 37082.0f) {
                vu0_v4 ax;
                f32 w[4];
                vu0_v4 off;
                vu0_v4 sd;
                vu0_v4 o;
                vu0_v4 o2;
                f32 one;
                f32 W;
                f32 iW;
                f32 rx;
                f32 ry;
                f32 u;
                f32 mn;
                t2.x -= 28492.0f;
                t2.y -= 28492.0f;
                one = 1.0f;
                W = 8590.0f;
                iW = 1.0f / 8590.0f;
                c = v->h36 * v->f38;
                col = (s32)(c * 64.0f) << 24;
                func_00389158(&ax, &cam, &d, 0.7853982f);
                func_003D3E40(&q, 0xB, 1, 0x80);
                q.u70 = 5;
                q.uv[0][0] = 0.0f;
                q.uv[0][1] = 1.0f;
                q.uv[1][0] = 1.0f;
                q.uv[1][1] = 1.0f;
                q.uv[2][0] = 0.0f;
                q.uv[2][1] = 0.0f;
                q.uv[3][0] = 1.0f;
                q.uv[3][1] = 0.0f;
                q.col[1] = 0x104050;
                q.col[0] = 0x104050;
                q.col[3] = col | 0x104050;
                q.col[2] = col | 0x104050;
                mn = t2.x < t2.y ? t2.x : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[3] = lerp_0034ACD8(0.0f, one, u * 2.0f);
                } else {
                    w[3] = lerp_0034ACD8(one, 6.0f, (u - 0.5f) * 2.0f);
                }
                ry = W - t2.y;
                mn = t2.x < ry ? t2.x : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[2] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[2] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                rx = W - t2.x;
                mn = rx < ry ? rx : ry;
                u = mn * iW;
                if (u < 0.5f) {
                    w[1] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[1] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                mn = rx < t2.y ? rx : t2.y;
                u = mn * iW;
                if (u < 0.5f) {
                    w[0] = lerp_0034ACD8(0.0f, 1.0f, u * 2.0f);
                } else {
                    w[0] = lerp_0034ACD8(1.0f, 6.0f, (u - 0.5f) * 2.0f);
                }
                func_00388830(&off, &d, 2.0f);
                for (i = 0; i < 4; i++) {
                    func_00388830(&ax, &ax, w[i]);
                    func_00388758(&sd, &d, &ax);
                    func_00388830(&sd, &sd, 0.01f);
                    vec_add_ba(&o, camera_transform_us, &off);
                    vec_sub_ba(&o2, &o, a0 + 0x10);
                    vec_add_ba(&q.v[0], &o, &sd);
                    vec_sub_ab(&q.v[1], &o, &sd);
                    vec_add_ab(&o, a0 + 0x10, &ax);
                    vec_add_ba(&o, &o2, &o);
                    func_003886E8(&sd, &sd, 5.0f);
                    vec_add_ab(&q.v[2], &o, &sd);
                    vec_sub_ab(&q.v[3], &o, &sd);
                    func_003CD830(&q, 0, 0);
                    if (i < 3) {
                        func_00389158(&ax, &ax, &d, 1.5707964f);
                    }
                }
            }
        }
        if (v->h34 != 0) {
          {
            vu0_v4 dd;
            vu0_v4 o;
            vu0_v4 sx;
            vu0_v4 sy;
            vu0_v4 o2;
            c = v->h34 * v->f3C;
            func_003D3E40(&q, 0xB, 4, 0x80);
            q.col[3] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[2] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[1] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.col[0] = ((s32)(c * 255.0f) << 24) | 0x808080;
            q.uv[0][0] = 0.0f;
            q.uv[0][1] = 0.0f;
            q.uv[1][0] = 0.0f;
            q.uv[1][1] = 1.0f;
            q.uv[2][0] = 1.0f;
            q.uv[2][1] = 0.0f;
            q.uv[3][0] = 1.0f;
            q.uv[3][1] = 1.0f;
            vec_sub_ba(&t2, a0 + 0x10, camera_transform_us);
            func_00388830(&dd, &t2, 0.1f);
            vec_add_ba(&o, camera_transform_us, &dd);
            func_00388758(&sx, &t2, &cam);
            func_00388830(&sx, &sx, 0.075f);
            func_00388758(&sy, &sx, &t2);
            func_00388830(&sy, &sy, 0.075f);
            vec_add_ba(&o2, &o, &sy);
            vec_add_ab(&q.v[0], &o2, &sx);
            vec_sub_ab(&q.v[1], &o2, &sx);
            vec_sub_ab(&o2, &o, &sy);
            vec_add_ab(&q.v[2], &o2, &sx);
            vec_sub_ab(&q.v[3], &o2, &sx);
            func_003CD830(&q, 0, 0);
          }
        }
        if (v->n40 != 0 && v->n40 < 16) {
            vu0_v4 B;
            vu0_v4 C;
            vu0_v4 X;
            vu0_v4 Y;
            vu0_v4 Z;
            vu0_v4 P;
            vu0_v4 D;
            s32 j;
            s32 k;
            s32 cc;
            f32 s;
            f32 tt;
            tt = v->n40 * v->f44;
            s = lerp_0034ACD8(0.5f, 0.0f, tt);
            vec_sub_ba(&t2, a0 + 0x10, camera_transform_us);
            func_00388830(&t2, &t2, 0.3f);
            vec_add_ba(&B, camera_transform_us, &t2);
            func_003D3E40(&q, 0x36, 1, 0x80);
            q.gif = 0x800000004AUL;
            C = cam;
            cc = ((s32)(tt * 255.0f) << 24) | 0x808080;
            q.col[3] = cc;
            q.col[2] = cc;
            q.col[1] = cc;
            q.col[0] = cc;
            q.uv[0][0] = 0.0f;
            q.uv[0][1] = 0.0f;
            q.uv[1][0] = 0.0f;
            q.uv[1][1] = 1.0f;
            q.uv[2][0] = 1.0f;
            q.uv[2][1] = 0.0f;
            q.uv[3][0] = 1.0f;
            q.uv[3][1] = 1.0f;
            func_00388758(&X, &t2, &C);
            func_00388830(&X, &X, s);
            func_00388758(&Y, &X, &t2);
            func_00388830(&Y, &Y, s);
            vec_add_ba(&Z, &B, &Y);
            vec_add_ba(&q.v[0], &Z, &X);
            vec_sub_ab(&q.v[1], &Z, &X);
            vec_sub_ba(&Z, &B, &Y);
            vec_add_ab(&q.v[2], &Z, &X);
            vec_sub_ab(&q.v[3], &Z, &X);
            func_003A3EF0(0x47, 0x31001);
            func_003CD830(&q, 0, 0);
            func_003A3EF0(0x47, 0x33001);
            qzero(&P);
            for (k = 0; k < 4; k++) {
                vec_add_ba(&P, &P, &q.v[k]);
            }
            func_003886E8(&P, &P, 0.25f);
            for (j = 0; j < 4; j++) {
                vec_sub_ba(&D, &q.v[j], &P);
                func_003886E8(&D, &D, 0.8f);
                vec_add_ab(&D, &P, &D);
                func_00384DA0(&q.v[j], &q.uv[j][0], &q.uv[j][1]);
                if (q.uv[j][0] > 0.9f) {
                    q.uv[j][0] = 0.9f;
                } else if (q.uv[j][0] < 0.0f) {
                    q.uv[j][0] = 0.0f;
                }
                if (q.uv[j][1] > 0.9f) {
                    q.uv[j][1] = 0.9f;
                } else if (q.uv[j][1] < 0.0f) {
                    q.uv[j][1] = 0.0f;
                }
            }
            q.u78 = func_00384EC0(-7);
            q.u80 = 0xFF9000000260UL;
            q.gif = 0x8000000054UL;
            q.u70 = 0;
            func_003CD830(&q, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_0034A280 */
