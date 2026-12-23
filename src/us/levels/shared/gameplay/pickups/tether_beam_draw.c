#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002FE280 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_002FE250;
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
#include "vu0.h"
#include "vu0.h"
extern f32 func_0037E250(f32, f32);
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_002FE250;
#include "vu0.h"
#include "structs/hero.h"
extern void func_003BDA38(void *, s32, void *);
#include "vu0.h"
extern void func_003D3FA0(vu0_q *, s32, u32, s32, f32, f32, f32);
#include "vu0.h"
#include "vu0.h"
extern f32 zero_vector_us_l01;


/* localdecomp:start func_L01_002FE250 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_002FE280;
typedef struct {
    V4_002FE280 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long tag[4];
} TetherBeamQuad;
typedef struct {
    u8 pad0[0x14];
    u8 *f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} TetherBeamVars;
__asm__(".extern D_L01_001DC478, 4");
extern s32 tether_beam_blend_a_us;
__asm__(".extern D_L01_001DC47C, 4");
extern s32 tether_beam_blend_b_us;
__asm__(".extern D_L01_001DC480, 4");
extern s32 tether_beam_blend_c_us;
__asm__(".extern D_L01_001DC484, 4");
extern s32 tether_beam_blend_d_us;
__asm__(".extern D_L01_001DC488_002FE250, 4");
extern u32 D_L01_001DC488_002FE250;
__asm__(".extern D_L01_001DC48C, 4");
extern s32 tether_beam_texture_us;
__asm__(".extern D_L01_001DC490, 4");
extern s32 tether_beam_wide_texture_us;
extern f32 game_camera_us[];
extern u8 *sparkle_textures_us[];
extern unsigned long func_00384EC0(int);
extern void func_003BDA38(void *, s32, void *);
extern f32 func_00388770(void *);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388A28(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void func_003D3FA0(vu0_q *, s32, u32, s32, f32, f32, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00389410(f32);
extern void func_003CD830(void *, s32, s32);
extern void tether_spark_spawn_us(f32 *, f32 *, f32);

void tether_beam_draw_us(u8 *a0) {
    TetherBeamQuad q;
    V4_002FE280 start;
    V4_002FE280 cur;
    V4_002FE280 end;
    V4_002FE280 dir;
    V4_002FE280 side;
    V4_002FE280 up;
    V4_002FE280 tmp;
    V4_002FE280 to;
    V4_002FE280 off;
    V4_002FE280 joint;
    V4_002FE280 pos;
    V4_002FE280 vel;
    TetherBeamVars *pv;
    s32 i;
    s32 n;
    f32 ang;
    f32 dang;
    f32 width;
    f32 len;
    f32 t;
    f32 step;
    f32 wave;
    f32 s;
    f32 sn;
    f32 a;
    f32 amp;
    f32 sc;
    u8 *r;
    s32 k;
    unsigned long tex;
    unsigned long t2 = 0xFF9000000260;

    pv = *(TetherBeamVars **)(a0 + 0x68);
    if (pv == 0) {
        return;
    }
    pv->f24 += 0.2f;
    if (pv->f24 >= 3.0f) {
        pv->f24 = 0.0f;
    }
    func_003BDA38(a0, 1, &joint);
    tether_spark_spawn_us((f32 *)&joint, &zero_vector_us_l01, 0.25f);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            tether_beam_texture_us = tether_beam_wide_texture_us;
            D_L01_001DC488_002FE250 = 0x3020FF20;
            width = 0.11f;
        } else {
            tether_beam_texture_us = 0x45;
            D_L01_001DC488_002FE250 = 0x80208040;
            width = 0.05f;
        }
        tex = func_00384EC0(tether_beam_texture_us);
        q.col[3] = D_L01_001DC488_002FE250;
        q.col[2] = D_L01_001DC488_002FE250;
        q.col[1] = D_L01_001DC488_002FE250;
        q.col[0] = D_L01_001DC488_002FE250;
        q.tag[1] = tex;
        q.tag[3] = (long)tether_beam_blend_a_us | ((long)tether_beam_blend_b_us << 2) | ((long)tether_beam_blend_c_us << 4)
                 | ((long)tether_beam_blend_d_us << 6) | 0xFF00000000;
        q.tag[2] = t2;
        q.tag[0] = 0;
        q.uv[0][0] = pv->f24 + 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = pv->f24 + 1.0f;
        q.uv[1][1] = 0.0f;
        q.uv[2][0] = pv->f24 + 0.0f;
        q.uv[2][1] = 1.0f;
        q.uv[3][0] = pv->f24 + 1.0f;
        q.uv[3][1] = 1.0f;
        func_003BDA38(a0, 1, &end);
        start = *(V4_002FE280 *)(pv->f14 + 0x10);
        cur = start;
        dang = func_00388A28(game_camera_us[0x140 / 4] - *(f32 *)(a0 + 0x10),
                            game_camera_us[0x144 / 4] - *(f32 *)(a0 + 0x14));
        n = rand_range_signed(2.0f, 5.0f);
        pos.x = *(f32 *)(a0 + 0x10) + func_0037E250(-0.01f, 0.01f);
        pos.y = *(f32 *)(a0 + 0x14) + func_0037E250(-0.01f, 0.01f);
        pos.z = *(f32 *)(a0 + 0x18) + func_0037E250(-0.01f, 0.01f);
        s = func_0037E250(0.4f, 0.6f);
        sc = func_0037E250(4.5f, 6.0f);
        ang = func_00389380(dang, rand_range_signed(0.0f, 1.3962634f));
        sc *= 0.0166666675f;
        vel.x = func_00388960(ang) * sc;
        vel.y = func_00388978(ang) * sc;
        vel.z = 0.0f;
        vel.z = func_0037E250(0.0f, 0.5f);
        vel.z *= 0.0166666675f;
        particle_spawn_sprite(&start, &vel, (func_0037E208(15, 25)), 0x40FF7F, n, 0x7F, 0x7F,
                          s * 210000.0f, 2100.0f, 0.00444444455f, 6);
        n = -(n * 2);
        k = func_0037E208(15, 25);
        s *= 3.0f;
        r = particle_spawn_sprite(&start, &vel, (k), 0xFF20, n, 0x30, 0x30,
                              s * 210000.0f, 4200.0f, 0.00444444455f, 0);
        if (r != 0) {
            r[2] = sparkle_textures_us[0][0];
        }
        func_003D3FA0((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        func_003D3FA0((vu0_q *)&start, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        func_003D3FA0((vu0_q *)&start, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        vec_sub_ab(&dir, &end, &start);
        len = func_00388770(&dir);
        tmp = dir;
        tmp.z -= 0.1f;
        func_00388758(&side, &dir, &tmp);
        func_00388758(&up, &dir, &side);
        q.v[0] = start;
        q.v[2] = start;
        q.v[2].z += width;
        q.v[0].z -= width;
        amp = func_00388960(func_00389410(pv->f18));
        t = 0.0f;
        while (t < len) {
            step = 0.4f;
            if (len - t < step) {
                step = len - t;
            }
            t += step;
            a = t * 3.1415927f;
            sn = func_00388978(a / len);
            wave = func_00388978(func_00389410(a / pv->f1C)) * sn;
            wave *= amp;
            wave *= pv->f20;
            func_00388830(&dir, &dir, step);
            vec_add_ab(&cur, &cur, &dir);
            q.v[1] = cur;
            q.v[3] = cur;
            vec_sub_ba(&to, &D_L01_001E2A40_002FE250, &cur);
            func_00388758(&off, &to, &dir);
            func_00388830(&off, &off, width);
            vec_add_ab(&q.v[1], &q.v[1], &off);
            vec_sub_ab(&q.v[3], &q.v[3], &off);
            func_00388830(&tmp, &side, wave);
            vec_add_ab(&q.v[1], &q.v[1], &tmp);
            vec_add_ab(&q.v[3], &q.v[3], &tmp);
            func_003CD830(&q, 0, 1);
            start = cur;
            q.v[0] = q.v[1];
            q.v[2] = q.v[3];
        }
    }
}
/* localdecomp:end func_L01_002FE250 */
