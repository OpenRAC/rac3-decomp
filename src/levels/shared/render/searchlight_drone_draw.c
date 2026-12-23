#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003ABAE8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
    u8 pad6C[0x78 - 0x6C];
    s32 colour;
    u8 pad7C[0x96 - 0x7C];
    u16 frame;
} SearchlightColourMoby;
extern s32 timer_tick(void *);

/* Advances the moby's frame counter and cooldown timer and sets its color: a pulsing red glow
   while its lights are on, otherwise a dim fixed tint. */
void searchlight_drone_colour_update(SearchlightColourMoby *moby) {
    u8 *pvars = moby->p68;
    f32 red_level;
    f32 green_level;
    s32 red;
    s32 green;

    if (moby->frame < 0xFFFF) {
        moby->frame++;
    }
    timer_tick(pvars + 0x27C);
    if (*(s32 *)(pvars + 0x240) != 0) {
        red_level = fabs_asm(0.75f - (f32)(s32)(moby->frame % 60) / 40.0f) + 0.25f;
        green_level = red_level - 0.25f;
        red = red_level * 127.0f;
        green = green_level * 32.0f;
        moby->colour = 0x7F000000 | (green << 16) | (green << 8) | red;
    } else {
        moby->colour = 0x7F000020;
    }
}
/* localdecomp:end func_L19_003ABAE8 */

