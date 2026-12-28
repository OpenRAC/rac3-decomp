#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/weapon.h"
/* localdecomp:start func_L01_0035FCB8 */
#include "vu0.h"
typedef struct {
    u8 pad00[0x18];
    f32 size;
    u8 pad1C[0x14];
    f32 angle;
    f32 progress;
} S_00360A48;
typedef struct {
    vu0_v4 p[4];
    s32 unk_40, unk_44, unk_48, unk_4C;
    f32 uv[4][2];
    long tag0, texture, tag1, tag2;
} Strip;
extern f32 D_L01_001DD758;
extern f32 D_L01_001DD75C;
extern f32 D_L01_001DD760;
extern f32 D_L01_001DD764;
extern f32 D_L01_001DD768;
extern f32 D_L01_001DD76C;
__asm__(".extern D_L01_001DD758, 4");
__asm__(".extern D_L01_001DD75C, 4");
__asm__(".extern D_L01_001DD760, 4");
__asm__(".extern D_L01_001DD764, 4");
__asm__(".extern D_L01_001DD768, 4");
__asm__(".extern D_L01_001DD76C, 4");
extern u8 camera_transform_us[];
extern u8 hero_gravity_down_us[];

/* Draws the Nitro blast's implosion: spinning billboards and glows colored by the gun's level
   and, when the camera is more than 6 u away, a fan of 32 triangles that redraws the screen
   behind it with its texture coordinates pulled inwards, then a tint pass. */
