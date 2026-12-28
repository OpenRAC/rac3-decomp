#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_render_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/render_types.h"
#include "structs/particle.h"
/* localdecomp:start func_L01_003220F8 */
extern struct Hero hero_us;
extern struct WeaponRow weapon_table_l01_us[];
extern vu0_v4 D_L01_001E2A40_003220F8;
extern s32 hydra_arc_texture_us, D_L01_001DC994;
extern f32 hydra_arc_width_taper_us;
extern u8 item_weapon_rows_us[];
extern u8 coll_hit_point_us_l01[];
extern u8 *particle_sprite_textures_us[];
__asm__(".extern D_L01_001DC990, 4");
__asm__(".extern D_L01_001DC994, 4");
__asm__(".extern D_L01_001DC99C, 4");
static __inline__ void basis_003225F8(ArcStripBasis *m, f32 *from, f32 *to) {
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern void vec3_cross_us(float *, float *, float *);
    f32 one = 1.0f;
    vec_sub_ab(m->fwd, to, from);
    vec_set_length_us(m->fwd, m->fwd, one);
    vec_sub_ab(m->up, &D_L01_001E2A40_003220F8, from);
    vec3_cross_us(m->side, m->up, m->fwd);
    vec_set_length_us(m->side, m->side, one);
    vec3_cross_us(m->up, m->fwd, m->side);
}
/* Draws an arc strip through count points: a core quad and a wider glow per segment, facing the
   camera and tapering. Unless skip_collision is set, it stops where a segment hits something,
   throwing sparks there (spark_on_hit) or smoke and embers, and can damage from weapon level 4.
   */
