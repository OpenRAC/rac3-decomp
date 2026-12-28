#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `searchlight_drone_draw`. Constants changed from PAL to NTSC-U: 50.3333 -> 60,
 * 25 -> 30, 4 -> 5, 8 -> 10.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/render_types.h"

/* localdecomp:start func_L19_003AA000 */
#include "vu0.h"
extern s32 frame_counter_thran_us;
extern f32 D_L19_002BDC30_003AA000[][4];
extern f32 D_L19_001DE5A8_003AA000[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DE5A8_003AA000, 4");

typedef struct {
    u8 pad0[0x258];
    f32 cone_length;
    f32 cone_width;
    u8 pad260[0x274 - 0x260];
    s32 glow_on;
    u8 pad278[0x27C - 0x278];
    s32 cooldown;
} SearchlightDrawVars;

/* Draw callback for the searchlight enemy: three glow sprites while deployed, the light cone
   below it (faded back in after the cooldown), and thruster flames at joints 1 and 2 with dust
   where they meet the ground. */
void searchlight_drone_draw_us(struct Moby *obj) {
    extern long fx_tex0_us(s32);
    extern void moby_point_position_us(void *, s32, void *);
    extern void moby_joint_matrix_us(void *, s32, void *);
    extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
    extern void fe_func_0038CE20(void *, void *, f32);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern f32 angle_wrap_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 fast_cos_us(f32);
    extern f32 rand_range_us(f32, f32);
    extern f32 raycast_down_height_us(void *, s32, s32, f32);
    extern void fx_quad_draw_us(void *, void *, s32);
    extern void particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    SearchlightDrawVars *pv = obj->pvar;
    SearchlightQuadPacket pa;
    vu0_v4 mtx[4];
    vu0_v4 pos;
    SearchlightQuadPacket pb;
    f32 strength, zero;
    s32 i, k, t;
    long tex;

    if (pv->glow_on != 0) {
        tex = fx_tex0_us(0x16);
        pa.tex = tex;
        pa.prim = 0xFF9000000260L;
        pa.zero = 4;
        pa.mode = 0x8000000048L;
        pa.uv[0][0] = 0.0f;
        pa.uv[0][1] = 0.0f;
        pa.uv[1][0] = 0.0f;
        pa.uv[1][1] = 1.0f;
        pa.uv[2][0] = 1.0f;
        pa.uv[2][1] = 0.0f;
        pa.uv[3][0] = 1.0f;
        pa.uv[3][1] = 1.0f;
        for (i = 3; i < 6; i++) {
            moby_point_position_us(obj, i, &mtx[0]);
            t = abs_asm(20 - frame_counter_thran_us % 40);
            fx_billboard_us(&mtx[0], 6, 0x40000080, 1, (f32)t * 0.02f + 0.1f, 0.08f, 0.0f);
        }
    }
    strength = 1.0f;
    if (obj->behavior != 2) {
        strength = 1.0f - (f32)pv->cooldown / 60.0f;
    }
    if (1.0f < strength) {
        strength = 1.0f;
    } else if (strength < 0.0f) {
        strength = 0.0f;
    }
    zero = 0.0f;
    if (zero < strength) {
        moby_joint_matrix_us(obj, 0, &mtx[1]);
        fe_func_0038CE20(&mtx[0], &mtx[1], 0.7f);
        vec_add_ab(&pos, &pos, &mtx[0]);
        fx_billboard_us(&pos, 0xB, colour_lerp_us(0x7F7F7F, 0x7F7F7F7F, strength), 1, 0.5f, zero, zero);
    }
    if (zero < strength) {
        s32 m, col;
        moby_joint_matrix_us(obj, 0, &mtx[0]);
        fe_func_0038CE20(&pos, &mtx[0], 0.43f);
        vec_add_ab(&mtx[3], &mtx[3], &pos);
        tex = fx_tex0_us(0x16);
        pb.tex = tex;
        pb.prim = 0xFF9000000260L;
        pb.zero = 4;
        pb.mode = 0x8000000048L;
        pb.v[0].z = -0.25f;
        pb.uv[0][0] = 0.0f;
        pb.uv[0][1] = 0.0f;
        pb.uv[1][0] = 0.0f;
        pb.uv[1][1] = 1.0f;
        pb.uv[2][0] = 1.0f;
        pb.uv[2][1] = 0.0f;
        pb.uv[3][0] = 1.0f;
        pb.uv[3][1] = 1.0f;
        pb.v[0].x = 0.0f;
        pb.v[0].y = 0.0f;
        pb.v[0].w = 1.0f;
        pb.v[2].x = pv->cone_length - 1.30395f;
        pb.v[2].y = 0.0f;
        pb.v[2].z = -(pv->cone_width * 0.5f);
        pb.v[1].x = 0.0f;
        pb.v[2].w = 1.0f;
        pb.v[1].w = 1.0f;
        pb.v[3].w = 1.0f;
        col = colour_lerp_us(0x508080, 0x30508080, strength);
        pb.col[0] = col;
        pb.col[1] = col;
        pb.col[2] = 0x508080;
        pb.col[3] = 0x508080;
        for (m = 0; m < 16; m++) {
            f32 h, x, l;
            l = pv->cone_length - 1.30395f;
            x = D_L19_001DE5A8_003AA000[(m * 2 + m) % 16] * 0.05f + 1.1f;
            h = pv->cone_width * 0.5f * x;
            pb.v[1].y = D_L19_001DE5A8_003AA000[(m + 12) % 16] * 0.25f;
            pb.v[1].z = D_L19_001DE5A8_003AA000[m] * 0.25f;
            pb.v[3].x = l * x;
            pb.v[3].y = D_L19_001DE5A8_003AA000[(m + 12) % 16] * h;
            pb.v[3].z = D_L19_001DE5A8_003AA000[m] * h;
            fx_quad_draw_us(&pb, &mtx[0], 0);
            pb.v[0] = pb.v[1];
            pb.v[2] = pb.v[3];
        }
        {
            f32 a, b, c, u, v, d, e, f, g, s, w, *T;
            f32 t0, t1, t2, t3;
            T = D_L19_002BDC30_003AA000[0];
            for (m = 0; m < 8; m++, T += 4) {
                a = angle_wrap_us((f32)m * 0.89759785f);
                t = (m * 17) % 5 + 2;
                b = angle_wrap_us(a + (f32)t * DEG_TO_RAD(10.0f));
                c = (f32)(m * 2);
                u = c + a;
                v = c + b;
                t0 = T[0];
                t1 = T[1];
                t2 = T[2];
                t3 = T[3];
                d = fast_sin_us(angle_wrap_us(u + (f32)((frame_counter_thran_us >> 1) % 60) * 6.0f * DEG_TO_RAD(1.0f))) * 0.25f + 1.0f;
                e = fast_sin_us(angle_wrap_us(v + (f32)((frame_counter_thran_us >> 1) % 60) * 6.0f * DEG_TO_RAD(1.0f))) * 0.25f + 1.0f;
                f = fast_cos_us(angle_wrap_us(u));
                s = fast_sin_us(angle_wrap_us(v));
                w = pv->cone_width * 0.5f * (f * 0.2f + 0.7f);
                g = (pv->cone_length - 1.30395f) * (s * 0.2f + 0.7f);
                pb.v[2].x = g * d;
                pb.v[2].y = t0 * w * d;
                pb.v[3].x = g * e;
                pb.v[0].y = t0 * 0.25f;
                pb.v[2].z = t1 * w * d;
                pb.v[0].z = t1 * 0.25f;
                pb.v[1].z = t3 * 0.25f;
                pb.v[3].y = t2 * w * e;
                pb.v[3].z = t3 * w * e;
                pb.v[1].y = t2 * 0.25f;
                fx_quad_draw_us(&pb, &mtx[0], 0);
            }
        }
    }
    tex = fx_tex0_us(8);
    pa.prim = 0xFF9000000260L;
    pa.tex = tex;
    pa.zero = 4;
    pa.mode = 0x8000000048L;
    pa.uv[0][0] = 0.0f;
    pa.uv[0][1] = 0.0f;
    pa.uv[1][0] = 0.0f;
    pa.uv[1][1] = 1.0f;
    pa.uv[2][0] = 1.0f;
    pa.uv[2][1] = 0.0f;
    pa.uv[3][0] = 1.0f;
    pa.uv[3][1] = 1.0f;
    for (k = 0; k < 2; k++) {
        s32 q, p;
        moby_joint_matrix_us(obj, k + 1, &mtx[0]);
        for (q = 0; q < 4; q++) {
            f32 ff, h;
            s32 col;
            ff = (f32)((frame_counter_thran_us + (q * 30) / 4) % 30) / 30.0f;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.w = 1.0f;
            h = 0.5f - ff * 0.3f;
            pos.z = -ff + 0.4f;
            col = ((s32)((1.0f - ff) * 128.0f) << 24) | 0x804000;
            pa.v[3] = pos;
            pa.v[2] = pos;
            pa.v[1] = pos;
            pa.v[0] = pos;
            pa.v[0].x -= h;
            pa.v[1].y -= h;
            pa.v[2].y += h;
            pa.v[3].x += h;
            pa.col[3] = col;
            pa.col[2] = col;
            pa.col[1] = col;
            pa.col[0] = col;
            fx_quad_draw_us(&pa, &mtx[0], 0);
        }
        t = abs_asm(10 - frame_counter_thran_us % 20);
        pos = mtx[3];
        fx_billboard_us(&pos, 6, 0x40804000, 1, (f32)t * 0.01f + 0.05f, 0.08f, 0.0f);
        pos = mtx[3];
        pos.z = raycast_down_height_us(&pos, 0, 0, 0.5f);
        for (p = 1; p >= 0; p--) {
            f32 angle;
            angle = rand_range_us(-3.1415927f, 3.1415927f);
            qzero(&pb.v[0]);
            pb.v[0].x = rand_range_us(0.05f, 0.1f) * fast_cos_us(angle);
            pb.v[0].y = rand_range_us(0.05f, 0.1f) * fast_sin_us(angle);
            pb.v[0].z = rand_range_us(0.005f, 0.015f);
            qzero(&pb.v[1]);
            pb.v[0].w = 0.2f;
            pb.v[1].x = pb.v[0].x * 0.5f;
            pb.v[1].y = pb.v[0].y * 0.5f;
            pb.v[1].w = 0.25f;
            pb.v[1].z = 0.01f;
            vec_add_ab(&pb.v[2], &pos, &pb.v[0]);
            pb.v[2].x += fast_cos_us(angle) * 0.5f;
            pb.v[2].y += fast_sin_us(angle) * 0.5f;
            particle_spawn_three_phase_us(&pb.v[2], &pb.v[0], &pb.v[1], 0x30808080, 0x20808080, 5, 10, 10, -1);
        }
    }
}
/* localdecomp:end func_L19_003AA000 */