void nitro_blast_implosion_draw_us(struct Moby *o) {
    extern u8 nitro_weapon_row_us[];
    extern struct WeaponRow weapon_table_l01_us[];
    extern f32 rand_range_us(f32, f32);
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern void fx_billboard_us(void *, s32, s32, s32, f32, f32, f32);
    extern void fx_masked_disc(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, s32);
    extern f32 vec_distance_squared(void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_scale_us(void *, void *, f32);
    extern void fx_quad_setup_us(void *, s32, s32, s32);
    extern void fx_quad_draw_us(void *, s32, s32);
    extern void random_point_near_us(s32, unsigned long);
    extern void world_to_screen_uv_us(void *, f32 *, f32 *);
    vu0_v4 v00;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 v80;
    Strip pk;
    S_00360A48 *s;
    s32 c2, c4, c5, c6, c7;
    s32 kind;
    f32 d, t, a, b, w, ang, sn, cs;
    f32 *px, *py;
    u8 *pq;
    u8 *pp;
    s32 i, j, k;

    c4 = 0x7F400505;
    c2 = 0x7F200505;
    c5 = 0x35FF0032;
    c6 = 0x35804020;
    c7 = 0x357F2020;
    s = o->pvar;
    D_L01_001DD758 = angle_add_us(D_L01_001DD758, rand_range_us(-1.0f, -2.0f) * DEG_TO_RAD(1.0f));
    D_L01_001DD764 = angle_add_us(D_L01_001DD764, rand_range_us(-2.0f, -4.0f) * DEG_TO_RAD(1.0f));
    D_L01_001DD75C = angle_add_us(D_L01_001DD75C, rand_range_us(-1.0f, -3.0f) * DEG_TO_RAD(1.0f));
    D_L01_001DD768 = angle_add_us(D_L01_001DD768, rand_range_us(-3.0f, -5.0f) * DEG_TO_RAD(1.0f));
    D_L01_001DD760 = angle_add_us(D_L01_001DD760, rand_range_us(-1.0f, -3.0f) * DEG_TO_RAD(1.0f));
    D_L01_001DD76C = angle_add_us(D_L01_001DD76C, rand_range_us(-1.0f, -4.0f) * DEG_TO_RAD(1.0f));
    kind = ((struct WeaponRow *)(nitro_weapon_row_us[0] * sizeof(struct WeaponRow) + (s32)weapon_table_l01_us))->level;
    if (kind == 2) {
        c4 = 0x7F050510;
        c2 = 0x7F050520;
        c5 = 0x35104080;
        c6 = 0x35204080;
        c7 = 0x354080FF;
    } else if (kind == 3) {
        c4 = 0x7F050540;
        c2 = 0x7F050520;
        c5 = 0x3532007F;
        c6 = 0x35204080;
        c7 = 0x3520207F;
    }
    pq = &o->position;
    fx_billboard_us(pq, 0x49, c4, 0, s->size * 1.2f * 2.0f, 0.01f, D_L01_001DD768);
    fx_billboard_us(pq, 0x49, c2, 0, s->size * 1.1f * 2.0f, 0.01f, -D_L01_001DD76C);
    fx_billboard_us(pq, 0x49, c4, 0, s->size * 0.9f * 2.0f, 0.01f, D_L01_001DD764);
    fx_billboard_us(pq, 0x49, c2, 0, s->size * 2.0f, 0.01f, -D_L01_001DD764);
    fx_billboard_us(pq, 0x4A, c4, 0, s->size * 1.2f * 2.0f, 0.01f, -D_L01_001DD768);
    fx_billboard_us(pq, 0x4A, c2, 0, s->size * 1.1f * 2.0f, 0.01f, D_L01_001DD76C);
    fx_billboard_us(pq, 0x4A, c4, 0, s->size * 0.9f * 2.0f, 0.01f, -D_L01_001DD764);
    fx_billboard_us(pq, 0x4A, c2, 0, s->size * 2.0f, 0.01f, D_L01_001DD764);
    fx_masked_disc(pq, 0x47, 0x48, c5, s->size * 1.4f * 2.0f, 1.0f, 1.0f, D_L01_001DD758, -D_L01_001DD764, 0.0f, 0);
    fx_masked_disc(pq, 0x47, 0x48, c6, s->size * 1.4f * 2.0f, 1.0f, 1.0f, -D_L01_001DD75C, D_L01_001DD768, 0.05f, 0);
    fx_masked_disc(pq, 0x47, 0x48, c7, s->size * 1.4f * 2.0f, 1.0f, 1.0f, D_L01_001DD760, -D_L01_001DD76C, 0.1f, 0);
    d = vec_distance_squared(camera_transform_us, pq);
    if (36.0f < d) {
        t = s->progress;
        if (1.0f < t) {
            s->progress = 1.0f;
        } else if (t < 0.0f) {
            s->progress = 0.0f;
        }
        a = fast_cos_us(t * 3.1415927f);
        vec_sub_ba(&v10, camera_transform_us, &o->position);
        {
            f32 part = (1.0f - a) * 0.5f;
            w = part * 0.6f;
        }
        vec_set_length_us(&v10, &v10, s->progress + 2.0f);
        vec_set_length_us(&v30, hero_gravity_down_us, 1.0f);
        vec3_cross_us(&v30, &v10, &v30);
        vec_set_length_us(&v30, &v30, s->progress + 2.0f);
        vec3_cross_us(&v20, &v30, &v10);
        vec_set_length_us(&v20, &v20, s->progress + 1.0f);
        vec_set_length_us(&v00, &v30, -0.5f);
        vec_add_ba(&v40, &o->position, &v00);
        vec_add_ba(&v50, &v40, &v10);
        vec_scale_us(&v00, &v10, 0.5f);
        vec_add_ab(&v40, &v40, &v10);
        s->angle = angle_add_us(s->angle, DEG_TO_RAD(160.0f) * NTSC_FRAME_TIME);
        ang = s->angle;
        i = 0;
        do {
            v70 = v40;
            sn = fast_cos_us(ang);
            cs = fast_sin_us(ang);
            if (sn != 0.0f) {
                vec_scale_us(&v80, &v30, sn);
                vec_add_ab(&v70, &v70, &v80);
            }
            if (cs != 0.0f) {
                vec_scale_us(&v80, &v20, cs);
                vec_add_ab(&v70, &v70, &v80);
            }
            if (i != 0) {
                fx_quad_setup_us(&pk, 0x4D, 1, 0x80);
                pk.tag2 = 0x800000004AL;
                pk.p[0] = v60;
                pk.p[1] = v70;
                pk.unk_40 = pk.unk_44 = pk.unk_48 = pk.unk_4C = 0x80808080;
                pk.uv[0][0] = 0.0f;
                pk.uv[0][1] = 0.0f;
                pk.uv[1][0] = 1.0f;
                pk.uv[1][1] = 0.0f;
                pk.uv[2][0] = 0.0f;
                pk.uv[2][1] = 1.0f;
                pk.uv[3][0] = 1.0f;
                pk.uv[3][1] = 1.0f;
                pk.p[2] = v50;
                pk.p[3] = v50;
                random_point_near_us(0x47, 0x31001);
                fx_quad_draw_us(&pk, 0, 0);
                for (j = 0; j < 4; j++) {
                    world_to_screen_uv_us(&pk.p[j], &pk.uv[j][0], &pk.uv[j][1]);
                }
                v80.x = (pk.uv[0][0] + pk.uv[1][0]) * 0.5f;
                v80.y = (pk.uv[0][1] + pk.uv[1][1]) * 0.5f;
                for (k = 0; k < 2; k++) {
                    pk.uv[2 + k][0] += (v80.x - pk.uv[2 + k][0]) * w;
                    pk.uv[2 + k][1] += (v80.y - pk.uv[2 + k][1]) * w;
                }
                fx_quad_setup_us(&pk, -1, 1, 0x80);
                pk.tag0 = 5;
                pk.tag2 = 0x8000000054L;
                random_point_near_us(0x47, 0x53001);
                fx_quad_draw_us(&pk, 0, 0);
                random_point_near_us(0x47, 0x5360B);
            }
            v60 = v70;
            ang = angle_add_us(ang, 0.19634955f);
            i++;
        } while (i < 33);
    }
}
/* localdecomp:end func_L01_0035FCB8 */