void hydra_arc_strip_draw_us(void *pts, s32 n, s32 half, u32 c0, f32 width, f32 scale, u32 c1, s32 z, void *owner, s32 f1, s32 f2) {
    extern void vec_set_length_us(f32 *, f32 *, f32);
    extern void vec3_cross_us(float *, float *, float *);
    extern unsigned long fx_tex0_us(s32);
    extern void arc_quad_init(u8 *);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec4_transform_us(void *, void *, void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 coll_line_us(void *, void *, s32, u8 *, s32);
    extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
    extern void fx_quad_draw_us(void *, s32, s32);
    extern f32 rand_range_us(f32, f32);
    extern f32 rand_angle_us(void);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern void dir_from_angles_us(f32 *, f32, f32, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern struct Particle *particle_spawn_ember_us(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern s32 ball_damage_pushed(void *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    f32 (*p)[4] = (f32 (*)[4])pts;
    ArcStripBasis m;
    ArcStripQuad q1, q2;
    f32 w1[4] __attribute__((aligned(16)));
    f32 w2[4] __attribute__((aligned(16)));
    f32 tmp[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 at[4] __attribute__((aligned(16)));
    s32 i, life;
    f32 u0, u1, ang, size, elev, spd, head;
    struct HydraArcStripWeapon *weapon;
    struct Particle *pr;
    struct Particle *pr2;
    SmokeData *s;
    s32 flags = 0x44;
    f32 spread;
    q1.texture = fx_tex0_us(hydra_arc_texture_us);
    q1.zero = 0;
    q1.clamp = 0xFF9000000260;
    q1.col[0] = q1.col[1] = q1.col[2] = q1.col[3] = c0;
    q1.prim = ((unsigned long)half << 32) | 0x68;
    arc_quad_init((u8 *)&q1);
    q1.uv[0][0] = 0; q1.uv[0][1] = 0;
    q1.uv[1][0] = 0; q1.uv[1][1] = 1.0f;
    q1.uv[2][0] = 1.0f; q1.uv[2][1] = 0;
    q1.uv[3][0] = 1.0f; q1.uv[3][1] = 1.0f;
    q2.texture = fx_tex0_us(hydra_arc_texture_us);
    q2.zero = 0;
    q2.clamp = 0xFF9000000260;
    q2.col[0] = q2.col[1] = q2.col[2] = q2.col[3] = c1;
    q2.prim = ((unsigned long)(half / 3) << 32) | 0x68;
    arc_quad_init((u8 *)&q2);
    q2.uv[0][0] = 0; q2.uv[0][1] = 0;
    q2.uv[1][0] = 0; q2.uv[1][1] = 1.0f;
    q2.uv[2][0] = 0.33f; q2.uv[2][1] = 0;
    q2.uv[3][0] = 0.33f; q2.uv[3][1] = 1.0f;
    *(vu0_q *)w1 = 0;
    *(vu0_q *)w2 = 0;
    w1[3] = 1.0f; w2[3] = 1.0f; w1[2] = width; w2[2] = width * scale;
    basis_003225F8(&m, p[0], p[1]);
    *(vu0_q *)m.org = *(vu0_q *)p[0];
    *(vu0_q *)q1.v[0] = *(vu0_q *)w1;
    vec_scale_us(q1.v[1], q1.v[0], -1.0f);
    vec4_transform_us(q1.v[0], q1.v[0], &m);
    vec4_transform_us(q1.v[1], q1.v[1], &m);
    *(vu0_q *)q2.v[0] = *(vu0_q *)w2;
    vec_scale_us(q2.v[1], q2.v[0], -1.0f);
    vec4_transform_us(q2.v[0], q2.v[0], &m);
    vec4_transform_us(q2.v[1], q2.v[1], &m);
    for (i = 1; i < n; i++) {
        w1[2] *= hydra_arc_width_taper_us;
        *(vu0_q *)q1.v[2] = *(vu0_q *)w1;
        vec_scale_us(q1.v[3], q1.v[2], -1.0f);
        w2[2] *= hydra_arc_width_taper_us;
        *(vu0_q *)q2.v[2] = *(vu0_q *)w2;
        vec_scale_us(q2.v[3], q2.v[2], -1.0f);
        basis_003225F8(&m, p[i], p[i + 1]);
        *(vu0_q *)m.org = *(vu0_q *)p[i];
        vec4_transform_us(q1.v[2], q1.v[2], &m);
        vec4_transform_us(q1.v[3], q1.v[3], &m);
        vec4_transform_us(q2.v[2], q2.v[2], &m);
        vec4_transform_us(q2.v[3], q2.v[3], &m);
        if (i == n - 2) vec3_lerp_us(tmp, q1.v[2], q1.v[3], 0.5f);
        if (i > 0 && f2 == 0 && coll_line_us(p[i - 1], p[i], 2, (u8 *)hero_us.body_moby, 0)) {
            u32 ca, cb, cc;
            if (f1 != 0) {
                ca = 0x3FFF1010; cb = 0x5F505050; cc = 0x20FF1010;
                if (weapon_table_l01_us[item_weapon_rows_us[0x47]].level >= 4) {
                    ca = 0x3F202020; cb = 0x5F50507F; cc = 0x20404040;
                }
                fx_billboard_us(coll_hit_point_us_l01, 0x39, ca, 1, rand_range_us(0.125f, 0.25f) * 1.5f, 0.2f, rand_angle_us());
                fx_billboard_us(coll_hit_point_us_l01, 0x39, cb, 1, rand_range_us(0.0625f, 0.125f) * 1.5f, 0.2f, rand_angle_us());
                fx_billboard_us(coll_hit_point_us_l01, 0x0B, cc, 1, rand_range_us(0.15f, 0.35f) * 1.5f, 0.2f, 0.0f);
                weapon = &weapon_table_l01_us[item_weapon_rows_us[0x47]];
                if (weapon->unk_01 >= 4)
                    ball_damage_pushed(owner, (f32 *)coll_hit_point_us_l01, 0x08000000, 0, 1, 0, 1.0f, weapon->unk_6C, 0.0f);
                return;
            }
            weapon = (weapon_table_l01_us + item_weapon_rows_us[0x47]);
            if (weapon->unk_01 >= 4)
                ball_damage_pushed(owner, p[i - 1], 0x410000, 0, 1, 0, 2.0f, weapon->unk_6C, 0.0f);
            vec_sub_ba(tmp, &D_L01_001E2A40_003220F8, p[i]);
            ang = fast_atan2_us(tmp[0], tmp[1]);
            spd = rand_range_us(0.2f, 3.0f);
            vec_scale_us(vel, &hero_us.down.x, -(spd * NTSC_FRAME_TIME));
            life = rand_range_signed_us(1.0f, 2.0f);
            size = rand_range_us(0.3f, 0.75f) * 210000.0f;
            at[0] = p[i - 1][0] + rand_range_signed_us(0.0f, 0.2f);
            at[1] = p[i - 1][1] + rand_range_signed_us(0.0f, 0.2f);
            at[2] = p[i - 1][2] + rand_range_signed_us(0.0f, 0.2f);
            pr = particle_spawn_smoke_us(at, 0.0f, 1.0f, 1.01f, size, life, vel, 0x7F202020, 0);
            if (pr) {
                pr->timer = 90;
                s = &pr->data.smoke;
                pr->blend = flags;
                pr->draw_range = flags;
                s->drift.w = 5.0f;
                s->state = 3;
                s->alpha = 0x30;
                s->fade_frames = pr->timer;
            }
            spread = 0.1f;
            spd = rand_range_us(1.0f, 2.0f);
            elev = rand_range_us(0.0f, DEG_TO_RAD(80.0f));
            head = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
            head = angle_add_us(ang, head);
            dir_from_angles_us(vel, spd * NTSC_FRAME_TIME, head, elev);
            at[0] = p[i - 1][0] + rand_range_signed_us(0.0f, spread);
            at[1] = p[i - 1][1] + rand_range_signed_us(0.0f, spread);
            at[2] = p[i - 1][2] + rand_range_signed_us(0.0f, spread);
            pr2 = particle_spawn_ember_us(at, vel, 0x1e, 0x7F, 0x7F804020, life,
                                   rand_range_us(0.25f, 0.7f) * 210000.0f, 500.0f, 1.0f, 0.0f, 0.0f);
            if (pr2) pr2->texture = particle_sprite_textures_us[0][6];
            return;
        }
        q1.texture = fx_tex0_us(D_L01_001DC994);
        q1.prim = 0x68;
        q1.prim |= (unsigned long)half << 32;
        q1.texture = fx_tex0_us(0x2B);
        fx_quad_draw_us(&q1, 0, 0);
        fx_quad_draw_us(&q2, 0, 0);
        u0 = (f32)i * 0.33f;
        u1 = u0 + 0.33f;
        if (u0 >= 1.0f) {
            u0 -= 1.0f;
            u1 -= 1.0f;
        }
        q2.uv[0][0] = u0;
        q2.uv[1][0] = u0;
        q2.uv[2][0] = u1;
        q2.uv[3][0] = u1;
        *(vu0_q *)q1.v[0] = *(vu0_q *)q1.v[2];
        *(vu0_q *)q1.v[1] = *(vu0_q *)q1.v[3];
        *(vu0_q *)q2.v[0] = *(vu0_q *)q2.v[2];
        *(vu0_q *)q2.v[1] = *(vu0_q *)q2.v[3];
    }
}
/* localdecomp:end func_L01_003220F8 */
