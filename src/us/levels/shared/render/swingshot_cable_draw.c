#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00529D78 */
#include "vu0.h"
struct Self_0052AA00;
extern u8 *sparkle_textures_mp_us __attribute__((section(".data")));
extern unsigned long texture_tex0_get_us(int);
extern void moby_point_position_us(struct Self_0052AA00 *, s32, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_int_mp_us(s32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 angle_wrap_us(f32);
extern void fx_quad_draw_us(void *, s32, s32);


/* from rac2-decomp's func_L01_0038EF40 (the wavy link strip), here drawn twice with sparks */
void swingshot_cable_draw_us(struct Self_0052AA00 *self) {
    struct Moby *a0 = (struct Moby *)self;
    SwingshotCableQuad q;
    vu0_v4 start;
    vu0_v4 cur;
    vu0_v4 end;
    vu0_v4 dir;
    vu0_v4 side;
    vu0_v4 up;
    vu0_v4 tmp;
    vu0_v4 to;
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 vel;
    SwingshotCableDrawSwingshotCableVars *pv;
    struct SwingshotCablePlayer *tgt;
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
    struct Particle *r;
    s32 k;
    unsigned long tex;
    unsigned long t2 = 0xFF9000000260;
    unsigned long t3 = 0xFF00000044;

    if (a0 == 0) {
        return;
    }
    pv = a0->pvar;
    if (pv == 0) {
        return;
    }
    pv->unk_28 += 0.2f;
    tgt = pv->unk_24;
    if (pv->unk_28 >= 3.0f) {
        pv->unk_28 = 0.0f;
    }
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            pv->unk_2C = 14;
            pv->unk_30 = 0x3020FF20;
            width = 0.11f;
        } else {
            pv->unk_2C = 0x45;
            pv->unk_30 = 0x80208040;
            width = 0.05f;
        }
        tex = texture_tex0_get_us(pv->unk_2C);
        q.col[3] = pv->unk_30;
        q.col[2] = pv->unk_30;
        q.col[1] = pv->unk_30;
        q.col[0] = pv->unk_30;
        q.tag[1] = tex;
        q.tag[2] = t2;
        q.tag[0] = 0;
        q.tag[3] = t3;
        q.uv[0][0] = pv->unk_28 + 0.0f;
        q.uv[0][1] = 0.0f;
        q.uv[1][0] = pv->unk_28 + 1.0f;
        q.uv[1][1] = 0.0f;
        q.uv[2][0] = pv->unk_28 + 0.0f;
        q.uv[2][1] = 1.0f;
        q.uv[3][0] = pv->unk_28 + 1.0f;
        q.uv[3][1] = 1.0f;
        moby_point_position_us(self, 1, &end);
        start = ((SwingshotCableDrawSwingshotCableVarsUnk14 *)pv->unk_14)->unk_10;
        cur = start;
        dang = fast_atan2_us(tgt->unk_23A0 - a0->position.x,
                            tgt->unk_23A4 - a0->position.y);
        n = rand_range_signed_mp_us(2.0f, 5.0f);
        pos.x = a0->position.x + rand_range_mp_us(-0.01f, 0.01f);
        pos.y = a0->position.y + rand_range_mp_us(-0.01f, 0.01f);
        pos.z = a0->position.z + rand_range_mp_us(-0.01f, 0.01f);
        s = rand_range_mp_us(0.4f, 0.6f);
        sc = rand_range_mp_us(4.5f, 6.0f);
        ang = angle_add_us(dang, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(80.0f)));
#ifdef VERSION_KR
        vel.x = fast_cos_us(ang) * NTSC_FRAME_TIME;
        vel.x *= sc;
        vel.y = fast_sin_us(ang) * NTSC_FRAME_TIME;
        vel.y *= sc;
#else
        sc *= NTSC_FRAME_TIME;
        vel.x = fast_cos_us(ang);
        vel.x *= sc;
        vel.y = fast_sin_us(ang);
        vel.y *= sc;
#endif
        vel.z = 0.0f;
        vel.z = rand_range_mp_us(0.0f, 0.5f);
        vel.z *= NTSC_FRAME_TIME;
        particle_spawn_sprite_us(&start, &vel, rand_int_mp_us(15, 25), 0x40FF7F, n, 0x7F, 0x7F,
                          s * 210000.0f, 2100.0f, 0.0044444446f, 6);
        n = -(n * 2);
        k = rand_int_mp_us(15, 25);
#ifndef VERSION_KR
        s *= 3.0f;
#endif
        r = particle_spawn_sprite_us(&start, &vel, k, 0xFF20, n, 0x30, 0x30,
                              s * BY_VERSION(210000.0f, 210000.0f, 630000.0f), 4200.0f, 0.0044444446f, 0);
        if (r != 0) {
            r->texture = *sparkle_textures_mp_us;
        }
        fx_billboard_us(&start, 0x31, 0x2F208040, 1, 0.25f, 0.125f, 0.0f);
        fx_billboard_us(&start, 0x31, 0x2F208040, 1, 0.4f, 0.124f, 0.0f);
        fx_billboard_us(&start, 0xB, 0x2F007F00, 1, 0.55f, 0.123f, 0.0f);
        vec_sub_ab(&dir, &end, &start);
        len = vec_length_us(&dir);
        tmp = dir;
        tmp.z -= 0.1f;
        vec3_cross_us(&side, &dir, &tmp);
        vec3_cross_us(&up, &dir, &side);
        q.v[0] = start;
        q.v[2] = start;
        q.v[2].z += width;
        q.v[0].z -= width;
        amp = fast_cos_us(angle_wrap_us(pv->angle));
        t = 0.0f;
        while (t < len) {
            step = 0.4f;
            if (len - t < step) {
                step = len - t;
            }
            t += step;
            a = t * 3.1415927f;
            sn = fast_sin_us(a / len);
            wave = fast_sin_us(angle_wrap_us(a / pv->unk_1C)) * sn;
            wave *= amp;
            wave *= pv->unk_20;
            vec_set_length_us(&dir, &dir, step);
            vec_add_ab(&cur, &cur, &dir);
            q.v[1] = cur;
            q.v[3] = cur;
            vec_sub_ba(&to, &tgt->unk_23A0, &cur);
            vec3_cross_us(&off, &to, &dir);
            vec_set_length_us(&off, &off, width);
            vec_add_ab(&q.v[1], &q.v[1], &off);
            vec_sub_ab(&q.v[3], &q.v[3], &off);
            vec_set_length_us(&tmp, &side, wave);
            vec_add_ab(&q.v[1], &q.v[1], &tmp);
            vec_add_ab(&q.v[3], &q.v[3], &tmp);
            fx_quad_draw_us(&q, 0, 1);
            start = cur;
            q.v[0] = q.v[1];
            q.v[2] = q.v[3];
        }
    }
}
/* localdecomp:end func_L39_00529D78 */