/* localdecomp:start func_L19_003ABBD8 */
#include "vu0.h"
typedef int Q_003ABBD8 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 v[4];
    s32 col[4];
    f32 uv[4][2];
    long zero, tex, prim, mode;
} SearchlightQuadPacket;
extern s32 frame_counter;
extern f32 searchlight_cone_ray_offsets[][4];
extern f32 searchlight_cone_jitter_table[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DE568, 4");

typedef struct {
    u8 pad0[0x258];
    f32 cone_length;
    f32 cone_width;
    u8 pad260[0x274 - 0x260];
    s32 glow_on;
    u8 pad278[0x27C - 0x278];
    s32 cooldown;
} SearchlightDrawVars;
typedef struct {
    u8 pad0[0x68];
    SearchlightDrawVars *pv;
    u8 pad6C[0x95 - 0x6C];
    u8 b95;
} SearchlightDrawMoby;

/* Draw callback for the searchlight enemy: three glow sprites while deployed, the light cone
   below it (faded back in after the cooldown), and thruster flames at joints 1 and 2 with dust
   where they meet the ground. */
void searchlight_drone_draw(SearchlightDrawMoby *moby) {
    extern long fx_tex0(s32);
    extern void moby_point_position(void *, s32, void *);
    extern void moby_joint_matrix(void *, s32, void *);
    extern void fx_billboard(void *, s32, s32, s32, f32, f32, f32);
    extern void vec_scale(void *, void *, f32);
    extern s32 colour_lerp(s32, s32, f32);
    extern f32 angle_wrap_front(f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    extern f32 rand_range(f32, f32);
    extern f32 raycast_down_height_front(void *, s32, s32, f32);
    extern void fx_quad_draw(void *, void *, s32);
    extern void particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
    SearchlightDrawVars *pvars = moby->pv;
    SearchlightQuadPacket glow_quad;
    vu0_v4 mtx[4];
    vu0_v4 pos;
    SearchlightQuadPacket cone_quad;
    f32 beam_strength, zero;
    s32 i, k, t;
    long tex;

    if (pvars->glow_on != 0) {
        tex = fx_tex0(0x16);
        glow_quad.tex = tex;
        glow_quad.prim = 0xFF9000000260L;
        glow_quad.zero = 4;
        glow_quad.mode = 0x8000000048L;
        glow_quad.uv[0][0] = 0.0f;
        glow_quad.uv[0][1] = 0.0f;
        glow_quad.uv[1][0] = 0.0f;
        glow_quad.uv[1][1] = 1.0f;
        glow_quad.uv[2][0] = 1.0f;
        glow_quad.uv[2][1] = 0.0f;
        glow_quad.uv[3][0] = 1.0f;
        glow_quad.uv[3][1] = 1.0f;
        for (i = 3; i < 6; i++) {
            moby_point_position(moby, i, &mtx[0]);
            t = abs_asm(20 - frame_counter % 40);
            fx_billboard(&mtx[0], 6, 0x40000080, 1, (f32)t * 0.02f + 0.1f, 0.08f, 0.0f);
        }
    }
    beam_strength = 1.0f;
    if (moby->b95 != 2) {
        beam_strength = 1.0f - (f32)pvars->cooldown / 50.333332f;
    }
    if (1.0f < beam_strength) {
        beam_strength = 1.0f;
    } else if (beam_strength < 0.0f) {
        beam_strength = 0.0f;
    }
    zero = 0.0f;
    if (zero < beam_strength) {
        moby_joint_matrix(moby, 0, &mtx[1]);
        vec_scale(&mtx[0], &mtx[1], 0.7f);
        vec_add_ab(&pos, &pos, &mtx[0]);
        fx_billboard(&pos, 0xB, colour_lerp(0x7F7F7F, 0x7F7F7F7F, beam_strength), 1, 0.5f, zero, zero);
    }
    if (zero < beam_strength) {
        s32 m, col;
        moby_joint_matrix(moby, 0, &mtx[0]);
        vec_scale(&pos, &mtx[0], 0.43f);
        vec_add_ab(&mtx[3], &mtx[3], &pos);
        tex = fx_tex0(0x16);
        cone_quad.tex = tex;
        cone_quad.prim = 0xFF9000000260L;
        cone_quad.zero = 4;
        cone_quad.mode = 0x8000000048L;
        cone_quad.v[0].z = -0.25f;
        cone_quad.uv[0][0] = 0.0f;
        cone_quad.uv[0][1] = 0.0f;
        cone_quad.uv[1][0] = 0.0f;
        cone_quad.uv[1][1] = 1.0f;
        cone_quad.uv[2][0] = 1.0f;
        cone_quad.uv[2][1] = 0.0f;
        cone_quad.uv[3][0] = 1.0f;
        cone_quad.uv[3][1] = 1.0f;
        cone_quad.v[0].x = 0.0f;
        cone_quad.v[0].y = 0.0f;
        cone_quad.v[0].w = 1.0f;
        cone_quad.v[2].x = pvars->cone_length - 1.30395f;
        cone_quad.v[2].y = 0.0f;
        cone_quad.v[2].z = -(pvars->cone_width * 0.5f);
        cone_quad.v[1].x = 0.0f;
        cone_quad.v[2].w = 1.0f;
        cone_quad.v[1].w = 1.0f;
        cone_quad.v[3].w = 1.0f;
        col = colour_lerp(0x508080, 0x30508080, beam_strength);
        cone_quad.col[0] = col;
        cone_quad.col[1] = col;
        cone_quad.col[2] = 0x508080;
        cone_quad.col[3] = 0x508080;
        /* The cone is 16 quad segments with jitter taken from a table. */
        for (m = 0; m < 16; m++) {
            f32 h, x, l;
            l = pvars->cone_length - 1.30395f;
            x = searchlight_cone_jitter_table[(m * 2 + m) % 16] * 0.05f + 1.1f;
            h = pvars->cone_width * 0.5f * x;
            cone_quad.v[1].y = searchlight_cone_jitter_table[(m + 12) % 16] * 0.25f;
            cone_quad.v[1].z = searchlight_cone_jitter_table[m] * 0.25f;
            cone_quad.v[3].x = l * x;
            cone_quad.v[3].y = searchlight_cone_jitter_table[(m + 12) % 16] * h;
            cone_quad.v[3].z = searchlight_cone_jitter_table[m] * h;
            fx_quad_draw(&cone_quad, &mtx[0], 0);
            *(Q_003ABBD8 *)&cone_quad.v[0] = *(Q_003ABBD8 *)&cone_quad.v[1];
            *(Q_003ABBD8 *)&cone_quad.v[2] = *(Q_003ABBD8 *)&cone_quad.v[3];
        }
        {
            f32 a, b, c, u, v, d, e, f, g, s, w, *T;
            f32 t0, t1, t2, t3;
            T = searchlight_cone_ray_offsets[0];
            for (m = 0; m < 8; m++, T += 4) {
                a = angle_wrap_front((f32)m * 0.89759785f);
                t = (m * 17) % 5 + 2;
                b = angle_wrap_front(a + (f32)t * 0.17453292f);
                c = (f32)(m * 2);
                u = c + a;
                v = c + b;
                t0 = T[0];
                t1 = T[1];
                t2 = T[2];
                t3 = T[3];
                d = fast_sin(angle_wrap_front(u + (f32)((frame_counter >> 1) % 60) * 6.0f * 0.017453292f)) * 0.25f + 1.0f;
                e = fast_sin(angle_wrap_front(v + (f32)((frame_counter >> 1) % 60) * 6.0f * 0.017453292f)) * 0.25f + 1.0f;
                f = fast_cos(angle_wrap_front(u));
                s = fast_sin(angle_wrap_front(v));
                w = pvars->cone_width * 0.5f * (f * 0.2f + 0.7f);
                g = (pvars->cone_length - 1.30395f) * (s * 0.2f + 0.7f);
                cone_quad.v[2].x = g * d;
                cone_quad.v[2].y = t0 * w * d;
                cone_quad.v[3].x = g * e;
                cone_quad.v[0].y = t0 * 0.25f;
                cone_quad.v[2].z = t1 * w * d;
                cone_quad.v[0].z = t1 * 0.25f;
                cone_quad.v[1].z = t3 * 0.25f;
                cone_quad.v[3].y = t2 * w * e;
                cone_quad.v[3].z = t3 * w * e;
                cone_quad.v[1].y = t2 * 0.25f;
                fx_quad_draw(&cone_quad, &mtx[0], 0);
            }
        }
    }
    tex = fx_tex0(8);
    glow_quad.prim = 0xFF9000000260L;
    glow_quad.tex = tex;
    glow_quad.zero = 4;
    glow_quad.mode = 0x8000000048L;
    glow_quad.uv[0][0] = 0.0f;
    glow_quad.uv[0][1] = 0.0f;
    glow_quad.uv[1][0] = 0.0f;
    glow_quad.uv[1][1] = 1.0f;
    glow_quad.uv[2][0] = 1.0f;
    glow_quad.uv[2][1] = 0.0f;
    glow_quad.uv[3][0] = 1.0f;
    glow_quad.uv[3][1] = 1.0f;
    for (k = 0; k < 2; k++) {
        s32 q, p;
        moby_joint_matrix(moby, k + 1, &mtx[0]);
        for (q = 0; q < 4; q++) {
            f32 ff, h;
            s32 col;
            ff = (f32)((frame_counter + (q * 25) / 4) % 25) / 25.0f;
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.w = 1.0f;
            h = 0.5f - ff * 0.3f;
            pos.z = -ff + 0.4f;
            col = ((s32)((1.0f - ff) * 128.0f) << 24) | 0x804000;
            *(Q_003ABBD8 *)&glow_quad.v[3] = *(Q_003ABBD8 *)&pos;
            *(Q_003ABBD8 *)&glow_quad.v[2] = *(Q_003ABBD8 *)&pos;
            *(Q_003ABBD8 *)&glow_quad.v[1] = *(Q_003ABBD8 *)&pos;
            *(Q_003ABBD8 *)&glow_quad.v[0] = *(Q_003ABBD8 *)&pos;
            glow_quad.v[0].x -= h;
            glow_quad.v[1].y -= h;
            glow_quad.v[2].y += h;
            glow_quad.v[3].x += h;
            glow_quad.col[3] = col;
            glow_quad.col[2] = col;
            glow_quad.col[1] = col;
            glow_quad.col[0] = col;
            fx_quad_draw(&glow_quad, &mtx[0], 0);
        }
        t = abs_asm(10 - frame_counter % 20);
        pos = mtx[3];
        fx_billboard(&pos, 6, 0x40804000, 1, (f32)t * 0.01f + 0.05f, 0.08f, 0.0f);
        pos = mtx[3];
        pos.z = raycast_down_height_front(&pos, 0, 0, 0.5f);
        for (p = 1; p >= 0; p--) {
            f32 angle;
            angle = rand_range(-3.1415927f, 3.1415927f);
            qzero(&cone_quad.v[0]);
            cone_quad.v[0].x = rand_range(0.05f, 0.1f) * fast_cos(angle);
            cone_quad.v[0].y = rand_range(0.05f, 0.1f) * fast_sin(angle);
            cone_quad.v[0].z = rand_range(0.005f, 0.015f);
            qzero(&cone_quad.v[1]);
            cone_quad.v[0].w = 0.2f;
            cone_quad.v[1].x = cone_quad.v[0].x * 0.5f;
            cone_quad.v[1].y = cone_quad.v[0].y * 0.5f;
            cone_quad.v[1].w = 0.25f;
            cone_quad.v[1].z = 0.01f;
            vec_add_ab(&cone_quad.v[2], &pos, &cone_quad.v[0]);
            cone_quad.v[2].x += fast_cos(angle) * 0.5f;
            cone_quad.v[2].y += fast_sin(angle) * 0.5f;
            particle_spawn_three_phase(&cone_quad.v[2], &cone_quad.v[0], &cone_quad.v[1], 0x30808080, 0x20808080, 4, 8, 8, -1);
        }
    }
}
/* localdecomp:end func_L19_003ABBD8 */
