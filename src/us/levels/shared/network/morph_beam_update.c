#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/enemy.h"

extern struct DamageRecord *moby_damage_record_us(void *);
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern struct CollResult coll_result_mp_us;
extern vu0_v4 coll_hit_point_mp_us;
#include "vu0.h"
extern void vec4_transform_us(void *, void *, void *);
extern void morph_beam_update_us(void *);
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/network_types.h"
#include "structs/hero.h"
extern struct MorphBeamPointsMp morph_beam_points_mp_us[];

/* localdecomp:start func_L39_00525E98 */
#include "vu0.h"
typedef vu0_v4 V_00526340;
typedef struct MorphBeamVars {
    V_00526340 pos;
    struct Moby *target;
    u8 pad14[0x30 - 0x14];
    f32 unk_30;
    f32 angle;
    u8 pad38[0x48 - 0x38];
    f32 yaw;
    f32 pitch;
    u8 pad50[4];
    struct Hero *g;
} MorphBeamVars;
extern f32 angle_wrap(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_lerp_us(void *, void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_copy_unless_flag_mp(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern void morph_beam_draw_us(u8 *);
extern void draw_callback_add(void *, void *);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern struct Particle *particle_spawn_sparkle(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern struct Particle *particle_spawn_homing_spark(void *, s32, f32, f32, s32, s32, s32, f32 *, s32);
extern V_00526340 D_L39_003B5840_00525E98[][12];
extern V_00526340 D_L39_003B5E40_00525E98[][12];
extern V_00526340 morph_beam_rings_mp_us[][12][20];
extern MorphSparkColors morph_beam_spark_colors_mp_us;
__asm__(".extern D_L39_00242AB0, 16");
extern u8 zero_vector_mp_us[] __attribute__((section(".sdata")));
extern u8 *particle_type_97_textures_mp_us __attribute__((section(".data")));


/* Copies one quadword from src to dst. */
static __inline__ void qcopy_00526340(void *d, void *s) { *(vu0_q *)d = *(vu0_q *)s; }

/* from rac2-decomp's func_L00_003C6B98 */
void morph_beam_update_us(void *obj) {
    struct Moby *self = obj;
    V_00526340 v0;
    V_00526340 v10;
    V_00526340 v20;
    V_00526340 v30;
    V_00526340 v40;
    struct Moby *list[128];
    V_00526340 v250;
    V_00526340 v260;
    V_00526340 v270;
    union {
        V_00526340 m[4];
        struct {
            MorphSparkColors cols;
            V_00526340 axis;
            V_00526340 perp;
        } tr;
    } u;
    s32 col = 0;
    s32 num = 0;
    f32 r1;
    f32 ang;
    MorphBeamVars *t;
    struct Hero *g;
    struct Moby *hit = 0;
    struct DamageRecord *r = 0;
    struct Particle *p = 0;
    s32 idx;
    s32 n;
    s32 i;
    s32 j = 0;
    s32 k = 0;
    s32 l = 0;
    s32 cnt = 0;
    s32 s = 0;
    f32 dist;
    f32 d;
    f32 len;
    f32 frac;
    f32 scale;
    f32 w;
    f32 a;
    f32 range;
    f32 step;

    t = self->pvar;
    g = t->g;
    idx = 0;
    if (g != 0) {
        idx = g->player_index;
    }
    v20.x = 0.0f;
    v20.w = 1.0f;
    morph_beam_reset(self);
    t->angle = angle_wrap(t->angle + DEG_TO_RAD(11.5f));
    vec_set_length_us(&v0, &self->matrix[1], -t->unk_30);
    if (t->target != 0 && (r = moby_damage_record_us(t->target)) != 0) {
        vec_scale_us(&v40, &t->target->matrix[2], r->aim_height);
        vec_add_ab(&v30, &t->target->position, &v40);
    } else {
        dir_from_angles_us(&v30, 12.0f, t->yaw, t->pitch);
        vec_add_ab(&v30, &v30, &t->pos);
    }
    n = 0;
    dist = 12.0f;
    i = 0;
    if (t->target == 0) {
        qcopy_00526340(&v40, &t->pos);
        for (; coll_line_us(&v40, &v30, 0x14, g->unk_2524, 0) != 0 && ++i < 7; ) {
            hit = coll_result_mp_us.moby;
            if (hit != 0 && (hit->oclass == 0x10AA || hit->oclass == 0x1080)) {
                list[n] = hit;
                n++;
                hit->collision = 0;
                if (n < 0x80) {
                    qcopy_00526340(&v40, &coll_result_mp_us.pos);
                    continue;
                }
            }
            vec_sub_ab(&v250, &t->pos, &coll_hit_point_mp_us);
            d = vec3_dot_us(&g->unk_2524->matrix[2], &v250);
            vec_scale_us(&v260, &g->unk_2524->matrix[2], d);
            vec_sub_ab(&v270, &v250, &v260);
            dist = vec_length_us(&v270);
            break;
        }
        for (l = 0; l < n; l++) {
            list[l]->collision = ((AimTargetClass *)list[l]->pclass)->collision;
        }
    } else {
        vec_sub_ba(&v40, &t->pos, &t->target->position);
        d = vec3_dot_us(&g->unk_2524->matrix[2], &v40);
        vec_scale_us(&v250, &g->unk_2524->matrix[2], d);
        vec_sub_ab(&v260, &v40, &v250);
        dist = vec_length_us(&v260);
    }
    t->unk_30 = dist * 0.08333f;
    qcopy_00526340(&morph_beam_points_mp_us[idx].pos, &t->pos);
    qcopy_00526340(&D_L39_003B5840_00525E98[idx][0], &t->pos);
    qcopy_00526340(&D_L39_003B5E40_00525E98[idx][0], &t->pos);
    for (j = 1; j < 12; j++) {
        vec_copy_unless_flag_mp(&((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j]);
        frac = (f32)j * 0.08333f;
        w = frac * (0.4f - 0.9f) + 0.9f;
        vec_sub_ab(&v10, &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j - 1]);
        if (j >= 7 && t->target != 0) {
            vec_sub_ab(&v40, &t->target->position, &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j]);
            vec_set_length_us(&v40, &v40, t->unk_30);
            vec3_lerp_us(&v0, &v0, &v40, 0.2f);
        }
        vec3_lerp_us(&v40, &v10, &v0, w);
        len = vec_length_us(&v40);
        if (len == 0.0f) {
            qcopy_00526340(&((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j - 1]);
        } else {
            vec_scale_us(&v40, &v40, t->unk_30 / len);
            vec_add_ba(&((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j - 1], &v40);
        }
        vec_sub_ab(&v250, &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j - 1]);
        vec3_cross_us(&v260, &v250, &g->wall_contact_normal);
        vec_set_length_us(&v260, &v260, frac * 1.184f + 0.05f);
        for (k = 0; k < 20; k++) {
            vec_rotate_axis_us(&v270, &v260, &v250, (f32)k * 0.31415921f);
            vec_add_ba(&morph_beam_rings_mp_us[idx][j][k], &v270, &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j]);
        }
        qcopy_00526340(&u.m[3], &((vu0_v4 *)&morph_beam_points_mp_us[idx].pos)[j]);
        vec_set_length_us(&u.m[0], &v250, 1.0f);
        vec_set_length_us(&u.m[1], &v260, 1.0f);
        vec3_cross_us(&u.m[2], &u.m[1], &u.m[0]);
        scale = frac * 0.49f + 0.01f;
        ang = angle_wrap(t->angle + (f32)j * DEG_TO_RAD(22.9f));
        v20.y = scale * fast_sin_us(ang);
        v20.z = scale * fast_cos_us(ang);
        vec4_transform_us(&D_L39_003B5840_00525E98[idx][j], &v20, u.m);
        v20.z = -v20.z;
        vec4_transform_us(&D_L39_003B5E40_00525E98[idx][j], &v20, u.m);
    }
    qcopy_00526340(&v40, &self->position);
    v40.w = 32.0f;
    cnt = 2;
    if (sphere_in_view_mp(&v40, &range, 64.0f) != -1) {
        if (((range < 256.0f) == 0)) {
            if (range < 1024.0f) {
                cnt = 4;
            } else {
                cnt = 8;
            }
        }
    } else {
        cnt = 0x80;
    }
    if (cnt < 0x80) {
        draw_callback_add(morph_beam_draw_us, self);
    }
    a = rand_range_mp_us(0.1f, 1.7f);
    s = rand_below_mp_us(2);
    if (s == 0) {
        s--;
    }
    if (rand_below_mp_us(cnt) == 0) {
        qcopy_00526340(&v250, &D_L39_003B5840_00525E98[idx][11]);
        p = particle_spawn_sparkle((u8 *)&v250, 0x1E, a * 0.1f, a, 0x7F10107F, 0, s, zero_vector_mp_us, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[7];
        }
        s = -s;
        p = particle_spawn_sparkle((u8 *)&v250, 0x1E, a * 0.07f, a * 0.7f, 0x7F7F7F7F, 1, s, zero_vector_mp_us, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[7];
        }
    }
    if (rand_below_mp_us(cnt) == 0) {
        qcopy_00526340(&v250, &D_L39_003B5E40_00525E98[idx][11]);
        p = particle_spawn_sparkle((u8 *)&v250, 0x1E, a * 0.1f, a, 0x7F104FFF, 0, s, zero_vector_mp_us, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[7];
        }
        s = -s;
        p = particle_spawn_sparkle((u8 *)&v250, 0x1E, a * 0.07f, a * 0.7f, 0x7F7F7F7F, 1, s, zero_vector_mp_us, 0.003f, 1);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[7];
        }
    }
    vec_sub_ab(&v260, &morph_beam_points_mp_us[idx].unk_10, &morph_beam_points_mp_us[idx].pos);
    vec_set_length_us(&v260, &v260, 0.2f);
    if (rand_below_mp_us(cnt) == 0) {
        vec_set_length_us(&v270, &self->matrix[1], -0.25f);
        vec_add_ba(&v250, &morph_beam_points_mp_us[idx].pos, &v270);
        u.tr.cols = morph_beam_spark_colors_mp_us;
        col = u.tr.cols.c[rand_below_mp_us(5)];
        r1 = rand_range_signed_mp_us(0.0f, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        vec_rotate_axis_us(&u.tr.axis, &v260, &g->wall_contact_normal, rand_range_signed_mp_us(0.0f, DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME));
        vec3_cross_us(&u.tr.perp, &v260, &g->wall_contact_normal);
        vec_rotate_axis_us(&u.tr.axis, &u.tr.axis, &u.tr.perp, r1);
        num = (s32)(dist * 1.2f / 0.2f);
        if (t->target != 0) {
            num *= 3;
        }
        p = particle_spawn_homing_spark(&v250, num, a * 0.1f, a, col, 0, s, (f32 *)&u.tr.axis, (s32)t->target);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[6];
        }
        p = particle_spawn_homing_spark(&v250, num, a * 0.07f, a * 0.7f, 0x7F7F7F7F, 1, -s, (f32 *)&u.tr.axis, (s32)t->target);
        if (p != 0) {
            p->texture = particle_type_97_textures_mp_us[6];
        }
    }
}
/* localdecomp:end func_L39_00525E98 */
